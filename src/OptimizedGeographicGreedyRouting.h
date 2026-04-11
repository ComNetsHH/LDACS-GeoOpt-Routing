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

#ifndef __INET_GREEDY_H
#define __INET_GREEDY_H

#include "inet/common/INETDefs.h"
#include "inet/common/geometry/common/Coord.h"
#include "inet/common/packet/Packet.h"
#include "inet/mobility/contract/IMobility.h"
#include "inet/networklayer/contract/IL3AddressType.h"
#include "inet/networklayer/contract/INetfilter.h"
#include "inet/networklayer/contract/IRoutingTable.h"
#include "inet/routing/base/RoutingProtocolBase.h"
#include "OptimizedGeographicGreedyRouting_m.h"
#include "inet/transportlayer/udp/UdpHeader_m.h"
#include "PositionTableModified.h"
#include "inet/physicallayer/contract/packetlevel/IRadio.h"
#include "inet/common/TimeTag_m.h"
#include "../../ldacs-abstract-tdma/src/mac/TdmaMac.h"
#include <queue>
#include <stack>
#include <cmath> // For calculations
#include <numeric> // For std::accumulate

using namespace inet;

/**
 * This class implements the OptimizedGeographicGreedyRouting Perimeter Stateless Routing for Wireless Networks.
 * The implementation supports both GG and RNG planarization algorithms.
 *
 * For more information on the routing algorithm, see the GPSR paper
 * http://www.eecs.harvard.edu/~htk/publication/2000-mobi-karp-kung.pdf
 */
class OptimizedGeographicGreedyRouting : public RoutingProtocolBase, public cListener, public NetfilterBase::HookBase
{
  private:
    // OptimizedGeographicGreedyRouting Forwarding parameters
    const char *interfaces = nullptr;
    simtime_t beaconInterval;
    simtime_t maxJitter;
    simtime_t neighborValidityInterval;
    double averageSpeed;
    double forwardingRadiusReduction;
    bool calculateForwardingRadiusReduction;
    double distanceBetweennessWeightingFactor; // Weighting factor for balancing distance and betweenness
    bool displayBubbles;
    double commRange; // Communication range
    double thresholdDistance;
    inet::physicallayer::IRadio *radio;
    double GSx = 0.0;
    double GSy = 0.0;
    double GSz = 0.0;
    //Name of the Trace file where list of ground stations are given
    const char* groundstationsTraceFile ;
    virtual void parseGroundstationTraceFile2Vector(const char* file_name);
    virtual int findClosestGroundStation();
    //Declaring Vector to store the ground station coordinates and ethernet
    std::vector<std::vector<double>> ground_stations_coordinates_array;
    std::vector<std::string> ethernet_vector;

    bool beaconForwardedFromGpsr;
    bool useTwoHopGreedy;
    bool useThreeHopGreedy;
    bool useFFT;
    bool useEnforceEFFT;
    bool useRandom;
    bool useEFFT;
    simtime_t startRecordingTime;
    simtime_t stopRecordingTime;
    int timeToLive;
    bool enableLoadBalancing;
    double percentile;  // stores percentile read from NED

    // context
    cModule *host = nullptr;
    IMobility *mobility = nullptr;
    IL3AddressType *addressType = nullptr;
    IInterfaceTable *interfaceTable = nullptr;
    const char *outputInterface = nullptr;
    const char *a2gOutputInterface = nullptr;
    IRoutingTable *routingTable = nullptr;
    INetfilter *networkProtocol = nullptr;
    static PositionTableModified globalPositionTable;
    cModule* macModule;
    // packet size
    int positionByteLength = -1;
    int addressByteLength = -1;
    int sequenceByteLength = -1;
    int hopsByteLength = -1;
    int betweenessByteLength = -1;

    // internal
    cMessage *beaconTimer = nullptr;
    cMessage *purgeNeighborsTimer = nullptr;
    PositionTableModified neighborPositionTable;

  public:
    OptimizedGeographicGreedyRouting();
    virtual ~OptimizedGeographicGreedyRouting();
    int getAppPacketQueueLength() const;

