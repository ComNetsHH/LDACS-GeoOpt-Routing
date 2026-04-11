//
// Copyright (C) 2013 Opensim Ltd
// Author: Levente Meszaros
//
// This program is free software; you can redistribute it and/or
// modify it under the terms of the GNU General Public License
// as published by the Free Software Foundation; either version 2
// of the License, or (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program; if not, write to the Free Software
// Foundation, Inc., 59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.
//

#include <algorithm>
#include <random>
#include <set>

#include "inet/common/INETUtils.h"
#include "inet/common/IProtocolRegistrationListener.h"
#include "inet/common/ModuleAccess.h"
#include "inet/common/ProtocolTag_m.h"
#include "inet/common/lifecycle/ModuleOperations.h"
#include "inet/linklayer/common/InterfaceTag_m.h"
#include "inet/networklayer/common/HopLimitTag_m.h"
#include "inet/networklayer/common/IpProtocolId_m.h"
#include "inet/networklayer/common/L3AddressTag_m.h"
#include "inet/networklayer/common/L3Tools.h"
#include "inet/networklayer/common/NextHopAddressTag_m.h"
#include "inet/networklayer/contract/IInterfaceTable.h"
#include "OptimizedGeographicGreedyRouting.h"
#include <string>
#include <fstream>

#ifdef WITH_IPv4
#include "inet/networklayer/ipv4/Ipv4Header_m.h"
#endif

#ifdef WITH_IPv6
#include "inet/networklayer/ipv6/Ipv6ExtensionHeaders_m.h"
#include "inet/networklayer/ipv6/Ipv6InterfaceData.h"
#endif

#ifdef WITH_NEXTHOP
#include "inet/networklayer/nexthop/NextHopForwardingHeader_m.h"
#endif

using namespace inet;

Define_Module(OptimizedGeographicGreedyRouting);

static inline double determinant(double a1, double a2, double b1, double b2)
{
    return a1 * b2 - a2 * b1;
}

OptimizedGeographicGreedyRouting::OptimizedGeographicGreedyRouting()
{
}

OptimizedGeographicGreedyRouting::~OptimizedGeographicGreedyRouting()
{
    cancelAndDelete(beaconTimer);
    cancelAndDelete(purgeNeighborsTimer);
}

//
// module interface
//

void OptimizedGeographicGreedyRouting::initialize(int stage)
{
    if (stage == INITSTAGE_ROUTING_PROTOCOLS)
        addressType = getSelfAddress().getAddressType();

    RoutingProtocolBase::initialize(stage);

    if (stage == INITSTAGE_LOCAL) {
        interfaces = par("interfaces");
        beaconInterval = par("beaconInterval");
        averageSpeed = par("averageSpeed");
        forwardingRadiusReduction = par("forwardingRadiusReduction");
        distanceBetweennessWeightingFactor = par("distanceBetweennessWeightingFactor").doubleValue();
        calculateForwardingRadiusReduction = par("calculateForwardingRadiusReduction").boolValue();
        if (calculateForwardingRadiusReduction) {
            // Calculate forwardingRadiusReduction in meters
            forwardingRadiusReduction = 2 * beaconInterval.dbl() * averageSpeed;
        }
        maxJitter = par("maxJitter");
        neighborValidityInterval = par("neighborValidityInterval");
        // Initialize the load balancing parameter
        enableLoadBalancing = par("enableLoadBalancing");
        // Read the percentile parameter from NED/ini
        percentile = par("percentile").doubleValue();
        displayBubbles = par("displayBubbles");
        // context
        host = getContainingNode(this);
        interfaceTable = getModuleFromPar<IInterfaceTable>(par("interfaceTableModule"), this);
        outputInterface = par("outputInterface");
        mobility = check_and_cast<IMobility *>(host->getSubmodule("mobility"));
        routingTable = getModuleFromPar<IRoutingTable>(par("routingTableModule"), this);
        networkProtocol = getModuleFromPar<INetfilter>(par("networkProtocolModule"), this);
        // internal
        beaconTimer = new cMessage("BeaconTimer");
        purgeNeighborsTimer = new cMessage("PurgeNeighborsTimer");
        // packet size
        positionByteLength = par("positionByteLength");
        addressByteLength = par("addressByteLength");
        sequenceByteLength = par("sequenceByteLength");
        hopsByteLength = par("hopsByteLength");
        betweenessByteLength = par("betweenessByteLength");
        numberOfSelectedNeighbors = par("numberOfSelectedNeighbors");
        globalPositionTable.clearOneHopMap();
        hopCountSignal = registerSignal("hopCount");
        routingFailedSignal = registerSignal("routingFailed");
        greedyForwardingFailedSignal = registerSignal("greedyForwardingFailed");
        groundStationRange = m(par("groundStationRange"));
        GSx = par("GSx");
        GSy = par("GSy");
        GSz = par("GSz");
        const char *file_name = par("groundstationsTraceFile");
        parseGroundstationTraceFile2Vector(file_name);
        a2gOutputInterface = par("a2gOutputInterface");
        beaconForwardedFromGpsr = par("beaconForwardedFromGpsr");
        useTwoHopGreedy = par("useTwoHopGreedy");
        useThreeHopGreedy = par("useThreeHopGreedy");
        useFFT = par("useFFT");
        useRandom = par("useRandom");
        useEFFT = par("useEFFT");
        useEnforceEFFT = par("useEnforceEFFT");
        startRecordingTime = par("startRecordingTime");
        stopRecordingTime = par("stopRecordingTime");
        timeToLive = par("timeToLive");
        beaconSentBytesSignal = registerSignal("beaconSentBytes");
        beaconSentCountSignal = registerSignal("beaconSentCount");
    }
    else if (stage == INITSTAGE_ROUTING_PROTOCOLS) {
        registerService(Protocol::manet, nullptr, gate("ipIn"));
        registerProtocol(Protocol::manet, gate("ipOut"), nullptr);
        host->subscribe(linkBrokenSignal, this);
        networkProtocol->registerHook(0, this);
        WATCH(neighborPositionTable);
        // Obtain the communication range from the radio module
        cModule *radioModule = getModuleFromPar<cModule>(par("radioModule"), this);
        radio = check_and_cast<inet::physicallayer::IRadio *>(radioModule);
        commRange = radio->getTransmitter()->getMaxCommunicationRange().get();
        thresholdDistance = 1 / std::sqrt(2) * commRange; //half the length of a square's side inscribed in a unit circle
        if (enableLoadBalancing) {
            cModule *macModuleInstance = getModuleFromPar<cModule>(par("macModule"), this);
            macModule = check_and_cast<cModule*>(macModuleInstance);
        } else {
            macModule = nullptr;
        }
    }
}

void OptimizedGeographicGreedyRouting::handleMessageWhenUp(cMessage *message)
{
    if (message->isSelfMessage())
        processSelfMessage(message);
    else
        processMessage(message);
}

//
// handling messages
//

void OptimizedGeographicGreedyRouting::processSelfMessage(cMessage *message)
{
    if (message == beaconTimer)
        processBeaconTimer();
    else if (message == purgeNeighborsTimer)
        processPurgeNeighborsTimer();
    else
        throw cRuntimeError("Unknown self message");
}

void OptimizedGeographicGreedyRouting::processMessage(cMessage *message)
{
    if (auto pk = dynamic_cast<Packet *>(message))
        processUdpPacket(pk);
    else
        throw cRuntimeError("Unknown message");
}

//The following function reads a trace file to store the coordinates of the ground stations
void OptimizedGeographicGreedyRouting::parseGroundstationTraceFile2Vector(const char* file_name)
{
    std::ifstream in(file_name, std::ios::in);
    // Check if the file is opened (we modified the error message here to just  return in order to enable scripting the application)
    if (in.fail()){
         throw std::invalid_argument( "file does not exist" );
    }
    std::string lineStr;
    std::string ethernetInterface;
    double x;
    double y;
    double z;
    // Read the file line by line until the end.
    while (std::getline(in, lineStr))
    {
        std::istringstream iss(lineStr);
        iss >> x >> y >> z >> ethernetInterface;
        if (!iss) {
            EV_ERROR << "Failed to parse line: " << lineStr << std::endl;
            continue; // Skip this line and move to the next
        }
        ground_stations_coordinates_array.push_back({x,y,z });
        ethernet_vector.insert(ethernet_vector.end(), { ethernetInterface });
    }
    int num_of_GS = ground_stations_coordinates_array.size();
    for (int i = 0; i < num_of_GS; i++){
        EV_INFO << "Ground station " << i << " location: " << ground_stations_coordinates_array.at(i).at(0) << ", " << ground_stations_coordinates_array.at(i).at(1) << ", " << ground_stations_coordinates_array.at(i).at(2) << endl;
    }
    // Close The File
    in.close();
}

// The following function calculates the distance to all ground stations and finds the closest one.
int OptimizedGeographicGreedyRouting::findClosestGroundStation()
{
    int closest_ground_station=0;
    //getting the position of the current aircraft
    Coord aircraft_position = check_and_cast<IMobility *>(getContainingNode(this)->getSubmodule("mobility"))->getCurrentPosition();
    EV << " aircraft_position: " << aircraft_position << " \n";

    //applying the formula sqrt((x_2-x_1)^2+(y_2-y_1)^2+(z_2-z1)^2) to get the distance between aircraft and all ground stations
    double min_distance = sqrt(pow((aircraft_position.x-ground_stations_coordinates_array.at(0).at(0)),2) + pow((aircraft_position.y-ground_stations_coordinates_array.at(0).at(1)),2)+ pow((aircraft_position.z-ground_stations_coordinates_array.at(0).at(2)),2));
    int num_of_GS = ground_stations_coordinates_array.size();
    for(int i = 0; i < num_of_GS; i++){
        double distance = sqrt(pow((aircraft_position.x-ground_stations_coordinates_array.at(i).at(0)),2) + pow((aircraft_position.y-ground_stations_coordinates_array.at(i).at(1)),2)+ pow((aircraft_position.z-ground_stations_coordinates_array.at(i).at(2)),2));

        //find the closest ground station
        if (distance < min_distance){
            min_distance = distance;
            closest_ground_station=i;
        }
    }
    EV << " closest_ground_station is No.: " << closest_ground_station << " \n";
    EV << " Corresponding ground station location ("
   << ground_stations_coordinates_array.at(closest_ground_station).at(0) << ","
   << ground_stations_coordinates_array.at(closest_ground_station).at(1) << ","
   << ground_stations_coordinates_array.at(closest_ground_station).at(2) << ") \n";
    EV << " Corresponding Ethernet is: " << ethernet_vector[closest_ground_station] << " \n";
    return closest_ground_station;
}

//
// beacon timers
//

void OptimizedGeographicGreedyRouting::scheduleBeaconTimer()
{
    EV_DEBUG << "Scheduling beacon timer" << endl;
    scheduleAt(simTime() + beaconInterval, beaconTimer);
}

void OptimizedGeographicGreedyRouting::processBeaconTimer()
{
    EV_DEBUG << "Processing beacon timer" << endl;
    const L3Address selfAddress = getSelfAddress();
    if (!selfAddress.isUnspecified()) {
        if(beaconForwardedFromGpsr) {
            sendBeacon(createBeacon());
        }
        storeSelfPositionInGlobalRegistry();
    }
    scheduleBeaconTimer();
    schedulePurgeNeighborsTimer();
}

//
// handling purge neighbors timers
//

void OptimizedGeographicGreedyRouting::schedulePurgeNeighborsTimer()
{
    EV_DEBUG << "Scheduling purge neighbors timer" << endl;
    simtime_t nextOneHopExpiration = getNextOneHopNeighborExpiration();
    simtime_t nextTwoHopExpiration = getNextTwoHopNeighborExpiration();
    simtime_t nextThreeHopExpiration = getNextThreeHopNeighborExpiration();
    simtime_t nextFourHopExpiration = getNextFourHopNeighborExpiration();

    simtime_t nextExpiration = std::min(
        std::min(nextOneHopExpiration, nextTwoHopExpiration),
        std::min(nextThreeHopExpiration, nextFourHopExpiration)
    );

    if (nextExpiration == SimTime::getMaxTime()) {
        if (purgeNeighborsTimer->isScheduled())
            cancelEvent(purgeNeighborsTimer);
    }
    else {
        if (!purgeNeighborsTimer->isScheduled())
            scheduleAt(nextExpiration, purgeNeighborsTimer);
        else {
            if (purgeNeighborsTimer->getArrivalTime() != nextExpiration) {
                cancelEvent(purgeNeighborsTimer);
                scheduleAt(nextExpiration, purgeNeighborsTimer);
            }
        }
    }
}

void OptimizedGeographicGreedyRouting::processPurgeNeighborsTimer()
{
    EV_DEBUG << "Processing purge neighbors timer" << endl;
    purgeNeighbors();
    schedulePurgeNeighborsTimer();
}

//
// handling UDP packets
//

void OptimizedGeographicGreedyRouting::sendUdpPacket(Packet *packet)
{
    send(packet, "ipOut");
}

void OptimizedGeographicGreedyRouting::processUdpPacket(Packet *packet)
{
    packet->popAtFront<UdpHeader>();
    processBeacon(packet);
    schedulePurgeNeighborsTimer();
}

//
// handling beacons
//

