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

#include "PositionTableModified.h"

namespace inet {

// Function to get 1-hop neighbor addresses
L3AddressVector PositionTableModified::getOneHopNeighborAddresses() const
{
    L3AddressVector oneHopNeighborsaddresses;
    for (const auto & elem : addressToPositionMapOneHop)
        oneHopNeighborsaddresses.push_back(elem.first);
    return oneHopNeighborsaddresses;
}

// Function to get 2-hop neighbor addresses
L3AddressVector PositionTableModified::getTwoHopNeighborAddresses() const {
    L3AddressVector twoHopNeighborsaddresses;
    for (const auto & elem : addressToPositionMapTwoHop)
        twoHopNeighborsaddresses.push_back(elem.first);
    return twoHopNeighborsaddresses;
}

// Function to get 3-hop neighbor addresses
L3AddressVector PositionTableModified::getThreeHopNeighborAddresses() const {
    L3AddressVector threeHopNeighborsaddresses;
    for (const auto & elem : addressToPositionMapThreeHop)
        threeHopNeighborsaddresses.push_back(elem.first);
    return threeHopNeighborsaddresses;
}

// Function to get 4-hop neighbor addresses
L3AddressVector PositionTableModified::getFourHopNeighborAddresses() const {
    L3AddressVector fourHopNeighborsaddresses;
    for (const auto & elem : addressToPositionMapFourHop)
        fourHopNeighborsaddresses.push_back(elem.first);
    return fourHopNeighborsaddresses;
}

// Retrieves a map of all neighbors with their positions, regardless of hop count
std::map<L3Address, Coord> PositionTableModified::getAllNeighborsWithPositions() const {
    std::map<L3Address, Coord> allNeighbors;

    // Helper lambda to process each map and collect addresses with positions
    auto processMap = [&](const std::map<L3Address, AddressToPositionMapValue>& map) {
        for (const auto& elem : map) {
            allNeighbors[elem.first] = elem.second.position;
        }
    };

    // Process each map from one-hop to four-hop neighbors
    processMap(addressToPositionMapOneHop);
    processMap(addressToPositionMapTwoHop);
    processMap(addressToPositionMapThreeHop);
    processMap(addressToPositionMapFourHop);

    return allNeighbors;
}

// Check if an address is present in the 1-hop neighbors map
bool PositionTableModified::hasOneHopNeighborPosition(const L3Address& address) const
{
    AddressToPositionMap::const_iterator it = addressToPositionMapOneHop.find(address);
    return it != addressToPositionMapOneHop.end();
}

// Check if an address is present in the 2-hop neighbors map
bool PositionTableModified::hasTwoHopNeighborPosition(const L3Address& address) const {
    AddressToPositionMap::const_iterator it = addressToPositionMapTwoHop.find(address);
    return it != addressToPositionMapTwoHop.end();
}

// Check if an address is present in the 3-hop neighbors map
bool PositionTableModified::hasThreeHopNeighborPosition(const L3Address& address) const {
    AddressToPositionMap::const_iterator it = addressToPositionMapThreeHop.find(address);
    return it != addressToPositionMapThreeHop.end();
}

// Check if an address is present in the 4-hop neighbors map
bool PositionTableModified::hasFourHopNeighborPosition(const L3Address& address) const {
    AddressToPositionMap::const_iterator it = addressToPositionMapFourHop.find(address);
    return it != addressToPositionMapFourHop.end();
}

// Get position for a 1-hop neighbor
Coord PositionTableModified::getOneHopNeighborPosition(const L3Address& address) const
{
    AddressToPositionMap::const_iterator it = addressToPositionMapOneHop.find(address);
    if (it == addressToPositionMapOneHop.end())
        return Coord(NaN, NaN, NaN);
    else
        return it->second.position;
}

// Get position for a 2-hop neighbor
Coord PositionTableModified::getTwoHopNeighborPosition(const L3Address& address) const
{
    AddressToPositionMap::const_iterator it = addressToPositionMapTwoHop.find(address);
    if (it == addressToPositionMapTwoHop.end())
        return Coord(NaN, NaN, NaN);
    else
        return it->second.position;
}

// Get position for a 3-hop neighbor
Coord PositionTableModified::getThreeHopNeighborPosition(const L3Address& address) const
{
    AddressToPositionMap::const_iterator it = addressToPositionMapThreeHop.find(address);
    if (it == addressToPositionMapThreeHop.end())
        return Coord(NaN, NaN, NaN);
    else
        return it->second.position;
}

// Get position for a 4-hop neighbor
Coord PositionTableModified::getFourHopNeighborPosition(const L3Address& address) const
{
    AddressToPositionMap::const_iterator it = addressToPositionMapFourHop.find(address);
    if (it == addressToPositionMapFourHop.end())
        return Coord(NaN, NaN, NaN);
    else
        return it->second.position;
}

// Get position by searching 1-hop, 2-hop and 3-hop neighbor
Coord PositionTableModified::getNeighborPosition(const L3Address& address) const
{
    // Check if the address is a one-hop neighbor and get the position
    if (hasOneHopNeighborPosition(address)) {
        return getOneHopNeighborPosition(address);
    }
    // Check if the address is a two-hop neighbor and get the position
    else if (hasTwoHopNeighborPosition(address)) {
        return getTwoHopNeighborPosition(address);
    }
    // Check if the address is a three-hop neighbor and get the position
    else if (hasThreeHopNeighborPosition(address)) {
        return getThreeHopNeighborPosition(address);
    }
    // Check if the address is a four-hop neighbor and get the position
    else if (hasFourHopNeighborPosition(address)) {
        return getFourHopNeighborPosition(address);
    }
    // If the address is not found in any, return invalid Coord
    return Coord(NaN, NaN, NaN);
}

// Get viaAddress for a 1-hop neighbor
L3Address PositionTableModified::getOneHopNeighborViaAddress(const L3Address& address) const
{
    auto it = addressToPositionMapOneHop.find(address);
    if (it == addressToPositionMapOneHop.end())
        return L3Address();  // Return a default L3Address to indicate 'not found'
    else
        return it->second.viaAddress;
}

// Get viaAddress for a 2-hop neighbor
L3Address PositionTableModified::getTwoHopNeighborViaAddress(const L3Address& address) const
{
    auto it = addressToPositionMapTwoHop.find(address);
    if (it == addressToPositionMapTwoHop.end())
        return L3Address();  // Return a default L3Address to indicate 'not found'
    else
        return it->second.viaAddress;
}

// Get viaAddress for a 3-hop neighbor
L3Address PositionTableModified::getThreeHopNeighborViaAddress(const L3Address& address) const
{
    auto it = addressToPositionMapThreeHop.find(address);
    if (it == addressToPositionMapThreeHop.end())
        return L3Address();  // Return a default L3Address to indicate 'not found'
    else
        return it->second.viaAddress;
}

// Get viaAddress for a 4-hop neighbor
L3Address PositionTableModified::getFourHopNeighborViaAddress(const L3Address& address) const
{
    auto it = addressToPositionMapFourHop.find(address);
    if (it == addressToPositionMapFourHop.end())
        return L3Address();  // Return a default L3Address to indicate 'not found'
    else
        return it->second.viaAddress;
}

L3Address PositionTableModified::getViaAddress(const L3Address& address) const {
    // Try to find viaAddress in one-hop neighbors
    L3Address via = getOneHopNeighborViaAddress(address);
    if (!via.isUnspecified()) return via;

    // Try to find viaAddress in two-hop neighbors
    via = getTwoHopNeighborViaAddress(address);
    if (!via.isUnspecified()) return via;

    // Try to find viaAddress in three-hop neighbors
    via = getThreeHopNeighborViaAddress(address);
    if (!via.isUnspecified()) return via;

    // Try to find viaAddress in four-hop neighbors
    via = getFourHopNeighborViaAddress(address);
    if (!via.isUnspecified()) return via;

    // If not found in any, throw an error or handle it as needed
    throw std::runtime_error("Address not found in any hop maps");
}

std::vector<L3Address> PositionTableModified::getTwoHopNeighborViaAddresses(const L3Address& address) const {
    auto it = addressToPositionMapTwoHop.find(address);
    if (it == addressToPositionMapTwoHop.end())
        return {};  // no entry means no vias
    return it->second.viaAddresses;
}

std::vector<L3Address> PositionTableModified::getThreeHopNeighborViaAddresses(const L3Address& address) const {
    auto it = addressToPositionMapThreeHop.find(address);
    if (it == addressToPositionMapThreeHop.end())
        return {};
    return it->second.viaAddresses;
}

std::vector<L3Address> PositionTableModified::getFourHopNeighborViaAddresses(const L3Address& address) const {
    auto it = addressToPositionMapFourHop.find(address);
    if (it == addressToPositionMapFourHop.end())
        return {};
    return it->second.viaAddresses;
}

// Function to get the betweenness of a 1-hop neighbor
double PositionTableModified::getOneHopNeighborBetweenness(const L3Address& address) const {
    auto it = addressToPositionMapOneHop.find(address);
    if (it != addressToPositionMapOneHop.end())
        return it->second.betweenness;
    return -1;  // Return -1 or another invalid value if not found
}

// Function to get the betweenness of a 2-hop neighbor
double PositionTableModified::getTwoHopNeighborBetweenness(const L3Address& address) const {
    auto it = addressToPositionMapTwoHop.find(address);
    if (it != addressToPositionMapTwoHop.end())
        return it->second.betweenness;
    return -1;  // Return -1 or another invalid value if not found
}

// Function to get the betweenness of a 3-hop neighbor
double PositionTableModified::getThreeHopNeighborBetweenness(const L3Address& address) const {
    auto it = addressToPositionMapThreeHop.find(address);
    if (it != addressToPositionMapThreeHop.end())
        return it->second.betweenness;
    return -1;  // Return -1 or another invalid value if not found
}

// Function to get the betweenness of a 4-hop neighbor
double PositionTableModified::getFourHopNeighborBetweenness(const L3Address& address) const {
    auto it = addressToPositionMapFourHop.find(address);
    if (it != addressToPositionMapFourHop.end())
        return it->second.betweenness;
    return -1;  // Return -1 or another invalid value if not found
}

// Get the betweeness value for a k-hop neighbor
double PositionTableModified::getNeighborBetweenness(const L3Address& address) const {
    double betweenness;

    // Check betweenness for 1-hop neighbors
    betweenness = getOneHopNeighborBetweenness(address);
    if (betweenness != -1) return betweenness;

    // Check betweenness for 2-hop neighbors
    betweenness = getTwoHopNeighborBetweenness(address);
    if (betweenness != -1) return betweenness;

    // Check betweenness for 3-hop neighbors
    betweenness = getThreeHopNeighborBetweenness(address);
    if (betweenness != -1) return betweenness;

    // Check betweenness for 4-hop neighbors
    betweenness = getFourHopNeighborBetweenness(address);
    if (betweenness != -1) return betweenness;

    // Throw runtime error if not found in any hop category
    throw std::runtime_error("Address not found in any neighborhood category.");
}

// Function to get all neighbors with their betweenness, regardless of hop count
std::map<L3Address, double> PositionTableModified::getAllNeighborsWithBetweenness() const {
    std::map<L3Address, double> allNeighborsBetweenness;

    // Helper lambda to process each map and collect addresses with betweenness
    auto processMap = [&](const std::map<L3Address, AddressToPositionMapValue>& map) {
        for (const auto& elem : map) {
            allNeighborsBetweenness[elem.first] = elem.second.betweenness;
        }
    };

    // Process each map from one-hop to four-hop neighbors
    processMap(addressToPositionMapOneHop);
    processMap(addressToPositionMapTwoHop);
    processMap(addressToPositionMapThreeHop);
    processMap(addressToPositionMapFourHop);

    return allNeighborsBetweenness;
}

// Function to get the queue length of a 1-hop neighbor
int PositionTableModified::getOneHopNeighborQueueLength(const L3Address& address) const {
    auto it = addressToPositionMapOneHop.find(address);
    if (it != addressToPositionMapOneHop.end())
        return it->second.queueLength;
    return -1;  // Return -1 or another invalid value if not found
}

// Function to get the queue length of a 2-hop neighbor
int PositionTableModified::getTwoHopNeighborQueueLength(const L3Address& address) const {
    auto it = addressToPositionMapTwoHop.find(address);
    if (it != addressToPositionMapTwoHop.end())
        return it->second.queueLength;
    return -1;  // Return -1 or another invalid value if not found
}

// Function to get the queue length of a 3-hop neighbor
int PositionTableModified::getThreeHopNeighborQueueLength(const L3Address& address) const {
    auto it = addressToPositionMapThreeHop.find(address);
    if (it != addressToPositionMapThreeHop.end())
        return it->second.queueLength;
    return -1;  // Return -1 or another invalid value if not found
}

// Function to get the queue length of a 4-hop neighbor
int PositionTableModified::getFourHopNeighborQueueLength(const L3Address& address) const {
    auto it = addressToPositionMapFourHop.find(address);
    if (it != addressToPositionMapFourHop.end())
        return it->second.queueLength;
    return -1;  // Return -1 or another invalid value if not found
}

// Get the queue length for a k-hop neighbor
int PositionTableModified::getNeighborQueueLength(const L3Address& address) const {
    int queueLength;

    // Check queue length for 1-hop neighbors
    queueLength = getOneHopNeighborQueueLength(address);
    if (queueLength != -1) return queueLength;

    // Check queue length for 2-hop neighbors
    queueLength = getTwoHopNeighborQueueLength(address);
    if (queueLength != -1) return queueLength;

    // Check queue length for 3-hop neighbors
    queueLength = getThreeHopNeighborQueueLength(address);
    if (queueLength != -1) return queueLength;

    // Check queue length for 4-hop neighbors
    queueLength = getFourHopNeighborQueueLength(address);
    if (queueLength != -1) return queueLength;

    // Throw runtime error if not found in any hop category
    throw std::runtime_error("Address not found in any neighborhood category.");
}

std::map<L3Address, int> PositionTableModified::getOneHopNeighborsWithQueueLength() const {
    std::map<L3Address, int> oneHopQueueLengths;

    // Helper lambda to process a single map
    auto processMap = [&](const std::map<L3Address, AddressToPositionMapValue>& map) {
        for (const auto& elem : map) {
            oneHopQueueLengths[elem.first] = elem.second.queueLength;
        }
    };

    // Only process the one-hop map
    processMap(addressToPositionMapOneHop);

    return oneHopQueueLengths;
}

// Function to get all neighbors with their queue lengths, regardless of hop count
std::map<L3Address, int> PositionTableModified::getAllNeighborsWithQueueLength() const {
    std::map<L3Address, int> allNeighborsQueueLength;

    // Helper lambda to process each map and collect addresses with queue lengths
    auto processMap = [&](const std::map<L3Address, AddressToPositionMapValue>& map) {
        for (const auto& elem : map) {
            allNeighborsQueueLength[elem.first] = elem.second.queueLength;
        }
    };

    // Process each map from one-hop to four-hop neighbors
    processMap(addressToPositionMapOneHop);
    processMap(addressToPositionMapTwoHop);
    processMap(addressToPositionMapThreeHop);
    processMap(addressToPositionMapFourHop);

    return allNeighborsQueueLength;
}

// Get 2-hop neighbors reachable via a specific direct neighbor
L3AddressVector PositionTableModified::getTwoHopNeighborsWithViaAddress(const L3Address& viaAddress) const {
    L3AddressVector addresses;
    for (const auto& elem : addressToPositionMapTwoHop) {
        const auto& vias = elem.second.viaAddresses;
        if (std::find(vias.begin(), vias.end(), viaAddress) != vias.end()) {
            addresses.push_back(elem.first);
        }
    }
    return addresses;
}

// Get 3-hop neighbors reachable via a specific direct neighbor
L3AddressVector PositionTableModified::getThreeHopNeighborsWithViaAddress(const L3Address& viaAddress) const {
    L3AddressVector addresses;
    for (const auto& elem : addressToPositionMapThreeHop) {
        const auto& vias = elem.second.viaAddresses;
        if (std::find(vias.begin(), vias.end(), viaAddress) != vias.end()) {
            addresses.push_back(elem.first);
        }
    }
    return addresses;
}

// Get 4-hop neighbors reachable via a specific direct neighbor
L3AddressVector PositionTableModified::getFourHopNeighborsWithViaAddress(const L3Address& viaAddress) const {
    L3AddressVector addresses;
    for (const auto& elem : addressToPositionMapFourHop) {
        const auto& vias = elem.second.viaAddresses;
        if (std::find(vias.begin(), vias.end(), viaAddress) != vias.end()) {
            addresses.push_back(elem.first);
        }
    }
    return addresses;
}

// Set position for a 1-hop neighbor
void PositionTableModified::setOneHopNeighborPosition(const L3Address& address, const Coord& coord, const L3Address& viaAddress, double betweenness, int queueLength) {
    ASSERT(!address.isUnspecified());
    addressToPositionMapOneHop[address] = AddressToPositionMapValue(simTime(), coord, viaAddress, betweenness, queueLength);
}

// Set position for a 2-hop neighbor
void PositionTableModified::setTwoHopNeighborPosition(const L3Address& address, const Coord& coord, const L3Address& viaAddress, double betweenness, int queueLength) {
    ASSERT(!address.isUnspecified());
    if (addressToPositionMapOneHop.find(address) == addressToPositionMapOneHop.end()) {
        addressToPositionMapTwoHop[address] = AddressToPositionMapValue(simTime(), coord, viaAddress, betweenness, queueLength);
    }
}

// Set position for a 3-hop neighbor
void PositionTableModified::setThreeHopNeighborPosition(const L3Address& address, const Coord& coord, const L3Address& viaAddress, double betweenness, int queueLength) {
    ASSERT(!address.isUnspecified());
    if (addressToPositionMapOneHop.find(address) == addressToPositionMapOneHop.end() && addressToPositionMapTwoHop.find(address) == addressToPositionMapTwoHop.end()) {
        addressToPositionMapThreeHop[address] = AddressToPositionMapValue(simTime(), coord, viaAddress, betweenness, queueLength);
    }
}

// Set position for a 4-hop neighbor
void PositionTableModified::setFourHopNeighborPosition(const L3Address& address, const Coord& coord, const L3Address& viaAddress, double betweenness, int queueLength) {
    ASSERT(!address.isUnspecified());
    if (addressToPositionMapOneHop.find(address) == addressToPositionMapOneHop.end() && addressToPositionMapTwoHop.find(address) == addressToPositionMapTwoHop.end() && addressToPositionMapThreeHop.find(address) == addressToPositionMapThreeHop.end()) {
        addressToPositionMapFourHop[address] = AddressToPositionMapValue(simTime(), coord, viaAddress, betweenness, queueLength);
    }
}

void PositionTableModified::setPositionBasedOnHops(const L3Address& address, const Coord& coord, const L3Address& viaAddress, double betweenness, int queueLength, int hopCount) {
    ASSERT(!address.isUnspecified());

    if (hopCount == 1) {
        // unchanged one-hop logic
        // Set as one-hop neighbor and remove from two-hop, three-hop, and four-hop if present
        addressToPositionMapOneHop[address] = AddressToPositionMapValue(simTime(), coord, viaAddress, betweenness, queueLength);
        removeTwoHopNeighborPosition(address);
        removeThreeHopNeighborPosition(address);
        removeFourHopNeighborPosition(address);
    }
    else if (hopCount == 2) {
        // Set as two-hop neighbor only if not already a one-hop neighbor
        if (addressToPositionMapOneHop.find(address) == addressToPositionMapOneHop.end()) {
            // ── begin minimal multi-hop change ──
            auto it = addressToPositionMapTwoHop.find(address);
            if (it == addressToPositionMapTwoHop.end()) {
                // first 2-hop insertion
                addressToPositionMapTwoHop[address] = AddressToPositionMapValue(simTime(), coord, viaAddress, std::vector<L3Address>{viaAddress}, betweenness, queueLength);
            }
            else {
                // update existing 2-hop entry
                auto& entry = it->second;
                entry.position    = coord;
                entry.viaAddress    = viaAddress; // <<— update the single viaAddress field
                entry.betweenness = betweenness;
                entry.queueLength = queueLength;
                entry.timestamp   = simTime();
                // append via into the vector if new
                if (std::find(entry.viaAddresses.begin(),
                              entry.viaAddresses.end(),
                              viaAddress)
                    == entry.viaAddresses.end())
                {
                    entry.viaAddresses.push_back(viaAddress);
                }
            }
            // ── end minimal multi-hop change ──
            removeThreeHopNeighborPosition(address);
            removeFourHopNeighborPosition(address);
        }
    }
    else if (hopCount == 3) {
        // Set as three-hop neighbor only if not known through fewer hops
        if (addressToPositionMapOneHop.find(address) == addressToPositionMapOneHop.end() &&
            addressToPositionMapTwoHop.find(address) == addressToPositionMapTwoHop.end()) {
            // ── begin minimal multi-hop change ──
            auto it = addressToPositionMapThreeHop.find(address);
            if (it == addressToPositionMapThreeHop.end()) {
                // first 3-hop insertion
                addressToPositionMapThreeHop[address] = AddressToPositionMapValue(simTime(), coord, viaAddress, std::vector<L3Address>{viaAddress}, betweenness, queueLength);
            }
            else {
                // update existing 3-hop entry
                auto& entry = it->second;
                entry.position    = coord;
                entry.viaAddress    = viaAddress; // <<— update the single viaAddress field
                entry.betweenness = betweenness;
                entry.queueLength = queueLength;
                entry.timestamp   = simTime();
                // append via into the vector if new
                if (std::find(entry.viaAddresses.begin(),
                              entry.viaAddresses.end(),
                              viaAddress)
                    == entry.viaAddresses.end())
                {
                    entry.viaAddresses.push_back(viaAddress);
                }
            }
            // ── end minimal multi-hop change ──
            removeFourHopNeighborPosition(address);
        }
    }
    else if (hopCount == 4) {
        // Set as four-hop neighbor only if not known through fewer hops
        if (addressToPositionMapOneHop.find(address) == addressToPositionMapOneHop.end() &&
            addressToPositionMapTwoHop.find(address) == addressToPositionMapTwoHop.end() &&
            addressToPositionMapThreeHop.find(address) == addressToPositionMapThreeHop.end()) {
            // ── begin minimal multi-hop change ──
            auto it = addressToPositionMapFourHop.find(address);
            if (it == addressToPositionMapFourHop.end()) {
                addressToPositionMapFourHop[address] = AddressToPositionMapValue(simTime(), coord, viaAddress, std::vector<L3Address>{viaAddress}, betweenness, queueLength);
            }
            else {
                // update existing 3-hop entry
                auto& entry = it->second;
                entry.position    = coord;
                entry.viaAddress    = viaAddress; // <<— update the single viaAddress field
                entry.betweenness = betweenness;
                entry.queueLength = queueLength;
                entry.timestamp   = simTime();
                // append via into the vector if new
                if (std::find(entry.viaAddresses.begin(),
                              entry.viaAddresses.end(),
                              viaAddress)
                    == entry.viaAddresses.end())
                {
                    entry.viaAddresses.push_back(viaAddress);
                }
            }
            // ── end minimal multi-hop change ──
        }
    }
    // Additional logic for more hops can be added here if necessary
}

// Remove position for a 1-hop neighbor
void PositionTableModified::removeOneHopNeighborPosition(const L3Address& address)
{
    // 1) Remove the 1-hop entry itself
    auto it = addressToPositionMapOneHop.find(address);
    if (it != addressToPositionMapOneHop.end())
        addressToPositionMapOneHop.erase(it);

    // 2) Purge this address as a 'via' from all 2/3/4-hop entries
    for (const auto& dest : getTwoHopNeighborAddresses())
        removeViaAddressFromTwoHop(dest, address);
    for (const auto& dest : getThreeHopNeighborAddresses())
        removeViaAddressFromThreeHop(dest, address);
    for (const auto& dest : getFourHopNeighborAddresses())
        removeViaAddressFromFourHop(dest, address);
}

// Remove position for a 2-hop neighbor
void PositionTableModified::removeTwoHopNeighborPosition(const L3Address& address)
{
    auto it = addressToPositionMapTwoHop.find(address);
    if (it != addressToPositionMapTwoHop.end())
        addressToPositionMapTwoHop.erase(it);
}

// Remove position for a 3-hop neighbor
void PositionTableModified::removeThreeHopNeighborPosition(const L3Address& address)
{
    auto it = addressToPositionMapThreeHop.find(address);
    if (it != addressToPositionMapThreeHop.end())
        addressToPositionMapThreeHop.erase(it);
}

// Remove position for a 4-hop neighbor
void PositionTableModified::removeFourHopNeighborPosition(const L3Address& address)
{
    auto it = addressToPositionMapFourHop.find(address);
    if (it != addressToPositionMapFourHop.end())
        addressToPositionMapFourHop.erase(it);
}

void PositionTableModified::removeViaAddressFromTwoHop(const L3Address& address, const L3Address& via)
{
    auto it = addressToPositionMapTwoHop.find(address);
    if (it == addressToPositionMapTwoHop.end())
        return;
    auto& vec = it->second.viaAddresses;
    vec.erase(std::remove(vec.begin(), vec.end(), via), vec.end());
    if (vec.empty())
        addressToPositionMapTwoHop.erase(it);
}

void PositionTableModified::removeViaAddressFromThreeHop(const L3Address& address, const L3Address& via)
{
    auto it = addressToPositionMapThreeHop.find(address);
    if (it == addressToPositionMapThreeHop.end())
        return;
    auto& vec = it->second.viaAddresses;
    vec.erase(std::remove(vec.begin(), vec.end(), via), vec.end());
    if (vec.empty())
        addressToPositionMapThreeHop.erase(it);
}

void PositionTableModified::removeViaAddressFromFourHop(const L3Address& address, const L3Address& via)
{
    auto it = addressToPositionMapFourHop.find(address);
    if (it == addressToPositionMapFourHop.end())
        return;
    auto& vec = it->second.viaAddresses;
    vec.erase(std::remove(vec.begin(), vec.end(), via), vec.end());
    if (vec.empty())
        addressToPositionMapFourHop.erase(it);
}

// Remove old positions for 1-hop neighbors
void PositionTableModified::removeOldOneHopNeighborPositions(simtime_t timestamp)
{
    for (auto it = addressToPositionMapOneHop.begin(); it != addressToPositionMapOneHop.end(); ) {
        if (it->second.timestamp <= timestamp) {
            // capture the expired 1-hop address
            L3Address expired = it->first;
            it = addressToPositionMapOneHop.erase(it);

            // also purge it from all multi-hop via lists:
            // 2-hop
            for (auto& dest : getTwoHopNeighborAddresses())
                removeViaAddressFromTwoHop(dest, expired);
            // 3-hop
            for (auto& dest : getThreeHopNeighborAddresses())
                removeViaAddressFromThreeHop(dest, expired);
            // 4-hop
            for (auto& dest : getFourHopNeighborAddresses())
                removeViaAddressFromFourHop(dest, expired);

        }
        else
            ++it;
    }
}

// Remove old positions for 2-hop neighbors
void PositionTableModified::removeOldTwoHopNeighborPositions(simtime_t timestamp)
{
    for (auto it = addressToPositionMapTwoHop.begin(); it != addressToPositionMapTwoHop.end(); ) {
        if (it->second.timestamp <= timestamp)
            it = addressToPositionMapTwoHop.erase(it);
        else
            ++it;
    }
}

// Remove old positions for 3-hop neighbors
void PositionTableModified::removeOldThreeHopNeighborPositions(simtime_t timestamp)
{
    for (auto it = addressToPositionMapThreeHop.begin(); it != addressToPositionMapThreeHop.end(); ) {
        if (it->second.timestamp <= timestamp)
            it = addressToPositionMapThreeHop.erase(it);
        else
            ++it;
    }
}

// Remove old positions for 4-hop neighbors
void PositionTableModified::removeOldFourHopNeighborPositions(simtime_t timestamp)
{
    for (auto it = addressToPositionMapFourHop.begin(); it != addressToPositionMapFourHop.end(); ) {
        if (it->second.timestamp <= timestamp)
            it = addressToPositionMapFourHop.erase(it);
        else
            ++it;
    }
}

// Clear 1-hop neighbor map
void PositionTableModified::clearOneHopMap()
{
    addressToPositionMapOneHop.clear();
}

// Clear 2-hop neighbor map
void PositionTableModified::clearTwoHopMap()
{
    addressToPositionMapTwoHop.clear();
}

// Clear 3-hop neighbor map
void PositionTableModified::clearThreeHopMap()
{
    addressToPositionMapThreeHop.clear();
}

// Clear 4-hop neighbor map
void PositionTableModified::clearFourHopMap()
{
    addressToPositionMapFourHop.clear();
}

// Get the oldest position from the 1-hop map
simtime_t PositionTableModified::getOldestOneHopPosition() const
{
    simtime_t oldestPosition = SimTime::getMaxTime();
    for (const auto & elem : addressToPositionMapOneHop) {
        const simtime_t& time = elem.second.timestamp;
        if (time < oldestPosition)
            oldestPosition = time;
    }
    return oldestPosition;
}

// Get the oldest position from the 2-hop map
simtime_t PositionTableModified::getOldestTwoHopPosition() const {
    simtime_t oldestPosition = SimTime::getMaxTime();
    for (const auto & elem : addressToPositionMapTwoHop) {
        const simtime_t& time = elem.second.timestamp;
        if (time < oldestPosition)
            oldestPosition = time;
    }
    return oldestPosition;
}

// Get the oldest position from the 3-hop map
simtime_t PositionTableModified::getOldestThreeHopPosition() const {
    simtime_t oldestPosition = SimTime::getMaxTime();
    for (const auto & elem : addressToPositionMapThreeHop) {
        const simtime_t& time = elem.second.timestamp;
        if (time < oldestPosition)
            oldestPosition = time;
    }
    return oldestPosition;
}

// Get the oldest position from the 4-hop map
simtime_t PositionTableModified::getOldestFourHopPosition() const {
    simtime_t oldestPosition = SimTime::getMaxTime();
    for (const auto & elem : addressToPositionMapFourHop) {
        const simtime_t& time = elem.second.timestamp;
        if (time < oldestPosition)
            oldestPosition = time;
    }
    return oldestPosition;
}

std::ostream& operator<<(std::ostream& o, const PositionTableModified& t) {
    o << "{ ||1-hop||: ";
    for (const auto& elem : t.addressToPositionMapOneHop) {
        o << elem.first << ":( t: " << elem.second.timestamp
          << "; pos: " << elem.second.position
          << "; via: " << elem.second.viaAddress
          << "; betweenness: " << elem.second.betweenness
          << "; queueLength: " << elem.second.queueLength << ") ";
    }

    o << " ||2-hop||: ";
    for (const auto& elem : t.addressToPositionMapTwoHop) {
        o << elem.first << ":( t: " << elem.second.timestamp
          << "; pos: " << elem.second.position
          << "; via: " << elem.second.viaAddress
          << "; viaAddrs: [";
            for (size_t i = 0; i < elem.second.viaAddresses.size(); ++i) {
                o << elem.second.viaAddresses[i];
                if (i + 1 < elem.second.viaAddresses.size())
                    o << ",";
            }
        o << "]"
          << "; betweenness: " << elem.second.betweenness
          << "; queueLength: " << elem.second.queueLength << ") ";
    }
    o << "}";

    o << " ||3-hop||: ";
    for (const auto& elem : t.addressToPositionMapThreeHop) {
        o << elem.first << ":( t: " << elem.second.timestamp
          << "; pos: " << elem.second.position
          << "; via: " << elem.second.viaAddress
          << "; viaAddrs: [";
            for (size_t i = 0; i < elem.second.viaAddresses.size(); ++i) {
                o << elem.second.viaAddresses[i];
                if (i + 1 < elem.second.viaAddresses.size())
                    o << ",";
            }
        o << "]"
          << "; betweenness: " << elem.second.betweenness
          << "; queueLength: " << elem.second.queueLength << ") ";
    }
    o << "}";

    o << " ||4-hop||: ";
    for (const auto& elem : t.addressToPositionMapFourHop) {
        o << elem.first << ":( t: " << elem.second.timestamp
          << "; pos: " << elem.second.position
          << "; via: " << elem.second.viaAddress
          << "; viaAddrs: [";
            for (size_t i = 0; i < elem.second.viaAddresses.size(); ++i) {
                o << elem.second.viaAddresses[i];
                if (i + 1 < elem.second.viaAddresses.size())
                    o << ",";
            }
        o << "]"
          << "; betweenness: " << elem.second.betweenness
          << "; queueLength: " << elem.second.queueLength << ") ";
    }
    o << "}";

    return o;
}

} // namespace inet