  protected:
    // module interface
    virtual int numInitStages() const override { return NUM_INIT_STAGES; }
    void initialize(int stage) override;
    virtual void handleMessageWhenDown(cMessage *message) override;
    void handleMessageWhenUp(cMessage *message) override;

  private:
    // handling messages
    void processSelfMessage(cMessage *message);
    void processMessage(cMessage *message);

    // handling beacon timers
    void scheduleBeaconTimer();
    void processBeaconTimer();

    // handling purge neighbors timers
    void schedulePurgeNeighborsTimer();
    void processPurgeNeighborsTimer();

    // handling UDP packets
    void sendUdpPacket(Packet *packet);
    void processUdpPacket(Packet *packet);

    // handling beacons
    size_t numberOfSelectedNeighbors; // Use size_t in C++
    void kHopNeighborInfoToBeaconFFT(const Ptr<OptimizedGeographicGreedyRoutingBeacon>& beacon, size_t m);
    void kHopNeighborInfoToBeaconEFFT(const Ptr<OptimizedGeographicGreedyRoutingBeacon>& beacon, size_t m);
    void kHopNeighborInfoToBeaconEnforceEFFT(const Ptr<OptimizedGeographicGreedyRoutingBeacon>& beacon, size_t m);
    void kHopNeighborInfoToBeaconRandom(const Ptr<OptimizedGeographicGreedyRoutingBeacon>& beacon, size_t m);
    void kHopNeighborInfoToBeacon(const Ptr<OptimizedGeographicGreedyRoutingBeacon>& beacon);
    L3AddressVector selectRandomNeighbors(L3AddressVector& neighborAddresses, size_t m);
    // Function to append betweenness values for all hops to the beacon
    void appendNeighborBetweennessToBeacon(const Ptr<OptimizedGeographicGreedyRoutingBeacon>& beacon);
    // Function to append queue length values for all hops to the beacon
    void appendNeighborQueueLengthToBeacon(const Ptr<OptimizedGeographicGreedyRoutingBeacon>& beacon);

    const Ptr<OptimizedGeographicGreedyRoutingBeacon> createBeacon();
    std::vector<std::pair<L3Address, Coord>> getAllNeighborsWithPositionsIncludingSelf() const;
    std::vector<std::vector<int>> createAdjacencyMatrix(const std::vector<std::pair<L3Address, Coord>>& positions, const std::map<L3Address, int>& queueLengths);
    std::map<L3Address, double> calculateBetweenness(const std::vector<std::vector<int>>& adjacencyMatrix, const std::vector<L3Address>& addresses, bool normalize);
    double getSelfBetweenness();
    int calculateNthPercentile(const std::map<L3Address, int>& queueLengths, double percentile = 80.0);

    void sendBeacon(const Ptr<OptimizedGeographicGreedyRoutingBeacon>& beacon);
    void processBeacon(Packet *packet);

    // handling packets
    OptimizedGeographicGreedyRoutingOption *createOptimizedGeographicGreedyRoutingOption(L3Address destination);
    int computeOptionLength(OptimizedGeographicGreedyRoutingOption *greedyOption);
    void setOptimizedGeographicGreedyRoutingOptionOnNetworkDatagram(Packet *packet, const Ptr<const NetworkHeaderBase>& networkHeader, OptimizedGeographicGreedyRoutingOption *greedyOption);

    // returns nullptr if not found
    OptimizedGeographicGreedyRoutingOption *findOptimizedGeographicGreedyRoutingOptionInNetworkDatagramForUpdate(const Ptr<NetworkHeaderBase>& networkHeader);
    const OptimizedGeographicGreedyRoutingOption *findOptimizedGeographicGreedyRoutingOptionInNetworkDatagram(const Ptr<const NetworkHeaderBase>& networkHeader) const;

    // throws an error when not found
    const OptimizedGeographicGreedyRoutingOption *getOptimizedGeographicGreedyRoutingOptionFromNetworkDatagram(const Ptr<const NetworkHeaderBase>& networkHeader) const;

    // configuration
    void configureInterfaces();