// Start by selecting random node and the rest m-1 nodes with the farthest first traversal with the using of threshold
L3AddressVector OptimizedGeographicGreedyRouting::farthestFirstTraversal(L3AddressVector& NeighborAddresses, size_t m) {
    L3Address selfAddress = getSelfAddress();
    Coord selfPosition = mobility->getCurrentPosition();
    L3AddressVector selectedAddresses;
    CoordVector selectedPositions;
    std::set<L3Address> selectedAddressesSet; // Efficient lookup for already selected addresses

    if (NeighborAddresses.empty()) {
        // Optionally, handle the situation or log a message
        return L3AddressVector(); // Return an empty vector
    }

    // If the number of neighbor addresses is less than or equal to m, return them directly.
    if (NeighborAddresses.size() <= m) {
        return NeighborAddresses; // Directly return all neighbor addresses
    }

    size_t numAddressesToSelect = m;  // Since we checked size <= m, we can use m directly.

    std::random_device rd;
    std::mt19937 g(rd());

    // Generate a random index
    size_t randomIndex = std::uniform_int_distribution<size_t>(0, NeighborAddresses.size() - 1)(g);
    L3Address firstNeighborAddress = NeighborAddresses[randomIndex];
    Coord firstNeighborPosition = neighborPositionTable.getNeighborPosition(firstNeighborAddress);

    // Add the randomly selected address
    selectedAddresses.push_back(firstNeighborAddress);
    selectedPositions.push_back(firstNeighborPosition);
    selectedAddressesSet.insert(firstNeighborAddress); // Also add to set for quick lookup

    // Select up to m-1 additional farthest addresses
    while (selectedAddresses.size() < numAddressesToSelect) {
        double farthestDistance = 0.0;
        L3Address farthestAddress;

        // Check each neighbor address to find the farthest one
        for (const auto& address : NeighborAddresses) {
            // Skip if already selected or is self
            if (selectedAddressesSet.count(address) > 0 || address == selfAddress) {
                continue;
            }

            Coord neighborPosition = neighborPositionTable.getNeighborPosition(address);
            double minDistance = std::numeric_limits<double>::max();

            // Find minimum distance to already selected addresses
            for (const Coord& selectedPosition : selectedPositions) {
                double distance = neighborPosition.distance(selectedPosition);
                minDistance = std::min(minDistance, distance);
            }

            if (minDistance > farthestDistance) {
                farthestDistance = minDistance;
                farthestAddress = address;
            }
        }

        // Add the farthest address found to the selected list
        if (!farthestAddress.isUnspecified()) {
            selectedAddresses.push_back(farthestAddress);
            selectedPositions.push_back(neighborPositionTable.getNeighborPosition(farthestAddress));
            selectedAddressesSet.insert(farthestAddress); // Update the set
        } else {
            // Stop if no further farthest addresses are found
            break;
        }
    }

    return selectedAddresses;
}

// Start by selecting random node and the rest m-1 nodes with the farthest first traversal with the using of threshold
L3AddressVector OptimizedGeographicGreedyRouting::enhancedFarthestFirstTraversal(L3AddressVector& NeighborAddresses, int hops, size_t m) {
    L3Address selfAddress = getSelfAddress();
    Coord selfPosition = mobility->getCurrentPosition();
    L3AddressVector selectedAddresses;
    CoordVector selectedPositions;
    std::set<L3Address> selectedAddressesSet; // Efficient lookup for already selected addresses

    if (NeighborAddresses.empty()) {
        // Optionally, handle the situation or log a message
        return L3AddressVector(); // Return an empty vector
    }

    size_t numAddressesToSelect = std::min(m, NeighborAddresses.size());

    std::random_device rd;
    std::mt19937 g(rd());

    // Generate a random index
    size_t randomIndex = std::uniform_int_distribution<size_t>(0, NeighborAddresses.size() - 1)(g);
    L3Address firstNeighborAddress = NeighborAddresses[randomIndex];
    Coord firstNeighborPosition = neighborPositionTable.getNeighborPosition(firstNeighborAddress);

    // Remove the selected address from the original vector
    NeighborAddresses.erase(NeighborAddresses.begin() + randomIndex);

    // Add the randomly selected address
    selectedAddresses.push_back(firstNeighborAddress);
    selectedPositions.push_back(firstNeighborPosition);
    selectedAddressesSet.insert(firstNeighborAddress); // Also add to set for quick lookup

    // Select up to m-1 additional farthest addresses
    while (selectedAddresses.size() < numAddressesToSelect) {
        double farthestDistance = 0.0;
        L3Address farthestAddress;

        // Check each neighbor address to find the farthest one
        for (const auto& address : NeighborAddresses) {
            // Skip if already selected or is self
            if (selectedAddressesSet.count(address) > 0 || address == selfAddress) {
                continue;
            }
            Coord neighborPosition = neighborPositionTable.getNeighborPosition(address);
            double minDistance = std::numeric_limits<double>::max();
            double distanceToSelf = neighborPosition.distance(selfPosition);

            // Find minimum distance to already selected addresses
            for (const Coord& selectedPosition : selectedPositions) {
                double distance = neighborPosition.distance(selectedPosition);
                minDistance = std::min(minDistance, distance);
            }

            if (minDistance > farthestDistance && minDistance > hops * thresholdDistance && distanceToSelf > hops * (1 / std::sqrt(2)) * thresholdDistance) {
                farthestDistance = minDistance;
                farthestAddress = address;
            }

        }
        // Add the farthest address found to the selected list
        if (!farthestAddress.isUnspecified()) {
            selectedAddresses.push_back(farthestAddress);
            selectedPositions.push_back(neighborPositionTable.getNeighborPosition(farthestAddress));
            selectedAddressesSet.insert(farthestAddress); // Update the set

        } else {
            break;  // Stop if no further farthest addresses are found
        }
    }

    return selectedAddresses;
}

L3AddressVector OptimizedGeographicGreedyRouting::farthestFirstTraversalWithPreSelection(const L3AddressVector& NeighborAddresses, const CoordVector& preSelectedPositions, int hops, size_t m) {
    L3Address selfAddress = getSelfAddress();
    Coord selfPosition = mobility->getCurrentPosition();
    L3AddressVector selectedAddresses;
    CoordVector selectedPositions;
    std::set<L3Address> selectedAddressesSet; // Efficient lookup for already selected addresses

    if (NeighborAddresses.empty()) {
        // Optionally, handle the situation or log a message
        return L3AddressVector(); // Return an empty vector
    }

    size_t numAddressesToSelect = std::min(m, NeighborAddresses.size());

    // Select up to m-1 additional farthest addresses
    while (selectedAddresses.size() < numAddressesToSelect) {
        double farthestDistance = 0.0;
        L3Address farthestAddress;

        // Check each neighbor address to find the farthest one
        for (const auto& address : NeighborAddresses) {
            // Skip if already selected or is self
            if (selectedAddressesSet.count(address) > 0 || address == selfAddress) {
                continue;
            }
            Coord neighborPosition = neighborPositionTable.getNeighborPosition(address);
            double minDistance = std::numeric_limits<double>::max();
            double distanceToSelf = neighborPosition.distance(selfPosition);

            // Find minimum distance to already selected addresses
            for (const Coord& selectedPosition : selectedPositions) {
                double distance = neighborPosition.distance(selectedPosition);
                minDistance = std::min(minDistance, distance);
            }
            // Additional step: Check distance to pre-selected positions
            for (const Coord& preSelectedPosition : preSelectedPositions) {
                double distanceToPreSelected = neighborPosition.distance(preSelectedPosition);
                minDistance = std::min(minDistance, distanceToPreSelected);
            }

            if (minDistance > farthestDistance && minDistance > thresholdDistance) {
                farthestDistance = minDistance;
                farthestAddress = address;
            }
        }
        // Add the farthest address found to the selected list
        if (!farthestAddress.isUnspecified()) {
            selectedAddresses.push_back(farthestAddress);
            selectedPositions.push_back(neighborPositionTable.getNeighborPosition(farthestAddress));
            selectedAddressesSet.insert(farthestAddress); // Update the set

        } else {
            break;  // Stop if no further farthest addresses are found
        }
    }

    return selectedAddresses;
}

L3AddressVector OptimizedGeographicGreedyRouting::farthestFirstTraversalWithoutThreshold(const L3AddressVector& NeighborAddresses, const CoordVector& preSelectedPositions, size_t m) {
    L3Address selfAddress = getSelfAddress();
    Coord selfPosition = mobility->getCurrentPosition();
    L3AddressVector selectedAddresses;
    CoordVector selectedPositions;
    std::set<L3Address> selectedAddressesSet; // Efficient lookup for already selected addresses

    if (NeighborAddresses.empty()) {
        // Optionally, handle the situation or log a message
        return L3AddressVector(); // Return an empty vector
    }

    size_t numAddressesToSelect = std::min(m, NeighborAddresses.size());

    // Select up to m-1 additional farthest addresses
    while (selectedAddresses.size() < numAddressesToSelect) {
        double farthestDistance = 0.0;
        L3Address farthestAddress;

        // Check each neighbor address to find the farthest one
        for (const auto& address : NeighborAddresses) {
            // Skip if already selected or is self
            if (selectedAddressesSet.count(address) > 0 || address == selfAddress) {
                continue;
            }
            Coord neighborPosition = neighborPositionTable.getNeighborPosition(address);
            double minDistance = std::numeric_limits<double>::max();
            double distanceToSelf = neighborPosition.distance(selfPosition);

            // Find minimum distance to already selected addresses
            for (const Coord& selectedPosition : selectedPositions) {
                double distance = neighborPosition.distance(selectedPosition);
                minDistance = std::min(minDistance, distance);
            }
            // Additional step: Check distance to pre-selected positions
            for (const Coord& preSelectedPosition : preSelectedPositions) {
                double distanceToPreSelected = neighborPosition.distance(preSelectedPosition);
                minDistance = std::min(minDistance, distanceToPreSelected);
            }

            if (minDistance > farthestDistance && selectedAddressesSet.count(selfAddress) == 0) {
                farthestDistance = minDistance;
                farthestAddress = address;
            }
        }
        // Add the farthest address found to the selected list
        if (!farthestAddress.isUnspecified()) {
            selectedAddresses.push_back(farthestAddress);
            selectedPositions.push_back(neighborPositionTable.getNeighborPosition(farthestAddress));
            selectedAddressesSet.insert(farthestAddress); // Update the set

            // Remove selfAddress after adding the second node
            if (selectedAddresses.size() == 2) {
                auto it = std::find(selectedAddresses.begin(), selectedAddresses.end(), selfAddress);
                if (it != selectedAddresses.end()) {
                    // Remove from vector
                    selectedPositions.erase(selectedPositions.begin() + (it - selectedAddresses.begin()));
                    selectedAddresses.erase(it);
                }
                // Remove from set
                selectedAddressesSet.erase(selfAddress);
            }
        } else {
            break;  // Stop if no further farthest addresses are found
        }
    }

    return selectedAddresses;
}

void OptimizedGeographicGreedyRouting::kHopNeighborInfoToBeaconFFT(const Ptr<OptimizedGeographicGreedyRoutingBeacon>& beacon, size_t m) {
    L3AddressVector oneHopNeighborAddresses = neighborPositionTable.getOneHopNeighborAddresses();
    CoordVector oneHopNeighborPositions;

    CoordVector selectedOneHopNeighborPositions;
    EV_INFO << "Do we go inside FFT greedy k-hop function" << endl;

    // Now call the function
    L3AddressVector selectedOneHopNeighborAddresses = farthestFirstTraversal(oneHopNeighborAddresses, m);

    for (const L3Address& address : selectedOneHopNeighborAddresses) {
        Coord position = neighborPositionTable.getOneHopNeighborPosition(address);
        selectedOneHopNeighborPositions.push_back(position);
    }
    // Assign the vectors to the beacon
    beacon->setOneHopNeighborAddresses(selectedOneHopNeighborAddresses);
    beacon->setOneHopNeighborPositions(selectedOneHopNeighborPositions);
}

// Uses all m slots with Enhanced Farthest-First Traversal on 1-hop neighbors
// and fills any remaining slots from 2-hop neighbors with standard FFT.
void OptimizedGeographicGreedyRouting::kHopNeighborInfoToBeaconEFFT(
    const Ptr<OptimizedGeographicGreedyRoutingBeacon>& beacon,
    size_t m)
{
    L3AddressVector oneHop = neighborPositionTable.getOneHopNeighborAddresses();
    L3AddressVector selectedOneHop = enhancedFarthestFirstTraversal(oneHop, 1, m);

    CoordVector oneHopPositions;
    for (const auto& addr : selectedOneHop)
        oneHopPositions.push_back(neighborPositionTable.getOneHopNeighborPosition(addr));

    size_t remaining = (m > selectedOneHop.size()) ? (m - selectedOneHop.size()) : 0;
    L3AddressVector selectedTwoHop;
    CoordVector twoHopPositions;
    if (remaining > 0) {
        L3AddressVector twoHop = neighborPositionTable.getTwoHopNeighborAddresses();
        selectedTwoHop = farthestFirstTraversal(twoHop, remaining);

        for (const auto& addr : selectedTwoHop)
            twoHopPositions.push_back(neighborPositionTable.getTwoHopNeighborPosition(addr));
    }

    beacon->setOneHopNeighborAddresses(selectedOneHop);
    beacon->setOneHopNeighborPositions(oneHopPositions);

    if (!selectedTwoHop.empty()) {
        beacon->setTwoHopNeighborAddresses(selectedTwoHop);
        beacon->setTwoHopNeighborPositions(twoHopPositions);
    }
}

