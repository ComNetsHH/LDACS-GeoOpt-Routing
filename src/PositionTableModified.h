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

#ifndef __INET_POSITIONTABLEMODIFIED_H
#define __INET_POSITIONTABLEMODIFIED_H

#include <map>
#include <vector>
#include <algorithm>
#include "inet/common/INETDefs.h"
#include "inet/common/geometry/common/Coord.h"
#include "inet/networklayer/common/L3Address.h"
#include "OptimizedGeographicGreedyRouting_m.h"

namespace inet {

/**
 * This class provides a mapping between node addresses and their positions.
 */
class PositionTableModified
{
  private:
    struct AddressToPositionMapValue {
      simtime_t timestamp;
      Coord position;
      // ONLY for hopCount == 1:
      L3Address viaAddress; // the single direct neighbor
      // ONLY for hopCount > 1:
      std::vector<L3Address>  viaAddresses;  // all direct neighbors at that hop count
      double betweenness;  
      int queueLength;  
      
      AddressToPositionMapValue() 
          : timestamp(-1),  // time of the most recent beacon (Negative value for invalid timestamp)
            position(),     // Default Coord value, representing an invalid position
            viaAddress(Ipv4Address("0.0.0.0")),  // Default IPv4 address
            viaAddresses(),
            betweenness(0.0),  // Default betweenness value, potentially representing an initial state or invalid betweenness
            queueLength(0) {}  // Default queue length

      // 1) Via‐only constructor: set viaAddress, leave viaAddresses empty (used for 1-hop)
      AddressToPositionMapValue(simtime_t t, Coord p, L3Address via, double b, int q)
          : timestamp(t), position(p), viaAddress(via), viaAddresses(), betweenness(b), queueLength(q) {}
      
      // 2) Via + vias constructor: set both viaAddress and viaAddresses (used for k-hop, k > 1)
      AddressToPositionMapValue(simtime_t t, Coord p, L3Address via, const std::vector<L3Address>& vias, double b, int q)
          : timestamp(t), position(p), viaAddress(via), viaAddresses(vias), betweenness(b), queueLength(q) {}
    };
    typedef std::map<L3Address, AddressToPositionMapValue> AddressToPositionMap;

    // Define separate maps for 1-hop and 2-hop neighbors
    AddressToPositionMap addressToPositionMapOneHop;
    AddressToPositionMap addressToPositionMapTwoHop;
    AddressToPositionMap addressToPositionMapThreeHop;
    AddressToPositionMap addressToPositionMapFourHop;


  public:
    PositionTableModified() {}

    // Function to get 1-hop neighbor addresses
    L3AddressVector getOneHopNeighborAddresses() const;
    // Function to get 2-hop neighbor addresses
    L3AddressVector getTwoHopNeighborAddresses() const;
    // Function to get 3-hop neighbor addresses
    L3AddressVector getThreeHopNeighborAddresses() const;
    // Function to get 4-hop neighbor addresses
    L3AddressVector getFourHopNeighborAddresses() const;
    // Retrieves a map of all neighbors with their positions, regardless of hop count
    std::map<L3Address, Coord> getAllNeighborsWithPositions() const;


    // Check if an address is present in the 1-hop neighbors map
    bool hasOneHopNeighborPosition(const L3Address& address) const;
    // Check if an address is present in the 2-hop neighbors map
    bool hasTwoHopNeighborPosition(const L3Address& address) const;
    // Check if an address is present in the 3-hop neighbors map
    bool hasThreeHopNeighborPosition(const L3Address& address) const;
    // Check if an address is present in the 4-hop neighbors map
    bool hasFourHopNeighborPosition(const L3Address& address) const;
    // Get position for a 1-hop neighbor
    Coord getOneHopNeighborPosition(const L3Address& address) const;
    // Get position for a 2-hop neighbor
    Coord getTwoHopNeighborPosition(const L3Address& address) const;
    // Get position for a 3-hop neighbor
    Coord getThreeHopNeighborPosition(const L3Address& address) const;
    // Get position for a 4-hop neighbor
    Coord getFourHopNeighborPosition(const L3Address& address) const;
    // New function declaration
    Coord getNeighborPosition(const L3Address& address) const;
    // Get viaAddress for a 1-hop neighbor
    L3Address getOneHopNeighborViaAddress(const L3Address& address) const;
    // Get viaAddress for a 2-hop neighbor
    L3Address getTwoHopNeighborViaAddress(const L3Address& address) const;
    // Get viaAddress for a 3-hop neighbor
    L3Address getThreeHopNeighborViaAddress(const L3Address& address) const;
    // Get viaAddress for a 4-hop neighbor
    L3Address getFourHopNeighborViaAddress(const L3Address& address) const;
    // Get viaAddress for a k-hop neighbor
    L3Address getViaAddress(const L3Address& address) const;
    // Get all via‐addresses through which a k-hop neighbor is reachable
    std::vector<L3Address> getTwoHopNeighborViaAddresses  (const L3Address& address) const;
    std::vector<L3Address> getThreeHopNeighborViaAddresses(const L3Address& address) const;
    std::vector<L3Address> getFourHopNeighborViaAddresses (const L3Address& address) const;
    // Get the betweeness value for a 1-hop neighbor
    double getOneHopNeighborBetweenness(const L3Address& address) const;
    // Get the betweeness value for a 2-hop neighbor
    double getTwoHopNeighborBetweenness(const L3Address& address) const;
    // Get the betweeness value for a 3-hop neighbor
    double getThreeHopNeighborBetweenness(const L3Address& address) const;
    // Get the betweeness value for a 4-hop neighbor
    double getFourHopNeighborBetweenness(const L3Address& address) const;
    // Get the betweeness value for a k-hop neighbor
    double getNeighborBetweenness(const L3Address& address) const;
    // Retrieves a map of all neighbors with their positions, regardless of hop count
    std::map<L3Address, double> getAllNeighborsWithBetweenness() const;
    // Get the queue length value for a 1-hop neighbor
    int getOneHopNeighborQueueLength(const L3Address& address) const;
    // Get the queue length value for a 2-hop neighbor
    int getTwoHopNeighborQueueLength(const L3Address& address) const;
    // Get the queue length value for a 3-hop neighbor
    int getThreeHopNeighborQueueLength(const L3Address& address) const;
    // Get the queue length value for a 4-hop neighbor
    int getFourHopNeighborQueueLength(const L3Address& address) const;
    // Get the queue length value for a k-hop neighbor
    int getNeighborQueueLength(const L3Address& address) const;
    // Function to get all neighbors with their queue lengths, regardless of hop count
    std::map<L3Address, int> getAllNeighborsWithQueueLength() const;
    // Returns a map of 1-hop neighbors with their queue lengths.
    std::map<L3Address, int> getOneHopNeighborsWithQueueLength() const;
    // Get 2-hop neighbors known from the viaAddress 
    L3AddressVector getTwoHopNeighborsWithViaAddress(const L3Address& viaAddress) const;
    // Get 3-hop neighbors known from the viaAddress 
    L3AddressVector getThreeHopNeighborsWithViaAddress(const L3Address& viaAddress) const;
    // Get 4-hop neighbors known from the viaAddress 
    L3AddressVector getFourHopNeighborsWithViaAddress(const L3Address& viaAddress) const;