    // position
    void storePositionInGlobalRegistry(const L3Address& address, const Coord& position, const L3Address& viaAddress, double betweenness, int queueLength) const;
    void storeSelfPositionInGlobalRegistry() const;
    Coord getNeighborPosition(const L3Address& address) const;
    m groundStationRange;

    // address
    L3Address getSelfAddress() const;

    // neighbor
    // Get next expiration time for 1-hop neighbors
    simtime_t getNextOneHopNeighborExpiration();
    // Get next expiration time for 2-hop neighbors
    simtime_t getNextTwoHopNeighborExpiration();
    // Get next expiration time for 3-hop neighbors
    simtime_t getNextThreeHopNeighborExpiration();
    // Get next expiration time for 4-hop neighbors
    simtime_t getNextFourHopNeighborExpiration();
    // Purge old 1-hop neighbors and 2-hop neighbors and 3-hop neighbors
    void purgeNeighbors();

    // next hop
    L3AddressVector farthestFirstTraversal(L3AddressVector& NeighborAddresses, size_t m);
    L3AddressVector enhancedFarthestFirstTraversal(L3AddressVector& NeighborAddresses, int hops, size_t m);
    L3AddressVector farthestFirstTraversalWithPreSelection(const L3AddressVector& NeighborAddresses, const CoordVector& preSelectedPositions, int hops, size_t m);
    L3AddressVector farthestFirstTraversalWithoutThreshold(const L3AddressVector& NeighborAddresses, const CoordVector& preSelectedPositions, size_t m);
    L3Address findNextHop(const L3Address& destination, OptimizedGeographicGreedyRoutingOption *greedyOption);
    L3Address findExpectedAdvanceNextHop(const L3Address& destination, OptimizedGeographicGreedyRoutingOption *greedyOption);
    L3Address findExpectedDirectionalAdvanceNextHop(const L3Address& destination, OptimizedGeographicGreedyRoutingOption *greedyOption);
    std::vector<std::pair<L3Address, Coord>> getConvexHullNodes() const;
    int determineTurnDirection(const Coord& p, const Coord& q, const Coord& r) const;
    static bool sortByCoordinates(const std::pair<L3Address, Coord>& p1, const std::pair<L3Address, Coord>& p2);
    Coord calculateDirectionVector(const std::pair<L3Address, Coord>& node1, const std::pair<L3Address, Coord>& node2) const;
    double calculateAngleBetweenVectors(const Coord& vector1, const Coord& vector2) const;

    std::map<L3Address, double> neighborDistances;
    std::map<L3Address, double> neighborAdvances;
    std::map<L3Address, double> transformedAdvances;

    std::map<L3Address, double> transformedBetweenness;
    std::map<L3Address, double> normalizedBetweenness;

    void calculateNeighborDistancesAndAdvances(const Coord& destinationPosition);
    void calculateAndNormalizeBetweenness();

    // routing
    Result routeDatagram(Packet *datagram, OptimizedGeographicGreedyRoutingOption *greedyOption);

    // netfilter
    virtual Result datagramPreRoutingHook(Packet *datagram) override;
    virtual Result datagramForwardHook(Packet *datagram) override { return ACCEPT; }
    virtual Result datagramPostRoutingHook(Packet *datagram) override { return ACCEPT; }
    virtual Result datagramLocalInHook(Packet *datagram) override;
    virtual Result datagramLocalOutHook(Packet *datagram) override;

    // lifecycle
    virtual void handleStartOperation(LifecycleOperation *operation) override;
    virtual void handleStopOperation(LifecycleOperation *operation) override;
    virtual void handleCrashOperation(LifecycleOperation *operation) override;

    // notification
    virtual void receiveSignal(cComponent *source, simsignal_t signalID, cObject *obj, cObject *details) override;

    simsignal_t hopCountSignal;
    simsignal_t routingFailedSignal;
    simsignal_t greedyForwardingFailedSignal;

    // Signal identifiers
    simsignal_t beaconSentBytesSignal;
    simsignal_t beaconSentCountSignal;

};

#endif // ifndef __INET_GREEDY_H