void OptimizedGeographicGreedyRouting::kHopNeighborInfoToBeaconEnforceEFFT(const Ptr<OptimizedGeographicGreedyRoutingBeacon>& beacon, size_t m) {
    // Get 1-hop and 2-hop neighbor addresses and positions
    L3AddressVector oneHopNeighborAddresses = neighborPositionTable.getOneHopNeighborAddresses();
    L3AddressVector twoHopNeighborAddresses = neighborPositionTable.getTwoHopNeighborAddresses();
    L3AddressVector threeHopNeighborAddresses = neighborPositionTable.getThreeHopNeighborAddresses();
    L3AddressVector selectedOneHopNeighborAddresses;
    L3AddressVector selectedTwoHopNeighborAddresses;
    L3AddressVector selectedThreeHopNeighborAddresses;
    CoordVector selectedOneHopNeighborPositions;
    CoordVector selectedTwoHopNeighborPositions;
    CoordVector selectedThreeHopNeighborPositions;

    EV_INFO << "Do we go inside FFT greedy k-hop function" << endl;
    EV_INFO << "m= " << m << endl;
    // Now call the function
    selectedOneHopNeighborAddresses = enhancedFarthestFirstTraversal(oneHopNeighborAddresses, 1, 4);
    for (const L3Address& address : selectedOneHopNeighborAddresses) {
        Coord position = neighborPositionTable.getOneHopNeighborPosition(address);
        selectedOneHopNeighborPositions.push_back(position);
    }

    selectedTwoHopNeighborAddresses = farthestFirstTraversalWithPreSelection(twoHopNeighborAddresses, selectedOneHopNeighborPositions, 1, m-4);
    for (const L3Address& address : selectedTwoHopNeighborAddresses) {
        Coord position = neighborPositionTable.getTwoHopNeighborPosition(address);
        selectedTwoHopNeighborPositions.push_back(position);
    }

    // If fewer than m neighbors were selected, select additional neighbors from 2-hop neighbors
    size_t selectedOneHopCount = selectedOneHopNeighborAddresses.size();
    size_t selectedTwoHopCount = selectedTwoHopNeighborAddresses.size();
    size_t remaining = m - selectedOneHopCount -selectedTwoHopCount;

    EV_INFO << "Selected 1-hop nodes: " << selectedOneHopCount <<" nodes, Selected 2-hop nodes: " << selectedTwoHopCount << " nodes, Still we can select " << remaining << " nodes from 3-hop neighborhood." << endl;

    if (remaining > 0) {
        // Combining the two vectors
        CoordVector combinedSelectedPositions;
        // Insert the elements of the first vector
        combinedSelectedPositions.insert(combinedSelectedPositions.end(),
                                selectedOneHopNeighborPositions.begin(),
                                selectedOneHopNeighborPositions.end());
        // Insert the elements of the second vector
        combinedSelectedPositions.insert(combinedSelectedPositions.end(),
                                selectedTwoHopNeighborPositions.begin(),
                                selectedTwoHopNeighborPositions.end());
        selectedThreeHopNeighborAddresses = farthestFirstTraversalWithPreSelection(threeHopNeighborAddresses, combinedSelectedPositions, 1, remaining);

        // Append selected 3-hop neighbors' addresses and positions
        for (const L3Address& address : selectedThreeHopNeighborAddresses) {
            Coord position = neighborPositionTable.getThreeHopNeighborPosition(address);
            selectedThreeHopNeighborPositions.push_back(position);
        }
    }

    size_t selectedThreeHopCount = selectedThreeHopNeighborAddresses.size();
    size_t remaining_one = m - selectedOneHopCount - selectedTwoHopCount - selectedThreeHopCount;

    selectedOneHopCount = selectedOneHopNeighborAddresses.size();
    selectedTwoHopCount = selectedTwoHopNeighborAddresses.size();
    selectedThreeHopCount = selectedThreeHopNeighborAddresses.size();
    size_t remaining_two = m - selectedOneHopCount - selectedTwoHopCount - selectedThreeHopCount;
    L3AddressVector selectedTwoHopNeighborAddresses_1;
    if (remaining_two > 0) {
        CoordVector combinedSelectedPositions;
        // Insert the elements of the first vector
        combinedSelectedPositions.insert(combinedSelectedPositions.end(),
                                selectedOneHopNeighborPositions.begin(),
                                selectedOneHopNeighborPositions.end());
        // Insert the elements of the second vector
        combinedSelectedPositions.insert(combinedSelectedPositions.end(),
                                selectedTwoHopNeighborPositions.begin(),
                                selectedTwoHopNeighborPositions.end());
        // Insert the elements of the third vector
        combinedSelectedPositions.insert(combinedSelectedPositions.end(),
                                selectedThreeHopNeighborPositions.begin(),
                                selectedThreeHopNeighborPositions.end());
            selectedTwoHopNeighborAddresses_1 = farthestFirstTraversalWithoutThreshold(twoHopNeighborAddresses, combinedSelectedPositions, remaining_two);
        // Append selected 1-hop neighbors' addresses and positions
        for (const L3Address& address : selectedTwoHopNeighborAddresses_1) {
            Coord position = neighborPositionTable.getTwoHopNeighborPosition(address);
            selectedTwoHopNeighborPositions.push_back(position);
        }
    }
    selectedTwoHopNeighborAddresses.insert(selectedTwoHopNeighborAddresses.end(),
                                selectedTwoHopNeighborAddresses_1.begin(),
                                selectedTwoHopNeighborAddresses_1.end());

    // If fewer than m neighbors were selected, select additional neighbors from 2-hop neighbors
    selectedOneHopCount = selectedOneHopNeighborAddresses.size();
    selectedTwoHopCount = selectedTwoHopNeighborAddresses.size();
    selectedThreeHopCount = selectedThreeHopNeighborAddresses.size();
    EV_INFO << "Finished Selection: 1-hop nodes: " << selectedOneHopCount << ", 2-hop nodes: " << selectedTwoHopCount << ", 3-hop nodes: " << selectedThreeHopCount << endl;
    // Assign the vectors to the beacon
    beacon->setOneHopNeighborAddresses(selectedOneHopNeighborAddresses);
    beacon->setOneHopNeighborPositions(selectedOneHopNeighborPositions);

    // Assign the vectors to the beacon
    beacon->setTwoHopNeighborAddresses(selectedTwoHopNeighborAddresses);
    beacon->setTwoHopNeighborPositions(selectedTwoHopNeighborPositions);

    beacon->setThreeHopNeighborAddresses(selectedThreeHopNeighborAddresses);
    beacon->setThreeHopNeighborPositions(selectedThreeHopNeighborPositions);

}

L3AddressVector OptimizedGeographicGreedyRouting::selectRandomNeighbors(L3AddressVector& neighborAddresses, size_t m) {
    L3AddressVector selectedNeighborAddresses;
    if (neighborAddresses.empty() || m == 0) {
        return selectedNeighborAddresses; // Return empty if conditions not met
    }

    std::random_device rd;
    std::mt19937 g(rd());

    while (selectedNeighborAddresses.size() < m && !neighborAddresses.empty()) {
        // Generate a random index
        size_t randomIndex = std::uniform_int_distribution<size_t>(0, neighborAddresses.size() - 1)(g);
        // Add the randomly selected address
        selectedNeighborAddresses.push_back(neighborAddresses[randomIndex]);
        // Remove the selected address from the original vector
        neighborAddresses.erase(neighborAddresses.begin() + randomIndex);
    }

    return selectedNeighborAddresses;
}

void OptimizedGeographicGreedyRouting::kHopNeighborInfoToBeaconRandom(const Ptr<OptimizedGeographicGreedyRoutingBeacon>& beacon, size_t m) {
    L3AddressVector oneHopNeighborAddresses = neighborPositionTable.getOneHopNeighborAddresses();
    L3AddressVector twoHopNeighborAddresses = neighborPositionTable.getTwoHopNeighborAddresses();
    CoordVector oneHopNeighborPositions;
    CoordVector twoHopNeighborPositions;

    CoordVector selectedOneHopNeighborPositions;
    EV_INFO << "Do we go inside random greedy k-hop function" << endl;

    L3AddressVector selectedOneHopNeighborAddresses = selectRandomNeighbors(oneHopNeighborAddresses, m);

    for (const L3Address& address : selectedOneHopNeighborAddresses) {
        Coord position = neighborPositionTable.getOneHopNeighborPosition(address);
        selectedOneHopNeighborPositions.push_back(position);
    }
    // Assign the vectors to the beacon
    beacon->setOneHopNeighborAddresses(selectedOneHopNeighborAddresses);
    beacon->setOneHopNeighborPositions(selectedOneHopNeighborPositions);
}

void OptimizedGeographicGreedyRouting::kHopNeighborInfoToBeacon(const Ptr<OptimizedGeographicGreedyRoutingBeacon>& beacon) {
    L3AddressVector oneHopNeighborAddresses = neighborPositionTable.getOneHopNeighborAddresses();
    L3AddressVector twoHopNeighborAddresses = neighborPositionTable.getTwoHopNeighborAddresses();
    CoordVector oneHopNeighborPositions;
    CoordVector twoHopNeighborPositions;

    EV_INFO << "Do we go inside normal greedy k-hop function" << endl;

    for (const L3Address& address : oneHopNeighborAddresses) {
        Coord position = neighborPositionTable.getOneHopNeighborPosition(address);
        oneHopNeighborPositions.push_back(position);
    }
    // Assign the vectors to the beacon
    beacon->setOneHopNeighborAddresses(oneHopNeighborAddresses);
    beacon->setOneHopNeighborPositions(oneHopNeighborPositions);

    // Add 3-hop neighbors
    if (useThreeHopGreedy) {
        for (const L3Address& address : twoHopNeighborAddresses) {
            Coord position = neighborPositionTable.getTwoHopNeighborPosition(address);
            twoHopNeighborPositions.push_back(position);
        }
        // Assign the vectors to the beacon
        beacon->setTwoHopNeighborAddresses(twoHopNeighborAddresses);
        beacon->setTwoHopNeighborPositions(twoHopNeighborPositions);

    }
}

void OptimizedGeographicGreedyRouting::appendNeighborBetweennessToBeacon(const Ptr<OptimizedGeographicGreedyRoutingBeacon>& beacon) {
    // Append betweenness for 1-hop neighbors
    const L3AddressVector& oneHopAddresses = beacon->getOneHopNeighborAddresses();
    DoubleVector oneHopBetweennesses;
    for (const auto& address : oneHopAddresses) {
        double betweenness = neighborPositionTable.getOneHopNeighborBetweenness(address);
        oneHopBetweennesses.push_back(betweenness);
    }
    beacon->setOneHopNeighborBetweennesses(oneHopBetweennesses);

    // Append betweenness for 2-hop neighbors, if any
    const L3AddressVector& twoHopAddresses = beacon->getTwoHopNeighborAddresses();
    DoubleVector twoHopBetweennesses;
    for (const auto& address : twoHopAddresses) {
        double betweenness = neighborPositionTable.getTwoHopNeighborBetweenness(address);
        twoHopBetweennesses.push_back(betweenness);
    }
    beacon->setTwoHopNeighborBetweennesses(twoHopBetweennesses);

    // Append betweenness for 3-hop neighbors, if any
    const L3AddressVector& threeHopAddresses = beacon->getThreeHopNeighborAddresses();
    DoubleVector threeHopBetweennesses;
    for (const auto& address : threeHopAddresses) {
        double betweenness = neighborPositionTable.getThreeHopNeighborBetweenness(address);
        threeHopBetweennesses.push_back(betweenness);
    }
    beacon->setThreeHopNeighborBetweennesses(threeHopBetweennesses);
}

int OptimizedGeographicGreedyRouting::getAppPacketQueueLength() const {
    if (enableLoadBalancing) {
        if (!macModule) {
            throw cRuntimeError("MAC module does not exist while load balancing is enabled.");
        }
        // Call the method directly on the macModule using a method defined in AbstractLdacsTdmaMac
        auto mac = check_and_cast<AbstractLdacsTdmaMac*>(macModule);
        return mac->getAppPacketQueueLength();
    } else {
        return 0;  // Assume queue length is 0 if load balancing is not enabled
    }
}

void OptimizedGeographicGreedyRouting::appendNeighborQueueLengthToBeacon(const Ptr<OptimizedGeographicGreedyRoutingBeacon>& beacon) {
    // Append queue length for 1-hop neighbors
    const L3AddressVector& oneHopAddresses = beacon->getOneHopNeighborAddresses();
    IntegerVector oneHopQueueLengths;
    for (const auto& address : oneHopAddresses) {
        int queueLength = neighborPositionTable.getOneHopNeighborQueueLength(address);
        oneHopQueueLengths.push_back(queueLength);
    }
    beacon->setOneHopNeighborQueueLengths(oneHopQueueLengths);

    // Append queue length for 2-hop neighbors, if any
    const L3AddressVector& twoHopAddresses = beacon->getTwoHopNeighborAddresses();
    IntegerVector twoHopQueueLengths;
    for (const auto& address : twoHopAddresses) {
        int queueLength = neighborPositionTable.getTwoHopNeighborQueueLength(address);
        twoHopQueueLengths.push_back(queueLength);
    }
    beacon->setTwoHopNeighborQueueLengths(twoHopQueueLengths);

    // Append queue length for 3-hop neighbors, if any
    const L3AddressVector& threeHopAddresses = beacon->getThreeHopNeighborAddresses();
    IntegerVector threeHopQueueLengths;
    for (const auto& address : threeHopAddresses) {
        int queueLength = neighborPositionTable.getThreeHopNeighborQueueLength(address);
        threeHopQueueLengths.push_back(queueLength);
    }
    beacon->setThreeHopNeighborQueueLengths(threeHopQueueLengths);
}

std::vector<std::pair<L3Address, Coord>> OptimizedGeographicGreedyRouting::getAllNeighborsWithPositionsIncludingSelf() const {
    std::vector<std::pair<L3Address, Coord>> allNeighbors;

    // First, add self to ensure it's at the first index
    L3Address selfAddress = getSelfAddress();
    Coord selfPosition = mobility->getCurrentPosition();
    allNeighbors.push_back({selfAddress, selfPosition});

    // Retrieve and add all other neighbors
    auto neighborPositions = neighborPositionTable.getAllNeighborsWithPositions();
    for (const auto& neighbor : neighborPositions) {
        if (neighbor.first != selfAddress) {  // Ensure not to re-add self
            allNeighbors.push_back(neighbor);
        }
    }

    return allNeighbors;
}

std::vector<std::vector<int>> OptimizedGeographicGreedyRouting::createAdjacencyMatrix(const std::vector<std::pair<L3Address, Coord>>& positions, const std::map<L3Address, int>& queueLengths) {
    int n = positions.size();
    std::vector<std::vector<int>> matrix(n, std::vector<int>(n, 0));

    for (int i = 0; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
            if (positions[i].second.distance(positions[j].second) <= commRange) {
                if (enableLoadBalancing) {
                    int queueLengthSum = queueLengths.at(positions[i].first) + queueLengths.at(positions[j].first);
                    int queueLengthMax = matrix[j][i] = std::max(queueLengths.at(positions[i].first), queueLengths.at(positions[j].first));
                    if (queueLengthMax > 1) {
                        matrix[i][j] = matrix[j][i] = 2 * queueLengthSum;
                    } else {
                        matrix[i][j] = matrix[j][i] = 1; // Default weight when queue length sum <= 10
                    }
                } else {
                    matrix[i][j] = matrix[j][i] = 1;
                }
            }
        }
    }
    return matrix;
}