    // Set position for a 1-hop neighbor
    void setOneHopNeighborPosition(const L3Address& address, const Coord& coord, const L3Address& viaAddress, double betweenness, int queueLength);
    // Set position for a 2-hop neighbor
    void setTwoHopNeighborPosition(const L3Address& address, const Coord& coord, const L3Address& viaAddress, double betweenness, int queueLength);
    // Set position for a 3-hop neighbor
    void setThreeHopNeighborPosition(const L3Address& address, const Coord& coord, const L3Address& viaAddress, double betweenness, int queueLength);
    // Set position for a 4-hop neighbor
    void setFourHopNeighborPosition(const L3Address& address, const Coord& coord, const L3Address& viaAddress, double betweenness, int queueLength);
    /** 
     * Set position for a k-hop neighbor.
     * For k==1 this behaves exactly like setOneHopNeighborPosition().
     * For k>1 it will append to viaAddresses, update timestamp, coords, etc.
     */
    void setPositionBasedOnHops(const L3Address& address, const Coord& coord, const L3Address& viaAddress, double betweenness, int queueLength, int hopCount);
    // Remove position for a 1-hop neighbor
    void removeOneHopNeighborPosition(const L3Address& address);
    // Remove position for a 2-hop neighbor
    void removeTwoHopNeighborPosition(const L3Address& address);
    // Remove position for a 3-hop neighbor
    void removeThreeHopNeighborPosition(const L3Address& address);
    // Remove position for a 4-hop neighbor
    void removeFourHopNeighborPosition(const L3Address& address);
    // New per-via prune methods:
    void removeViaAddressFromTwoHop(const L3Address& address, const L3Address& via);
    void removeViaAddressFromThreeHop(const L3Address& address, const L3Address& via);
    void removeViaAddressFromFourHop(const L3Address& address, const L3Address& via);
    // Remove old positions for 1-hop neighbors
    void removeOldOneHopNeighborPositions(simtime_t timestamp);
    // Remove old positions for 2-hop neighbors
    void removeOldTwoHopNeighborPositions(simtime_t timestamp);
    // Remove old positions for 3-hop neighbors
    void removeOldThreeHopNeighborPositions(simtime_t timestamp);
    // Remove old positions for 4-hop neighbors
    void removeOldFourHopNeighborPositions(simtime_t timestamp);

    // Clear 1-hop neighbor map
    void clearOneHopMap();
    // Clear 2-hop neighbor map
    void clearTwoHopMap();
    // Clear 3-hop neighbor map
    void clearThreeHopMap();
    // Clear 4-hop neighbor map
    void clearFourHopMap();

    // Get the oldest position from the 1-hop map
    simtime_t getOldestOneHopPosition() const;
    // Get the oldest position from the 2-hop map
    simtime_t getOldestTwoHopPosition() const;
    // Get the oldest position from the 3-hop map
    simtime_t getOldestThreeHopPosition() const;
    // Get the oldest position from the 4-hop map
    simtime_t getOldestFourHopPosition() const;


    friend std::ostream& operator << (std::ostream& o, const PositionTableModified& t);
};

} // namespace inet

#endif // ifndef __INET_POSITIONTABLEMODIFIED_H