std::map<L3Address, double> OptimizedGeographicGreedyRouting::calculateBetweenness(const std::vector<std::vector<int>>& adjacencyMatrix, const std::vector<L3Address>& addresses, bool normalize = false) {
    int n = addresses.size();
    std::map<L3Address, double> betweenness;

    // Initialize betweenness scores
    for (auto& addr : addresses) {
        betweenness[addr] = 1.0; // by default it is 1
    }

    // Iterate over all nodes as sources
    for (int s = 0; s < n; ++s) {
        std::stack<int> S;
        std::vector<std::vector<int>> P(n);  // Predescessors on shortest paths
        std::vector<int> sigma(n, 0), d(n, -1);  // sigma: number of shortest paths, d: distance
        std::vector<double> delta(n, 0.0);  // Dependency scores
        std::queue<int> Q;  // Queue for BFS

        sigma[s] = 1;  // There's always one shortest path from a node to itself
        d[s] = 0;  // Distance from s to itself is 0
        Q.push(s);

        // BFS from source s
        while (!Q.empty()) {
            int v = Q.front();
            Q.pop();
            S.push(v);

            for (int w = 0; w < n; ++w) {
                // Check for adjacency and path discovery
                if (adjacencyMatrix[v][w]) {
                    // w found for the first time?
                    if (d[w] < 0) {
                        Q.push(w);
                        d[w] = d[v] + 1;
                    }
                    // Shortest path to w via v?
                    if (d[w] == d[v] + 1) {
                        sigma[w] += sigma[v];
                        P[w].push_back(v);
                    }
                }
            }
        }

        // Back-propagation of dependencies
        while (!S.empty()) {
            int w = S.top();
            S.pop();
            double coeff = (1.0 + delta[w]) / sigma[w];  // Coefficient for dependency accumulation
            for (int v : P[w]) {
                delta[v] += sigma[v] * coeff;  // Accumulate dependencies
            }
            if (w != s) {
                betweenness[addresses[w]] += delta[w];  // Update betweenness if not the source
            }
        }

        // Normalize the betweenness values if required
        if (normalize && n > 2) {
            double scale = 2.0 / ((n - 1) * (n - 2)); // Normalization factor for undirected graphs
            for (auto& kv : betweenness) {
                kv.second *= scale;
            }
        }

    }

    // Increment each betweenness value by 1 (should find a solution when normalization is used what to do here)
    for (auto& entry : betweenness) {
        entry.second += 1.0;
    }

    return betweenness;
}

double OptimizedGeographicGreedyRouting::getSelfBetweenness() {
    auto positions = getAllNeighborsWithPositionsIncludingSelf();
    std::vector<L3Address> addresses;
    std::map<L3Address, int> queueLengths = neighborPositionTable.getAllNeighborsWithQueueLength();

    // Ensure the self address is included and set the correct queue length
    for (const auto& p : positions) {
        addresses.push_back(p.first);
        if (p.first == getSelfAddress()) {
            queueLengths[p.first] = getAppPacketQueueLength();
        }
    }

    auto adjacencyMatrix = createAdjacencyMatrix(positions, queueLengths);

    std::map<L3Address, double> betweennessScores;
    if (enableLoadBalancing) {
        betweennessScores = calculateBetweenness(adjacencyMatrix, addresses);
    } else {
        betweennessScores = calculateBetweenness(adjacencyMatrix, addresses);
    }

    // Check if selfAddress is in the betweennessScores map, return the value if present.
    if (betweennessScores.find(getSelfAddress()) != betweennessScores.end()) {
        return betweennessScores[getSelfAddress()];
    }
    // Return 1 if selfAddress is not found, indicating no defined betweenness.
    return 1.0;
}

const Ptr<OptimizedGeographicGreedyRoutingBeacon> OptimizedGeographicGreedyRouting::createBeacon()
{
    const auto& beacon = makeShared<OptimizedGeographicGreedyRoutingBeacon>();
    beacon->setAddress(getSelfAddress());
    beacon->setPosition(mobility->getCurrentPosition());
    beacon->setBetweenness(getSelfBetweenness());

    // Set queue length based on enableLoadBalancing
    int queueLength = getAppPacketQueueLength();
    beacon->setQueueLength(queueLength);
    EV_INFO << "Application Packet Queue Length: " << getAppPacketQueueLength() << endl;

    if (useEFFT) {
        // Add neighbors to the beacon using Enhanced FFT selection method
        if (useEnforceEFFT) {
            kHopNeighborInfoToBeaconEnforceEFFT(beacon, numberOfSelectedNeighbors);
        }

        else {
            kHopNeighborInfoToBeaconEFFT(beacon, numberOfSelectedNeighbors);
        }
    }
    else if (useTwoHopGreedy || useThreeHopGreedy) {
        // Apply FFT algorithm
        if (useFFT) {
            // Add the k-hop neighbors to the beacon using FFT selection method
            kHopNeighborInfoToBeaconFFT(beacon, numberOfSelectedNeighbors);
        }

        // Apply random selection
        else if (useRandom) {
            // Add a subset of the k-hop neighbors to the beacon using Random selection method
            kHopNeighborInfoToBeaconRandom(beacon, numberOfSelectedNeighbors);
        }
        // Regular two-hop greedy approach
        else {
            // Add a subset of the k-hop neighbors to the beacon
            kHopNeighborInfoToBeacon(beacon);
        }
    }

    // Append betweenness and queue lengths values to the beacon after all neighbor information has been processed
    appendNeighborBetweennessToBeacon(beacon);
    appendNeighborQueueLengthToBeacon(beacon);

    // Calculate and set the chunk length
    int numOneHopNeighbors = beacon->getOneHopNeighborAddresses().size();
    int numTwoHopNeighbors = beacon->getTwoHopNeighborAddresses().size();
    int numThreeHopNeighbors = beacon->getThreeHopNeighborAddresses().size();
    int chunkLength = addressByteLength + positionByteLength + sequenceByteLength
                      + numOneHopNeighbors * (addressByteLength + positionByteLength + sequenceByteLength + hopsByteLength + betweenessByteLength)
                      + numTwoHopNeighbors * (addressByteLength + positionByteLength + sequenceByteLength + hopsByteLength + betweenessByteLength)
                      + numThreeHopNeighbors * (addressByteLength + positionByteLength + sequenceByteLength + hopsByteLength + betweenessByteLength);
    beacon->setChunkLength(B(chunkLength));
    return beacon;
}

void OptimizedGeographicGreedyRouting::sendBeacon(const Ptr<OptimizedGeographicGreedyRoutingBeacon>& beacon)
{
    EV_INFO << "Sending beacon: address = " << beacon->getAddress() << ", position = " << beacon->getPosition() << endl;
    int beaconLengthBytes = B(beacon->getChunkLength()).get(); // Gets the length of the beacon in bytes
    Packet *udpPacket = new Packet("OptimizedGeographicGreedyRoutingBeacon");
    udpPacket->insertAtBack(beacon);
    auto udpHeader = makeShared<UdpHeader>();
    udpHeader->setSourcePort(GREEDY_UDP_PORT);
    udpHeader->setDestinationPort(GREEDY_UDP_PORT);
    udpHeader->setCrcMode(CRC_DISABLED);
    udpPacket->insertAtFront(udpHeader);
    auto addresses = udpPacket->addTag<L3AddressReq>();
    addresses->setSrcAddress(getSelfAddress());
    addresses->setDestAddress(addressType->getLinkLocalManetRoutersMulticastAddress());
    udpPacket->addTag<HopLimitReq>()->setHopLimit(255);
    udpPacket->addTag<PacketProtocolTag>()->setProtocol(&Protocol::manet);
    udpPacket->addTag<DispatchProtocolReq>()->setProtocol(addressType->getNetworkProtocol());
    sendUdpPacket(udpPacket);
    if (simTime() >= startRecordingTime && (simTime() <= stopRecordingTime || stopRecordingTime == -1)) {
        emit(beaconSentBytesSignal, beaconLengthBytes);
        emit(beaconSentCountSignal, 1);
    }
}

void OptimizedGeographicGreedyRouting::processBeacon(Packet *packet)
{
    const auto& beacon = packet->peekAtFront<OptimizedGeographicGreedyRoutingBeacon>();
    EV_INFO << "Processing beacon: address = " << beacon->getAddress()
            << ", position = " << beacon->getPosition()
            << ", betweeness centrality = " << beacon->getBetweenness()
            << ", queue length = " << beacon->getQueueLength() << endl;

    // Update the position table for the beacon sender
    neighborPositionTable.setPositionBasedOnHops(beacon->getAddress(), beacon->getPosition(), beacon->getAddress(), beacon->getBetweenness(), beacon->getQueueLength(), 1);

    // Get the viaAddress (address of the beacon sender)
    L3Address viaAddress = beacon->getAddress();

    // Step 1: Retrieve addresses from the position table with viaAddress
    L3AddressVector twoHopNeighborsFromTableViaSender = neighborPositionTable.getTwoHopNeighborsWithViaAddress(viaAddress);
    L3AddressVector threeHopNeighborsFromTableViaSender = neighborPositionTable.getThreeHopNeighborsWithViaAddress(viaAddress);
    L3AddressVector fourHopNeighborsFromTableViaSender = neighborPositionTable.getFourHopNeighborsWithViaAddress(viaAddress);
    // Step 2: Prune any stale entries learned via X
    // Removing from two-hop neighbors
    for (const auto& addr : twoHopNeighborsFromTableViaSender) {
        if (std::find(beacon->getOneHopNeighborAddresses().begin(),
                      beacon->getOneHopNeighborAddresses().end(),
                      addr)
            == beacon->getOneHopNeighborAddresses().end())
        {
            neighborPositionTable.removeViaAddressFromTwoHop(addr, viaAddress);
        }
    }
    // Removing from three-hop neighbors
    for (const auto& addr : threeHopNeighborsFromTableViaSender) {
        if (std::find(beacon->getTwoHopNeighborAddresses().begin(),
                      beacon->getTwoHopNeighborAddresses().end(),
                      addr)
            == beacon->getTwoHopNeighborAddresses().end())
        {
            neighborPositionTable.removeViaAddressFromThreeHop(addr, viaAddress);
        }
    }
    // Removing from four-hop neighbors
    for (const auto& addr : fourHopNeighborsFromTableViaSender) {
        if (std::find(beacon->getThreeHopNeighborAddresses().begin(),
                      beacon->getThreeHopNeighborAddresses().end(),
                      addr)
            == beacon->getThreeHopNeighborAddresses().end())
        {
            neighborPositionTable.removeViaAddressFromFourHop(addr, viaAddress);
        }
    }

    // Step 3: Update position table with new neighbor information from the beacon
    // one-hop neighbors in the beacon are two-hop neighbors for this node
    const auto& twoHopNeighborAddresses = beacon->getOneHopNeighborAddresses();
    const auto& twoHopNeighborPositions = beacon->getOneHopNeighborPositions();
    const auto& twoHopNeighborBetweennesses = beacon->getOneHopNeighborBetweennesses();
    const auto& twoHopNeighborQueueLengths = beacon->getOneHopNeighborQueueLengths();

    for (size_t i = 0; i < twoHopNeighborAddresses.size(); ++i) {
        // Do not add if the address is the node's own address
        if (twoHopNeighborAddresses[i] != getSelfAddress()) {
            // Set position for each two-hop neighbor in the table
            neighborPositionTable.setPositionBasedOnHops(twoHopNeighborAddresses[i], twoHopNeighborPositions[i], beacon->getAddress(), twoHopNeighborBetweennesses[i], twoHopNeighborQueueLengths[i], 2);

            // Retrieve and print the position to verify it's set correctly
            Coord retrievedPosition = neighborPositionTable.getTwoHopNeighborPosition(twoHopNeighborAddresses[i]);
            double retrievedBetweenness = neighborPositionTable.getTwoHopNeighborBetweenness(twoHopNeighborAddresses[i]);
            int retrievedQueueLength = neighborPositionTable.getTwoHopNeighborQueueLength(twoHopNeighborAddresses[i]);

            // Check if the position for this neighbor is available
            if (neighborPositionTable.hasTwoHopNeighborPosition(twoHopNeighborAddresses[i])) {
                EV_INFO << "Two-hop Neighbor "
                        << ": address = " << twoHopNeighborAddresses[i]
                        << ", position = " << retrievedPosition
                        << ", betweenness = " << retrievedBetweenness
                        << ", queue length = " << retrievedQueueLength << endl;
            }
        }
    }

    // two-hop neighbors in the beacon are three-hop neighbors for this node
    const auto& threeHopNeighborAddresses = beacon->getTwoHopNeighborAddresses();
    const auto& threeHopNeighborPositions = beacon->getTwoHopNeighborPositions();
    const auto& threeHopNeighborBetweennesses = beacon->getTwoHopNeighborBetweennesses();
    const auto& threeHopNeighborQueueLengths = beacon->getTwoHopNeighborQueueLengths();

    for (size_t i = 0; i < threeHopNeighborAddresses.size(); ++i) {
        // Do not add if the address is the node's own address
        if (threeHopNeighborAddresses[i] != getSelfAddress()) {
            // Set position for each three-hop neighbor in the table
            neighborPositionTable.setPositionBasedOnHops(threeHopNeighborAddresses[i], threeHopNeighborPositions[i], beacon->getAddress(), threeHopNeighborBetweennesses[i], threeHopNeighborQueueLengths[i], 3);

            // Retrieve and print the position to verify it's set correctly
            Coord retrievedPosition = neighborPositionTable.getThreeHopNeighborPosition(threeHopNeighborAddresses[i]);
            double retrievedBetweenness = neighborPositionTable.getThreeHopNeighborBetweenness(threeHopNeighborAddresses[i]);
            int retrievedQueueLength = neighborPositionTable.getThreeHopNeighborQueueLength(threeHopNeighborAddresses[i]);

            // Check if the position for this neighbor is available
            if (neighborPositionTable.hasThreeHopNeighborPosition(threeHopNeighborAddresses[i])) {
                EV_INFO << "Three-hop Neighbor "
                        << ": address = " << threeHopNeighborAddresses[i]
                        << ", position = " << retrievedPosition
                        << ", betweenness = " << retrievedBetweenness
                        << ", queue length = " << retrievedQueueLength << endl;
            }
        }
    }

    // three-hop neighbors in the beacon are four-hop neighbors for this node
    const auto& fourHopNeighborAddresses = beacon->getThreeHopNeighborAddresses();
    const auto& fourHopNeighborPositions = beacon->getThreeHopNeighborPositions();
    const auto& fourHopNeighborBetweennesses = beacon->getThreeHopNeighborBetweennesses();
    const auto& fourHopNeighborQueueLengths = beacon->getThreeHopNeighborQueueLengths();

    for (size_t i = 0; i < fourHopNeighborAddresses.size(); ++i) {
        // Do not add if the address is the node's own address
        if (fourHopNeighborAddresses[i] != getSelfAddress()) {
            // Set position for each four-hop neighbor in the table
            neighborPositionTable.setPositionBasedOnHops(fourHopNeighborAddresses[i], fourHopNeighborPositions[i], beacon->getAddress(), fourHopNeighborBetweennesses[i], fourHopNeighborQueueLengths[i], 4);

            // Retrieve and print the position to verify it's set correctly
            Coord retrievedPosition = neighborPositionTable.getFourHopNeighborPosition(fourHopNeighborAddresses[i]);
            double retrievedBetweenness = neighborPositionTable.getFourHopNeighborBetweenness(fourHopNeighborAddresses[i]);
            int retrievedQueueLength = neighborPositionTable.getFourHopNeighborQueueLength(fourHopNeighborAddresses[i]);

            // Check if the position for this neighbor is available
            if (neighborPositionTable.hasFourHopNeighborPosition(fourHopNeighborAddresses[i])) {
                EV_INFO << "Four-hop Neighbor "
                        << ": address = " << fourHopNeighborAddresses[i]
                        << ", position = " << retrievedPosition
                        << ", betweenness = " << retrievedBetweenness
                        << ", queue length = " << retrievedQueueLength << endl;
            }
        }
    }

    delete packet;
}

//
// handling packets
//

OptimizedGeographicGreedyRoutingOption *OptimizedGeographicGreedyRouting::createOptimizedGeographicGreedyRoutingOption(L3Address destination)
{
    OptimizedGeographicGreedyRoutingOption *greedyOption = new OptimizedGeographicGreedyRoutingOption();
    greedyOption->setRoutingMode(GREEDY_ROUTING);
    int destination_index = findClosestGroundStation();
    const Coord GroundStationLocation = Coord(ground_stations_coordinates_array[destination_index][0], ground_stations_coordinates_array[destination_index][1], ground_stations_coordinates_array[destination_index][2]);
    EV_INFO << "Ground station (Destination) position = " << GroundStationLocation << endl;
    greedyOption->setDestinationPosition(GroundStationLocation);
    greedyOption->setLength(computeOptionLength(greedyOption));
    return greedyOption;
}

int OptimizedGeographicGreedyRouting::computeOptionLength(OptimizedGeographicGreedyRoutingOption *option)
{
    int positionsBytes = positionByteLength;
    int addressesBytes = addressByteLength;
    // type and length
    int tlBytes = 1 + 1;

    return tlBytes + positionsBytes + addressesBytes;
}

//
// configuration
//

void OptimizedGeographicGreedyRouting::configureInterfaces()
{
    // join multicast groups
    cPatternMatcher interfaceMatcher(interfaces, false, true, false);
    for (int i = 0; i < interfaceTable->getNumInterfaces(); i++) {
        InterfaceEntry *interfaceEntry = interfaceTable->getInterface(i);
        if (interfaceEntry->isMulticast() && interfaceMatcher.matches(interfaceEntry->getInterfaceName()))
            interfaceEntry->joinMulticastGroup(addressType->getLinkLocalManetRoutersMulticastAddress());
    }
}

//
// position
//

PositionTableModified OptimizedGeographicGreedyRouting::globalPositionTable;

void OptimizedGeographicGreedyRouting::storePositionInGlobalRegistry(const L3Address& address, const Coord& position, const L3Address& viaAddress, double betweenness, int queueLength) const
{
    globalPositionTable.setOneHopNeighborPosition(address, position, viaAddress, betweenness, queueLength);
}

void OptimizedGeographicGreedyRouting::storeSelfPositionInGlobalRegistry() const
{
    auto selfAddress = getSelfAddress();
    if (!selfAddress.isUnspecified())
        storePositionInGlobalRegistry(selfAddress, mobility->getCurrentPosition(), selfAddress, 0, 0); // Initially set the betweeness and queue length as 0
}

Coord OptimizedGeographicGreedyRouting::getNeighborPosition(const L3Address& address) const
{
    return neighborPositionTable.getOneHopNeighborPosition(address);
}

//
// address
//

L3Address OptimizedGeographicGreedyRouting::getSelfAddress() const
{
    L3Address ret = routingTable->getRouterIdAsGeneric();
#ifdef WITH_IPv6
    if (ret.getType() == L3Address::IPv6) {
        for (int i = 0; i < interfaceTable->getNumInterfaces(); i++) {
            InterfaceEntry *ie = interfaceTable->getInterface(i);
            if ((!ie->isLoopback())) {
                if (auto ipv6Data = ie->findProtocolData<Ipv6InterfaceData>()) {
                    ret = ipv6Data->getPreferredAddress();
                    break;
                }
            }
        }
    }
#endif
    return ret;
}

//
// neighbor
//

// Get next expiration time for 1-hop neighbors
simtime_t OptimizedGeographicGreedyRouting::getNextOneHopNeighborExpiration()
{
    simtime_t oldestPosition = neighborPositionTable.getOldestOneHopPosition();
    if (oldestPosition == SimTime::getMaxTime())
        return oldestPosition;
    else
        return oldestPosition + neighborValidityInterval;
}

// Get next expiration time for 2-hop neighbors
simtime_t OptimizedGeographicGreedyRouting::getNextTwoHopNeighborExpiration()
{
    simtime_t oldestPosition = neighborPositionTable.getOldestTwoHopPosition();
    if (oldestPosition == SimTime::getMaxTime())
        return oldestPosition;
    else
        return oldestPosition + neighborValidityInterval;
}

// Get next expiration time for 3-hop neighbors
simtime_t OptimizedGeographicGreedyRouting::getNextThreeHopNeighborExpiration()
{
    simtime_t oldestPosition = neighborPositionTable.getOldestThreeHopPosition();
    if (oldestPosition == SimTime::getMaxTime())
        return oldestPosition;
    else
        return oldestPosition + neighborValidityInterval;
}

// Get next expiration time for 4-hop neighbors
simtime_t OptimizedGeographicGreedyRouting::getNextFourHopNeighborExpiration()
{
    simtime_t oldestPosition = neighborPositionTable.getOldestFourHopPosition();
    if (oldestPosition == SimTime::getMaxTime())
        return oldestPosition;
    else
        return oldestPosition + neighborValidityInterval;
}

// Purge old 1-hop neighbors and 2-hop neighbors
void OptimizedGeographicGreedyRouting::purgeNeighbors() {
    // Purge old 1-hop neighbors
    neighborPositionTable.removeOldOneHopNeighborPositions(simTime() - neighborValidityInterval);

    // Purge old 2-hop neighbors
    neighborPositionTable.removeOldTwoHopNeighborPositions(simTime() - neighborValidityInterval);

    // Purge old 3-hop neighbors
    neighborPositionTable.removeOldThreeHopNeighborPositions(simTime() - neighborValidityInterval);

    // Purge old 4-hop neighbors
    neighborPositionTable.removeOldFourHopNeighborPositions(simTime() - neighborValidityInterval);
}

//
// next hop
//

L3Address OptimizedGeographicGreedyRouting::findNextHop(const L3Address& destination, OptimizedGeographicGreedyRoutingOption *greedyOption)
{
    m distanceToGroundStation = m(mobility->getCurrentPosition().distance(greedyOption->getDestinationPosition()));
    EV_INFO << "The distance to the ground station = " << km(distanceToGroundStation) << endl;
    if (distanceToGroundStation <= groundStationRange) {
        EV_INFO << "The ground station is within communication range" << endl;
        return destination; // The next hop is the destination (the ground station)
    }
    switch (greedyOption->getRoutingMode()) {
        case GREEDY_ROUTING: return findExpectedAdvanceNextHop(destination, greedyOption);
        case BACKUP_ROUTING: return findExpectedDirectionalAdvanceNextHop(destination, greedyOption);
        default: throw cRuntimeError("Unknown routing mode");
    }
}

int OptimizedGeographicGreedyRouting::calculateNthPercentile(const std::map<L3Address, int>& queueLengths, double percentile) {
    std::vector<int> lengths;
    for (const auto& entry : queueLengths) {
        lengths.push_back(entry.second);
    }

    if (lengths.empty()) return 0;

    std::sort(lengths.begin(), lengths.end());

    size_t index = std::ceil((percentile / 100.0) * lengths.size()) - 1;
    return lengths[index];
}

L3Address OptimizedGeographicGreedyRouting::findExpectedAdvanceNextHop(
    const L3Address& destination,
    OptimizedGeographicGreedyRoutingOption *greedyOption)
{
    EV_DEBUG << "Finding next hop using greedy routing: destination = " << destination << endl;
    L3Address selfAddress = getSelfAddress();
    Coord selfPosition = mobility->getCurrentPosition();
    double selfBetweeness = getSelfBetweenness();
    const L3Address& prevNode = greedyOption->getSenderAddress();
    Coord destinationPosition = greedyOption->getDestinationPosition();
    double selfDistance = destinationPosition.distance(selfPosition) / 1000;
    double bestAdvance = 4 * commRange / 1000;  // Very low start value for best advance calculation
    double angle = 0;

    // Calculate queue lengths and the 80th percentile
    std::map<L3Address, int> queueLengths = neighborPositionTable.getOneHopNeighborsWithQueueLength();

    int Q_thr = calculateNthPercentile(queueLengths, percentile);
    EV_INFO << "80th percentile of queue lengths: " << Q_thr << endl;

    // Find the maximum queue length
    int maxQueueLength = std::max_element(queueLengths.begin(), queueLengths.end(),
                                           [](const std::pair<L3Address, int>& a, const std::pair<L3Address, int>& b) {
                                               return a.second < b.second;
                                           })->second;
    EV_INFO << "Maximum queue length: " << maxQueueLength << endl;

    // Determine the queue threshold
    int queueThreshold = Q_thr;

    // Print all queue lengths
    EV_INFO << "Queue lengths of all neighbors within 3 hops:" << endl;
    for (const auto& entry : queueLengths) {
        EV_INFO << "Neighbor: " << entry.first << ", Queue Length: " << entry.second;
        if (entry.second > queueThreshold) {
            EV_INFO << " (larger than threshold)";
        }
        EV_INFO << endl;
    }

    // Retrieve all neighbors' positions and betweenness
    std::map<L3Address, Coord> allNeighborsPositions = neighborPositionTable.getAllNeighborsWithPositions();
    std::map<L3Address, double> allNeighborsBetweenness = neighborPositionTable.getAllNeighborsWithBetweenness();

    // Include self betweenness
    allNeighborsBetweenness[selfAddress] = selfBetweeness;

    // Precompute distances+advances, and normalized betweenness
    calculateNeighborDistancesAndAdvances(destinationPosition);
    calculateAndNormalizeBetweenness();

    // Best‐expected‐advance scan (hops 1–4)
    double bestExpectedAdvance = pow(bestAdvance, distanceBetweennessWeightingFactor)
                               * transformedBetweenness[selfAddress];
    L3Address bestNeighbor;
    L3AddressVector oneHopNeighborAddresses = neighborPositionTable.getOneHopNeighborAddresses();
    EV_INFO << "Print addresses in the beacon: 1-hop: ";
    for (const auto& addr : oneHopNeighborAddresses) {
        EV_INFO << addr << " ";
    }
    EV_INFO << ", 2-hop: ";
    for (const auto& addr : neighborPositionTable.getTwoHopNeighborAddresses()) {
        EV_INFO << addr << " ";
    }
    EV_INFO << ", 3-hop: ";
    for (const auto& addr : neighborPositionTable.getThreeHopNeighborAddresses()) {
        EV_INFO << addr << " ";
    }
    EV_INFO << ", 4-hop: ";
    for (const auto& addr : neighborPositionTable.getFourHopNeighborAddresses()) {
        EV_INFO << addr << " ";
    }
    EV_INFO << endl;

    // 1-hop
    for (auto& neighborAddress: oneHopNeighborAddresses) {
        if (enableLoadBalancing && queueLengths[neighborAddress] > queueThreshold) {
            continue;
        }
        Coord neighborPosition = allNeighborsPositions[neighborAddress];
        double advance = transformedAdvances[neighborAddress];
        double betweenness = transformedBetweenness[neighborAddress];
        double expectedAdvance = advance * betweenness;
        EV_INFO << "advance: " << advance << ", betweeness: " << betweenness
                << ", expected advance: " << expectedAdvance << endl;
        double oneHopNeighborDistance = selfPosition.distance(neighborPosition) / 1000;
        if (neighborAddress != prevNode
            && expectedAdvance > bestExpectedAdvance
            && oneHopNeighborDistance < (commRange - forwardingRadiusReduction)/1000) {
            EV_INFO << "We found someone in 1-hop: " << neighborAddress << endl;
            bestExpectedAdvance = expectedAdvance;
            bestNeighbor = neighborAddress;
        }
    }
    // 2-hop
    L3AddressVector twoHopNeighborAddresses = neighborPositionTable.getTwoHopNeighborAddresses();
    for (auto& neighborAddress : twoHopNeighborAddresses) {
        // same metric‐computation as before
        double advance        = pow(neighborAdvances[neighborAddress], distanceBetweennessWeightingFactor);
        double betweenness    = transformedBetweenness[neighborAddress];
        double expectedAdvance= advance * betweenness;
        EV_INFO << "advance: " << advance
                << ", betweeness: " << betweenness
                << ", expected advance: " << expectedAdvance << endl;

        // only if this k-hop beats the best so far…
        if (expectedAdvance > bestExpectedAdvance) {
            EV_INFO << "We found someone in 2-hop: " << neighborAddress << endl;

            // 1) gather all direct-via candidates for this dest
            auto vias = neighborPositionTable.getTwoHopNeighborViaAddresses(neighborAddress);
            EV_INFO << "    vias (most recent last):";
            for (auto& v : vias) EV_INFO << " " << v;
            EV_INFO << endl;

            // 2) pick the via with the *maximum* raw distance‐reduction (selfDistance – neighborDistance[via])
            double bestViaRawAdv = -1e9;
            L3Address bestVia;
            for (auto& via : vias) {
                // same load-balancing check
                if (enableLoadBalancing && queueLengths[via] > queueThreshold)
                    continue;
                // radius-reduction check
                Coord viaPos = neighborPositionTable.getOneHopNeighborPosition(via);
                double linkDist = selfPosition.distance(viaPos) / 1000;
                if (via == prevNode || linkDist >= (commRange - forwardingRadiusReduction)/1000)
                    continue;
                // compute via’s raw advance
                double rawAdv = selfDistance - neighborDistances[via];
                if (rawAdv > bestViaRawAdv) {
                    bestViaRawAdv = rawAdv;
                    bestVia       = via;
                }
            }

            // 3) if we found a viable via, now commit to this dest’s metric
            if (!bestVia.isUnspecified()) {
                bestExpectedAdvance = expectedAdvance;
                bestNeighbor        = bestVia;
            }
        }
    }
    // 3-hop
    L3AddressVector threeHopNeighborAddresses = neighborPositionTable.getThreeHopNeighborAddresses();
    for (auto& neighborAddress : threeHopNeighborAddresses) {
        double advance        = pow(neighborAdvances[neighborAddress], distanceBetweennessWeightingFactor);
        double betweenness    = transformedBetweenness[neighborAddress];
        double expectedAdvance= advance * betweenness;
        EV_INFO << "advance: " << advance
                << ", betweeness: " << betweenness
                << ", expected advance: " << expectedAdvance << endl;

        if (expectedAdvance > bestExpectedAdvance) {
            EV_INFO << "We found someone in 3-hop: " << neighborAddress << endl;

            // 1) gather all direct-via candidates for this dest
            auto vias = neighborPositionTable.getThreeHopNeighborViaAddresses(neighborAddress);
            EV_INFO << "    vias (most recent last):";
            for (auto& v : vias) EV_INFO << " " << v;
            EV_INFO << endl;

            double bestViaRawAdv = -1e9;
            L3Address bestVia;
            for (auto& via : vias) {
                if (enableLoadBalancing && queueLengths[via] > queueThreshold)
                    continue;
                Coord viaPos = neighborPositionTable.getOneHopNeighborPosition(via);
                double linkDist = selfPosition.distance(viaPos) / 1000;
                if (via == prevNode || linkDist >= (commRange - forwardingRadiusReduction)/1000)
                    continue;
                double rawAdv = selfDistance - neighborDistances[via];
                if (rawAdv > bestViaRawAdv) {
                    bestViaRawAdv = rawAdv;
                    bestVia       = via;
                }
            }

            if (!bestVia.isUnspecified()) {
                bestExpectedAdvance = expectedAdvance;
                bestNeighbor        = bestVia;
            }
        }
    }
    // 4-hop
    L3AddressVector fourHopNeighborAddresses = neighborPositionTable.getFourHopNeighborAddresses();
    for (auto& neighborAddress : fourHopNeighborAddresses) {
        double advance        = pow(neighborAdvances[neighborAddress], distanceBetweennessWeightingFactor);
        double betweenness    = transformedBetweenness[neighborAddress];
        double expectedAdvance= advance * betweenness;
        EV_INFO << "advance: " << advance
                << ", betweeness: " << betweenness
                << ", expected advance: " << expectedAdvance << endl;

        if (expectedAdvance > bestExpectedAdvance) {
            EV_INFO << "We found someone in 4-hop: " << neighborAddress << endl;

            // 1) gather all direct-via candidates for this dest
            auto vias = neighborPositionTable.getThreeHopNeighborViaAddresses(neighborAddress);
            EV_INFO << "    vias (most recent last):";
            for (auto& v : vias) EV_INFO << " " << v;
            EV_INFO << endl;

            double bestViaRawAdv = -1e9;
            L3Address bestVia;
            for (auto& via : vias) {
                if (enableLoadBalancing && queueLengths[via] > queueThreshold)
                    continue;
                Coord viaPos = neighborPositionTable.getOneHopNeighborPosition(via);
                double linkDist = selfPosition.distance(viaPos) / 1000;
                if (via == prevNode || linkDist >= (commRange - forwardingRadiusReduction)/1000)
                    continue;
                double rawAdv = selfDistance - neighborDistances[via];
                if (rawAdv > bestViaRawAdv) {
                    bestViaRawAdv = rawAdv;
                    bestVia       = via;
                }
            }

            if (!bestVia.isUnspecified()) {
                bestExpectedAdvance = expectedAdvance;
                bestNeighbor        = bestVia;
            }
        }
    }
    // Backup routing if still none
    if (bestNeighbor.isUnspecified()) {
        EV_INFO << "Switching to directional expected advance routing due to greedy routing failure." << endl;
        Coord selfPosition = mobility->getCurrentPosition();
        L3Address selfAddress = getSelfAddress();

        greedyOption->setRoutingMode(BACKUP_ROUTING);
        greedyOption->setBackupStartPosition(selfPosition);
        greedyOption->setBackupStartAddress(selfAddress);
        greedyOption->setBackupStartExpectedAdvance(bestExpectedAdvance);

        if (displayBubbles && hasGUI()) {
            getContainingNode(host)->bubble("Switching to directional expected advance");
        }

        emit(greedyForwardingFailedSignal, simTime());
        return findExpectedDirectionalAdvanceNextHop(destination, greedyOption);
    }

    return bestNeighbor;
}

L3Address OptimizedGeographicGreedyRouting::findExpectedDirectionalAdvanceNextHop(
    const L3Address& destination,
    OptimizedGeographicGreedyRoutingOption *greedyOption)
{
    L3Address selfAddress = getSelfAddress();
    Coord selfPosition = mobility->getCurrentPosition();
    double selfBetweeness = getSelfBetweenness();
    Coord backupStartPosition = greedyOption->getBackupStartPosition();
    Coord destinationPosition = greedyOption->getDestinationPosition();
    double AdvanceFromBackup = destinationPosition.distance(backupStartPosition) / 1000.0 - destinationPosition.distance(selfPosition) / 1000.0;
    double selfDistance = destinationPosition.distance(selfPosition) / 1000;
    double selfAdvance = 4 * commRange / 1000;
    double selfExpectedAdvance = pow(selfAdvance, distanceBetweennessWeightingFactor)
                              * pow(selfBetweeness, 1 / distanceBetweennessWeightingFactor);
    const L3Address& prevNode = greedyOption->getSenderAddress();
    double angle = M_PI;
    double backupStartExpectedAdvance = greedyOption->getBackupStartExpectedAdvance();
    std::vector<double> angles;
    std::vector<double> expectedDirectionalAdvances;

    // Calculate queue lengths and the 80th percentile
    std::map<L3Address, int> queueLengths = neighborPositionTable.getOneHopNeighborsWithQueueLength(); // we found this is better for pdr
    int Q_thr = calculateNthPercentile(queueLengths, percentile);
    EV_INFO << "80th percentile of queue lengths: " << Q_thr << endl;

    // Find the maximum queue length
    int maxQueueLength = std::max_element(queueLengths.begin(), queueLengths.end(),
        [](const std::pair<L3Address, int>& a, const std::pair<L3Address, int>& b) {
            return a.second < b.second;
        })->second;
    EV_INFO << "Maximum queue length: " << maxQueueLength << endl;

    // Determine the queue threshold
    int queueThreshold = Q_thr;
    if (maxQueueLength <= 5) {
        EV_INFO << "Maximum queue length is less than or equal to 3, setting queue threshold to max queue length: " << queueThreshold << endl;
    } else {
        EV_INFO << "Setting queue threshold to 80th percentile: " << queueThreshold << endl;
    }

    // Print all queue lengths
    EV_INFO << "Queue lengths of all neighbors within 3 hops:" << endl;
    for (const auto& entry : queueLengths) {
        EV_INFO << "Neighbor: " << entry.first << ", Queue Length: " << entry.second;
        if (entry.second > queueThreshold) {
            EV_INFO << " (larger than threshold)";
        }
        EV_INFO << endl;
    }

    if (AdvanceFromBackup > 0) {
        EV_INFO << "Switching back to greedy routing: made " << AdvanceFromBackup
                << " km of geographic progress since backup." << endl;
        if (displayBubbles && hasGUI())
            getContainingNode(host)->bubble("Switching to greedy routing");

        // Reset to greedy routing and clear backup state
        greedyOption->setRoutingMode(GREEDY_ROUTING);
        greedyOption->setBackupStartPosition(Coord());
        greedyOption->setBackupStartAddress(L3Address());
        greedyOption->setBackupStartExpectedAdvance(0);
        return findExpectedAdvanceNextHop(destination, greedyOption);
    }

    // Convex hull preparation
    auto hullNodes = getConvexHullNodes();
    if (!hullNodes.empty()) {
        EV_INFO << "Convex hull nodes found: " << endl;
        for (const auto& node : hullNodes) {
            EV_INFO << "Node Address: " << node.first << ", Position: " << node.second << endl;
        }
    }

    // Compute angles relative to prevNode
    if (!prevNode.isUnspecified()) {
        Coord prevNodePosition = neighborPositionTable.getNeighborPosition(prevNode);
        Coord selfPos = mobility->getCurrentPosition();
        Coord prevNodeVector = calculateDirectionVector({prevNode, prevNodePosition}, {getSelfAddress(), selfPos});
        for (const auto& node : hullNodes) {
            Coord hullVector = calculateDirectionVector({getSelfAddress(), selfPos}, node);
            double angleBetween = calculateAngleBetweenVectors(prevNodeVector, hullVector);
            angles.push_back(angleBetween);
        }
    }
    else {
        angles.resize(hullNodes.size(), M_PI);
    }

    double maxExpectedDirectionalAdvance = 0;
    double maxAdvance = selfAdvance;
    L3Address bestForwarderNodeForDirectionalAdvance;
    L3Address bestForwarderNodeForAdvance;

    // ——— Multi-via hull-node loop ———
    for (size_t i = 0; i < hullNodes.size(); ++i) {
        const L3Address& dest = hullNodes[i].first;

        // 1) Gather all direct-via candidates for this hull-node
        std::vector<L3Address> vias;
        if (neighborPositionTable.hasOneHopNeighborPosition(dest)) {
            vias = { neighborPositionTable.getOneHopNeighborViaAddress(dest) };
        }
        else if (neighborPositionTable.hasTwoHopNeighborPosition(dest)) {
            vias = neighborPositionTable.getTwoHopNeighborViaAddresses(dest);
        }
        else if (neighborPositionTable.hasThreeHopNeighborPosition(dest)) {
            vias = neighborPositionTable.getThreeHopNeighborViaAddresses(dest);
        }
        else if (neighborPositionTable.hasFourHopNeighborPosition(dest)) {
            vias = neighborPositionTable.getFourHopNeighborViaAddresses(dest);
        }
        if (vias.empty())
            continue;

        // 2) Compute hull-node's advance & expected directional advance
        double neighborDistance = destinationPosition.distance(hullNodes[i].second) / 1000;
        double advance = selfDistance - neighborDistance + 4 * commRange / 1000;
        double betweenness = neighborPositionTable.getNeighborBetweenness(dest);
        double expectedAdvance = pow(advance, distanceBetweennessWeightingFactor)
                               * pow(betweenness, 1 / distanceBetweennessWeightingFactor);
        double directionalFactor = (std::cos(angles[i]) + 1) / 2;
        double expectedDirectionalAdvance = directionalFactor * expectedAdvance;
        expectedDirectionalAdvances.push_back(expectedDirectionalAdvance);

        // 3) Among all vias, pick the one with highest raw advance
        double bestViaRawAdv = -1e9;
        L3Address bestVia;
        for (auto& via : vias) {
            if (via == prevNode)
                continue;
            if (enableLoadBalancing && queueLengths[via] > queueThreshold)
                continue;
            Coord viaPos = neighborPositionTable.getOneHopNeighborPosition(via);
            double linkDist = selfPosition.distance(viaPos) / 1000;
            if (linkDist >= (commRange - forwardingRadiusReduction)/1000)
                continue;
            double rawAdv = selfDistance - neighborDistances[via];

            if (rawAdv > bestViaRawAdv) {
                bestViaRawAdv = rawAdv;
                bestVia = via;
            }
        }

        // 4) If a viable via was found, update the best-forwarder metrics
        if (!bestVia.isUnspecified()) {
            if (expectedDirectionalAdvance > maxExpectedDirectionalAdvance) {
                maxExpectedDirectionalAdvance = expectedDirectionalAdvance;
                bestForwarderNodeForDirectionalAdvance = bestVia;
            }
            if (advance > maxAdvance) {
                maxAdvance = advance;
                bestForwarderNodeForAdvance = bestVia;
            }
        }
    }
    // ————————————————————————————

    if (maxExpectedDirectionalAdvance == 0 && maxAdvance > selfAdvance) {
        EV_INFO << "Using maximum advance fallback due to zero directional advances." << endl;
        return bestForwarderNodeForAdvance;
    }
    else if (maxExpectedDirectionalAdvance > 0) {
        EV_INFO << "Selected best directional advance hop: " << bestForwarderNodeForDirectionalAdvance << endl;
        return bestForwarderNodeForDirectionalAdvance;
    }

    return L3Address();
}

void OptimizedGeographicGreedyRouting::calculateNeighborDistancesAndAdvances(const Coord& destinationPosition) {
    neighborDistances.clear();
    neighborAdvances.clear();
    transformedAdvances.clear();

    Coord selfPosition = mobility->getCurrentPosition();
    L3Address selfAddress = getSelfAddress();
    double selfDistance = destinationPosition.distance(selfPosition) / 1000;
    double selfAdvance = 4 * commRange / 1000;
    std::map<L3Address, Coord> allNeighborsPositions = neighborPositionTable.getAllNeighborsWithPositions();

    for (const auto& neighbor : allNeighborsPositions) {
        L3Address neighborAddress = neighbor.first;
        Coord neighborPosition = neighbor.second;
        double neighborDistance = destinationPosition.distance(neighborPosition) / 1000.0;
        neighborDistances[neighborAddress] = neighborDistance;
        double advance = selfDistance - neighborDistance + (4 * commRange / 1000.0);
        neighborAdvances[neighborAddress] = advance;
        transformedAdvances[neighborAddress] = std::pow(advance, distanceBetweennessWeightingFactor);
    }

    transformedAdvances[selfAddress] = std::pow(selfAdvance, distanceBetweennessWeightingFactor);
}

void OptimizedGeographicGreedyRouting::calculateAndNormalizeBetweenness() {
    transformedBetweenness.clear();
    normalizedBetweenness.clear();

    L3Address selfAddress = getSelfAddress();
    double selfBetweeness = getSelfBetweenness();
    std::map<L3Address, double> allNeighborsBetweenness = neighborPositionTable.getAllNeighborsWithBetweenness();
    allNeighborsBetweenness[selfAddress] = selfBetweeness;

    double totalTransformedBetweenness = 0.0;
    for (const auto& neighbor : allNeighborsBetweenness) {
        double transformed = std::pow(neighbor.second, 1 / distanceBetweennessWeightingFactor);
        transformedBetweenness[neighbor.first] = transformed;
        totalTransformedBetweenness += transformed;
        EV_INFO << "Address: " << neighbor.first << ", Original: " << neighbor.second << ", Transformed: " << transformed << endl;

    }

    EV_INFO << "Total Transformed Betweenness: " << totalTransformedBetweenness << endl;

    if (totalTransformedBetweenness == 0.0) {
        // Set a default value for all entries to prevent division by zero
        for (const auto& entry : transformedBetweenness) {
            normalizedBetweenness[entry.first] = 0.0;  // Default value if total is zero
        }
    } else {
        // Proceed with normalization
        for (const auto& entry : transformedBetweenness) {
            normalizedBetweenness[entry.first] = entry.second / totalTransformedBetweenness;
            EV_INFO << "Address: " << entry.first << ", Normalized: " << normalizedBetweenness[entry.first] << endl;

        }
    }

    // Ensure selfAddress has a defined value in normalizedBetweenness to avoid -nan
    if (normalizedBetweenness.find(selfAddress) == normalizedBetweenness.end() || std::isnan(normalizedBetweenness[selfAddress])) {
        normalizedBetweenness[selfAddress] = 0.0;  // Set default to 0 if -nan or not defined
        EV_INFO << "Self Address (" << selfAddress << ") normalized betweenness set to 0 due to -nan or absence." << endl;

    }
}

bool OptimizedGeographicGreedyRouting::sortByCoordinates(const std::pair<L3Address, Coord>& p1, const std::pair<L3Address, Coord>& p2) {
    if (p1.second.x == p2.second.x) return p1.second.y < p2.second.y;
    return p1.second.x < p2.second.x;
}

int OptimizedGeographicGreedyRouting::determineTurnDirection(const Coord& p, const Coord& q, const Coord& r) const {
    double val = (q.y - p.y) * (r.x - q.x) - (q.x - p.x) * (r.y - q.y);
    const double EPS = 1e-12;                  // tolerance for near-collinear
    if (std::fabs(val) <= EPS) return 0;       // collinear within tolerance
    return (val > 0) ? 1 : 2;                  // 1 = clockwise, 2 = counterclockwise
}

std::vector<std::pair<L3Address, Coord>> OptimizedGeographicGreedyRouting::getConvexHullNodes() const {
    auto neighborPositions = neighborPositionTable.getAllNeighborsWithPositions();
    L3AddressVector oneHopNeighbors = neighborPositionTable.getOneHopNeighborAddresses();
    L3AddressVector twoHopNeighbors = neighborPositionTable.getTwoHopNeighborAddresses();

    // Collect 1-hop and 2-hop neighbors
    std::vector<std::pair<L3Address, Coord>> points;
    points.reserve(neighborPositions.size());
    for (const auto& neighbor : neighborPositions) {
        if (std::find(oneHopNeighbors.begin(), oneHopNeighbors.end(), neighbor.first) != oneHopNeighbors.end() ||
            std::find(twoHopNeighbors.begin(), twoHopNeighbors.end(), neighbor.first) != twoHopNeighbors.end()) {
            points.push_back(neighbor);
        }
    }
    if (points.size() < 2) return {};

    // ===== local helpers (no header changes) =====
    const double EPS = 1e-10;
    auto samePoint = [&](const Coord& a, const Coord& b) {
        return std::fabs(a.x - b.x) <= EPS &&
               std::fabs(a.y - b.y) <= EPS &&
               std::fabs(a.z - b.z) <= EPS;
    };

    // Deduplicate by coordinate (keep first) — explicit param types (C++11-safe)
    std::sort(points.begin(), points.end(),
        [EPS](const std::pair<L3Address, Coord>& A,
              const std::pair<L3Address, Coord>& B) {
            if (std::fabs(A.second.x - B.second.x) > EPS) return A.second.x < B.second.x;
            if (std::fabs(A.second.y - B.second.y) > EPS) return A.second.y < B.second.y;
            return A.second.z < B.second.z - EPS;
        });

    points.erase(std::unique(points.begin(), points.end(),
        [EPS](const std::pair<L3Address, Coord>& A,
              const std::pair<L3Address, Coord>& B) {
            return std::fabs(A.second.x - B.second.x) <= EPS &&
                   std::fabs(A.second.y - B.second.y) <= EPS &&
                   std::fabs(A.second.z - B.second.z) <= EPS;
        }), points.end());

    if (points.size() < 2) return {};

    // Small 3D vector utilities
    struct V3 { double x,y,z; };
    auto toV3 = [&](const Coord& c){ return V3{c.x,c.y,c.z}; };
    auto sub = [&](const V3& a, const V3& b){ return V3{a.x-b.x, a.y-b.y, a.z-b.z}; };
    auto dot = [&](const V3& a, const V3& b){ return a.x*b.x + a.y*b.y + a.z*b.z; };
    auto cross = [&](const V3& a, const V3& b){ return V3{ a.y*b.z - a.z*b.y, a.z*b.x - a.x*b.z, a.x*b.y - a.y*b.x }; };
    auto norm = [&](const V3& a){ return std::sqrt(dot(a,a)); };

    // Detect dimension: ZERO, ONE (collinear), TWO (coplanar), THREE (non-coplanar)
    enum { ZERO, ONE, TWO, THREE } kind;
    V3 p0 = toV3(points[0].second);

    int i1 = -1;
    for (int i=1;i<(int)points.size();++i) { if (!samePoint(points[i].second, points[0].second)) { i1 = i; break; } }
    if (i1 < 0) return {}; // all coincide

    V3 p1 = toV3(points[i1].second);
    V3 v01 = sub(p1,p0);

    int i2 = -1;
    for (int i=1;i<(int)points.size();++i) {
        if (i == i1) continue;
        V3 pi = toV3(points[i].second);
        if (norm(cross(v01, sub(pi,p0))) > EPS) { i2 = i; break; }
    }
    if (i2 < 0) {
        kind = ONE; // all collinear
    } else {
        V3 p2 = toV3(points[i2].second);
        V3 n = cross(sub(p1,p0), sub(p2,p0));
        double nlen = norm(n);
        if (nlen <= EPS) {
            kind = ONE;
        } else {
            V3 nunit{n.x/nlen, n.y/nlen, n.z/nlen};
            double maxAbs = 0.0;
            for (const auto& kv : points) {
                V3 d = sub(toV3(kv.second), p0);
                maxAbs = std::max(maxAbs, std::fabs(dot(d, nunit)));
            }
            kind = (maxAbs <= 1e-8) ? TWO : THREE;
        }
    }

    // 1D collinear → two extreme endpoints
    if (kind == ONE) {
        double minx=points[0].second.x, maxx=minx;
        double miny=points[0].second.y, maxy=miny;
        double minz=points[0].second.z, maxz=minz;
        for (const auto& p : points) {
            minx = std::min(minx, p.second.x); maxx = std::max(maxx, p.second.x);
            miny = std::min(miny, p.second.y); maxy = std::max(maxy, p.second.y);
            minz = std::min(minz, p.second.z); maxz = std::max(maxz, p.second.z);
        }
        enum Axis {AX, AY, AZ} ax;
        double dx = maxx-minx, dy = maxy-miny, dz = maxz-minz;
        if (dx >= dy && dx >= dz) ax = AX; else if (dy >= dx && dy >= dz) ax = AY; else ax = AZ;

        auto key = [&](const Coord& c){ return (ax==AX)? c.x : (ax==AY? c.y : c.z); };
        const auto* lo = &points[0]; const auto* hi = &points[0];
        for (const auto& p : points) {
            if (key(p.second) < key(lo->second)) lo = &p;
            if (key(p.second) > key(hi->second)) hi = &p;
        }
        if (!samePoint(lo->second, hi->second)) return {*lo, *hi};
        return {};
    }

    // 2D coplanar → project then run your monotone chain
    if (kind == TWO) {
        V3 n = cross(sub(p1,p0), sub(toV3(points[i2].second), p0));
        double nlen = norm(n);
        V3 nunit{n.x/nlen, n.y/nlen, n.z/nlen};
        V3 a = (std::fabs(nunit.x) < 0.9) ? V3{1,0,0} : V3{0,1,0};
        V3 u = cross(nunit, a); double ulen = norm(u);
        if (ulen <= EPS) { a = V3{0,0,1}; u = cross(nunit, a); ulen = norm(u); }
        u = V3{u.x/ulen, u.y/ulen, u.z/ulen};
        V3 v = cross(nunit, u);

        auto project = [&](const Coord& c){
            V3 d{c.x - p0.x, c.y - p0.y, c.z - p0.z};
            double X = dot(d, u);
            double Y = dot(d, v);
            return Coord(X, Y, 0);
        };

        std::vector<std::pair<L3Address, Coord>> proj;
        proj.reserve(points.size());
        for (const auto& kv : points) proj.emplace_back(kv.first, project(kv.second));
        if (proj.size() < 3) {
            // degenerate after projection → treat as collinear along X/Y
            double minx=proj[0].second.x, maxx=minx;
            double miny=proj[0].second.y, maxy=miny;
            for (const auto& p : proj) {
                minx = std::min(minx, p.second.x); maxx = std::max(maxx, p.second.x);
                miny = std::min(miny, p.second.y); maxy = std::max(maxy, p.second.y);
            }
            bool useX = (maxx - minx) >= (maxy - miny);
            auto key2 = [&](const Coord& c){ return useX ? c.x : c.y; };
            const auto* lo = &proj[0]; const auto* hi = &proj[0];
            for (const auto& p : proj) { if (key2(p.second) < key2(lo->second)) lo = &p; if (key2(p.second) > key2(hi->second)) hi = &p; }
            if (lo->first == hi->first) return {};

            // find original by address — explicit param types
            auto findOrig = [&](const L3Address& a) -> std::pair<L3Address, Coord> {
                auto it = std::find_if(points.begin(), points.end(),
                    [&](const std::pair<L3Address, Coord>& P){ return P.first == a; });
                // assume it always finds; if not, fallback to the first element
                return (it != points.end()) ? *it : points.front();
            };
            return { findOrig(lo->first), findOrig(hi->first) };
        }

        // Use your static comparator directly (no wrapping lambda)
        std::sort(proj.begin(), proj.end(), OptimizedGeographicGreedyRouting::sortByCoordinates);

        std::vector<std::pair<L3Address, Coord>> hull;
        hull.reserve(proj.size()+1);

        // Lower hull
        for (size_t i = 0; i < proj.size(); ++i) {
            while (hull.size() >= 2 &&
                   determineTurnDirection(hull[hull.size() - 2].second,
                                          hull[hull.size() - 1].second,
                                          proj[i].second) != 2) {
                hull.pop_back();
            }
            hull.push_back(proj[i]);
        }
        // Upper hull
        for (int i = (int)proj.size() - 2, t = (int)hull.size() + 1; i >= 0; --i) {
            while (hull.size() >= (size_t)t &&
                   determineTurnDirection(hull[hull.size() - 2].second,
                                          hull[hull.size() - 1].second,
                                          proj[i].second) != 2) {
                hull.pop_back();
            }
            hull.push_back(proj[i]);
        }
        if (!hull.empty()) hull.pop_back();

        // Map back to original 3D coords by address — explicit param types
        std::vector<std::pair<L3Address, Coord>> hull3D;
        hull3D.reserve(hull.size());
        for (const auto& vtx : hull) {
            auto it = std::find_if(points.begin(), points.end(),
                [&](const std::pair<L3Address, Coord>& P){ return P.first == vtx.first; });
            if (it != points.end()) hull3D.push_back(*it);
        }
        return hull3D;
    }

    // True 3D → return approximate set of extreme vertices (unordered)
    {
        const V3 dirs[] = {
            { 1,0,0},{-1,0,0},{0,1,0},{0,-1,0},{0,0,1},{0,0,-1},
            { 1,1,0},{ 1,-1,0},{-1,1,0},{-1,-1,0},
            { 1,0,1},{ 1,0,-1},{-1,0,1},{-1,0,-1},
            { 0,1,1},{ 0,1,-1},{ 0,-1,1},{ 0,-1,-1},
            { 1,1,1},{ 1,1,-1},{ 1,-1,1},{ 1,-1,-1},
            {-1,1,1},{-1,1,-1},{-1,-1,1},{-1,-1,-1}
        };
        auto unit = [&](V3 d){ double n = norm(d); return (n>0)? V3{d.x/n,d.y/n,d.z/n} : d; };

        std::vector<std::pair<L3Address, Coord>> out;
        out.reserve(points.size());
        auto push_unique = [&](const std::pair<L3Address, Coord>& cand){
            for (const auto& q : out) if (samePoint(cand.second, q.second)) return;
            out.push_back(cand);
        };

        for (auto d0 : dirs) {
            V3 d = unit(d0);
            int bestIdx = -1;
            double best = -std::numeric_limits<double>::infinity();
            for (int i=0;i<(int)points.size();++i) {
                V3 p = toV3(points[i].second);
                double val = p.x*d.x + p.y*d.y + p.z*d.z;
                if (val > best + 1e-14) { best = val; bestIdx = i; }
            }
            if (bestIdx >= 0) push_unique(points[bestIdx]);
        }
        return out;
    }
}

Coord OptimizedGeographicGreedyRouting::calculateDirectionVector(const std::pair<L3Address, Coord>& node1,
                                                                 const std::pair<L3Address, Coord>& node2) const {
    Coord vector = node2.second - node1.second; // Calculate the difference between positions
    return vector.normalize(); // Normalize the vector using the Coord class method
}

double OptimizedGeographicGreedyRouting::calculateAngleBetweenVectors(const Coord& vector1, const Coord& vector2) const {
    double dotProduct = vector1 * vector2; // Use the overloaded * operator for dot product
    double norm1 = vector1.length();
    double norm2 = vector2.length();

    if (norm1 == 0 || norm2 == 0) {
        return 0;  // If either vector is zero, the angle is undefined but we return 0 for simplicity.
    }

    double cosTheta = dotProduct / (norm1 * norm2);
    cosTheta = std::max(-1.0, std::min(1.0, cosTheta));  // Clamp the value to avoid precision issues

    return acos(cosTheta);  // Return the angle in radians
}

//
// routing
//

INetfilter::IHook::Result OptimizedGeographicGreedyRouting::routeDatagram(Packet *datagram, OptimizedGeographicGreedyRoutingOption *greedyOption)
{
    const auto& ipv4Header = datagram->peekAtFront<Ipv4Header>();
    const auto& networkHeader = getNetworkProtocolHeader(datagram);
    const L3Address& source = networkHeader->getSourceAddress();
    const L3Address& destination = networkHeader->getDestinationAddress();
    auto payload = datagram->peekAtBack();

    // Retrieve the creationTime
    const auto& creationTimeTag = payload->findTag<CreationTimeTag>();
    if (creationTimeTag == nullptr) {
        EV_WARN << "CreationTimeTag not found in the packet." << endl;
    }

    EV_INFO << "Finding next hop: source = " << source << ", destination = " << destination << endl;
    auto nextHop = findNextHop(destination, greedyOption);
    datagram->addTagIfAbsent<NextHopAddressReq>()->setNextHopAddress(nextHop);
    if (nextHop.isUnspecified()) {
        EV_WARN << "No next hop found, dropping packet: source = " << source << ", destination = " << destination << endl;
        emit(routingFailedSignal, simTime());
        if (displayBubbles && hasGUI())
            getContainingNode(host)->bubble("No next hop found, dropping packet");
        return DROP;
    }
    else {
        EV_INFO << "Next hop found: source = " << source << ", destination = " << destination << ", nextHop: " << nextHop << endl;
        greedyOption->setSenderAddress(getSelfAddress());
        auto interfaceEntry = CHK(interfaceTable->findInterfaceByName(outputInterface));

        m distanceToGroundStation = m(mobility->getCurrentPosition().distance(greedyOption->getDestinationPosition()));
        if (distanceToGroundStation <= groundStationRange) {
            if (creationTimeTag && creationTimeTag->getCreationTime() >= startRecordingTime && (creationTimeTag->getCreationTime() <= stopRecordingTime || stopRecordingTime == -1)) {
                emit(hopCountSignal, timeToLive - (ipv4Header->getTimeToLive()) + 1);
            }
            EV_INFO << "Hop count for application packet = " << timeToLive - (ipv4Header->getTimeToLive()) + 1 << endl;
            int destination_index = findClosestGroundStation();
            auto a2gInterfaceEntry = CHK(interfaceTable->findInterfaceByName(ethernet_vector[destination_index].c_str()));
            EV_INFO << "OutputInterface = " << ethernet_vector[destination_index].c_str() << " Interface ID = " << a2gInterfaceEntry << endl;
            datagram->addTagIfAbsent<InterfaceReq>()->setInterfaceId(a2gInterfaceEntry->getInterfaceId());
            return ACCEPT;
        }
        datagram->addTagIfAbsent<InterfaceReq>()->setInterfaceId(interfaceEntry->getInterfaceId());
        return ACCEPT;
    }
}

void OptimizedGeographicGreedyRouting::setOptimizedGeographicGreedyRoutingOptionOnNetworkDatagram(Packet *packet, const Ptr<const NetworkHeaderBase>& networkHeader, OptimizedGeographicGreedyRoutingOption *greedyOption)
{
    packet->trimFront();
#ifdef WITH_IPv4
    if (dynamicPtrCast<const Ipv4Header>(networkHeader)) {
        auto ipv4Header = removeNetworkProtocolHeader<Ipv4Header>(packet);
        greedyOption->setType(IPOPTION_TLV_GPSR);
        B oldHlen = ipv4Header->calculateHeaderByteLength();
        ASSERT(ipv4Header->getHeaderLength() == oldHlen);
        ipv4Header->addOption(greedyOption);
        B newHlen = ipv4Header->calculateHeaderByteLength();
        ipv4Header->setHeaderLength(newHlen);
        ipv4Header->addChunkLength(newHlen - oldHlen);
        ipv4Header->setTotalLengthField(ipv4Header->getTotalLengthField() + newHlen - oldHlen);
        insertNetworkProtocolHeader(packet, Protocol::ipv4, ipv4Header);
    }
    else
#endif
#ifdef WITH_IPv6
    if (dynamicPtrCast<const Ipv6Header>(networkHeader)) {
        auto ipv6Header = removeNetworkProtocolHeader<Ipv6Header>(packet);
        greedyOption->setType(IPv6TLVOPTION_TLV_GPSR);
        B oldHlen = ipv6Header->calculateHeaderByteLength();
        Ipv6HopByHopOptionsHeader *hdr = check_and_cast_nullable<Ipv6HopByHopOptionsHeader *>(ipv6Header->findExtensionHeaderByTypeForUpdate(IP_PROT_IPv6EXT_HOP));
        if (hdr == nullptr) {
            hdr = new Ipv6HopByHopOptionsHeader();
            hdr->setByteLength(B(8));
            ipv6Header->addExtensionHeader(hdr);
        }
        hdr->getTlvOptionsForUpdate().insertTlvOption(greedyOption);
        hdr->setByteLength(B(utils::roundUp(2 + B(hdr->getTlvOptions().getLength()).get(), 8)));
        B newHlen = ipv6Header->calculateHeaderByteLength();
        ipv6Header->addChunkLength(newHlen - oldHlen);
        insertNetworkProtocolHeader(packet, Protocol::ipv6, ipv6Header);
    }
    else
#endif
#ifdef WITH_NEXTHOP
    if (dynamicPtrCast<const NextHopForwardingHeader>(networkHeader)) {
        auto nextHopHeader = removeNetworkProtocolHeader<NextHopForwardingHeader>(packet);
        greedyOption->setType(NEXTHOP_TLVOPTION_TLV_GPSR);
        int oldHlen = nextHopHeader->getTlvOptions().getLength();
        nextHopHeader->getTlvOptionsForUpdate().insertTlvOption(greedyOption);
        int newHlen = nextHopHeader->getTlvOptions().getLength();
        nextHopHeader->addChunkLength(B(newHlen - oldHlen));
        insertNetworkProtocolHeader(packet, Protocol::nextHopForwarding, nextHopHeader);
    }
    else
#endif
    {
    }
}

const OptimizedGeographicGreedyRoutingOption *OptimizedGeographicGreedyRouting::findOptimizedGeographicGreedyRoutingOptionInNetworkDatagram(const Ptr<const NetworkHeaderBase>& networkHeader) const
{
    const OptimizedGeographicGreedyRoutingOption *greedyOption = nullptr;

#ifdef WITH_IPv4
    if (auto ipv4Header = dynamicPtrCast<const Ipv4Header>(networkHeader)) {
        greedyOption = check_and_cast_nullable<const OptimizedGeographicGreedyRoutingOption *>(ipv4Header->findOptionByType(IPOPTION_TLV_GPSR));
    }
    else
#endif
#ifdef WITH_IPv6
    if (auto ipv6Header = dynamicPtrCast<const Ipv6Header>(networkHeader)) {
        const Ipv6HopByHopOptionsHeader *hdr = check_and_cast_nullable<const Ipv6HopByHopOptionsHeader *>(ipv6Header->findExtensionHeaderByType(IP_PROT_IPv6EXT_HOP));
        if (hdr != nullptr) {
            int i = (hdr->getTlvOptions().findByType(IPv6TLVOPTION_TLV_GPSR));
            if (i >= 0)
                greedyOption = check_and_cast<const OptimizedGeographicGreedyRoutingOption *>(hdr->getTlvOptions().getTlvOption(i));
        }
    }
    else
#endif
#ifdef WITH_NEXTHOP
    if (auto nextHopHeader = dynamicPtrCast<const NextHopForwardingHeader>(networkHeader)) {
        int i = (nextHopHeader->getTlvOptions().findByType(NEXTHOP_TLVOPTION_TLV_GPSR));
        if (i >= 0)
            greedyOption = check_and_cast<const OptimizedGeographicGreedyRoutingOption *>(nextHopHeader->getTlvOptions().getTlvOption(i));
    }
    else
#endif
    {
    }
    return greedyOption;
}

OptimizedGeographicGreedyRoutingOption *OptimizedGeographicGreedyRouting::findOptimizedGeographicGreedyRoutingOptionInNetworkDatagramForUpdate(const Ptr<NetworkHeaderBase>& networkHeader)
{
    OptimizedGeographicGreedyRoutingOption *greedyOption = nullptr;

#ifdef WITH_IPv4
    if (auto ipv4Header = dynamicPtrCast<Ipv4Header>(networkHeader)) {
        greedyOption = check_and_cast_nullable<OptimizedGeographicGreedyRoutingOption *>(ipv4Header->findMutableOptionByType(IPOPTION_TLV_GPSR));
    }
    else
#endif
#ifdef WITH_IPv6
    if (auto ipv6Header = dynamicPtrCast<Ipv6Header>(networkHeader)) {
        Ipv6HopByHopOptionsHeader *hdr = check_and_cast_nullable<Ipv6HopByHopOptionsHeader *>(ipv6Header->findExtensionHeaderByTypeForUpdate(IP_PROT_IPv6EXT_HOP));
        if (hdr != nullptr) {
            int i = (hdr->getTlvOptions().findByType(IPv6TLVOPTION_TLV_GPSR));
            if (i >= 0)
                greedyOption = check_and_cast<OptimizedGeographicGreedyRoutingOption *>(hdr->getTlvOptionsForUpdate().getTlvOptionForUpdate(i));
        }
    }
    else
#endif
#ifdef WITH_NEXTHOP
    if (auto nextHopHeader = dynamicPtrCast<NextHopForwardingHeader>(networkHeader)) {
        int i = (nextHopHeader->getTlvOptions().findByType(NEXTHOP_TLVOPTION_TLV_GPSR));
        if (i >= 0)
            greedyOption = check_and_cast<OptimizedGeographicGreedyRoutingOption *>(nextHopHeader->getTlvOptionsForUpdate().getTlvOptionForUpdate(i));
    }
    else
#endif
    {
    }
    return greedyOption;
}

const OptimizedGeographicGreedyRoutingOption *OptimizedGeographicGreedyRouting::getOptimizedGeographicGreedyRoutingOptionFromNetworkDatagram(const Ptr<const NetworkHeaderBase>& networkHeader) const
{
    const OptimizedGeographicGreedyRoutingOption *greedyOption = findOptimizedGeographicGreedyRoutingOptionInNetworkDatagram(networkHeader);
    if (greedyOption == nullptr)
        throw cRuntimeError("Gpsr option not found in datagram!");
    return greedyOption;
}

//
// netfilter
//

INetfilter::IHook::Result OptimizedGeographicGreedyRouting::datagramPreRoutingHook(Packet *datagram)
{
    Enter_Method("datagramPreRoutingHook");
    const auto& networkHeader = getNetworkProtocolHeader(datagram);
    const L3Address& destination = networkHeader->getDestinationAddress();
    if (destination.isMulticast() || destination.isBroadcast() || routingTable->isLocalAddress(destination))
        return ACCEPT;
    else {
        auto greedyOption = const_cast<OptimizedGeographicGreedyRoutingOption *>(getOptimizedGeographicGreedyRoutingOptionFromNetworkDatagram(networkHeader));
        return routeDatagram(datagram, greedyOption);
    }
}

INetfilter::IHook::Result OptimizedGeographicGreedyRouting::datagramLocalOutHook(Packet *packet)
{
    Enter_Method("datagramLocalOutHook");

    const auto& networkHeader = getNetworkProtocolHeader(packet);
    const L3Address& destination = networkHeader->getDestinationAddress();
    if (destination.isMulticast() || destination.isBroadcast() || routingTable->isLocalAddress(destination))
        return ACCEPT;
    else {
        OptimizedGeographicGreedyRoutingOption *greedyOption = createOptimizedGeographicGreedyRoutingOption(networkHeader->getDestinationAddress());
        setOptimizedGeographicGreedyRoutingOptionOnNetworkDatagram(packet, networkHeader, greedyOption);
        return routeDatagram(packet, greedyOption);
    }
}

//
// This allows emitting the hop count signal for application packets only
//

INetfilter::IHook::Result OptimizedGeographicGreedyRouting::datagramLocalInHook(Packet *packet)
{
    Enter_Method("datagramLocalInHook");
    const auto& ipv4Header = packet->peekAtFront<Ipv4Header>();
    const auto& networkHeader = getNetworkProtocolHeader(packet);
    const L3Address& destination = networkHeader->getDestinationAddress();

    const OptimizedGeographicGreedyRoutingOption *greedyOption = findOptimizedGeographicGreedyRoutingOptionInNetworkDatagram(networkHeader);
    return ACCEPT;
}

//
// lifecycle
//

void OptimizedGeographicGreedyRouting::handleStartOperation(LifecycleOperation *operation)
{
    configureInterfaces();
    scheduleAt(simTime() + beaconInterval * uniform(0, 1), beaconTimer);
    return storeSelfPositionInGlobalRegistry();
}

void OptimizedGeographicGreedyRouting::handleStopOperation(LifecycleOperation *operation)
{
    neighborPositionTable.clearOneHopMap();
    neighborPositionTable.clearTwoHopMap();
    neighborPositionTable.clearThreeHopMap();
    neighborPositionTable.clearFourHopMap();
    cancelEvent(beaconTimer);
    cancelEvent(purgeNeighborsTimer);
}

void OptimizedGeographicGreedyRouting::handleCrashOperation(LifecycleOperation *operation)
{
    neighborPositionTable.clearOneHopMap();
    neighborPositionTable.clearTwoHopMap();
    neighborPositionTable.clearThreeHopMap();
    neighborPositionTable.clearFourHopMap();
    cancelEvent(beaconTimer);
    cancelEvent(purgeNeighborsTimer);
}

//
// notification
//

void OptimizedGeographicGreedyRouting::receiveSignal(cComponent *source, simsignal_t signalID, cObject *obj, cObject *details)
{
    Enter_Method("receiveChangeNotification");
    if (signalID == linkBrokenSignal) {
        EV_WARN << "Received link break" << endl;
    }
}

void OptimizedGeographicGreedyRouting::handleMessageWhenDown(cMessage *message) {
    return;
}

