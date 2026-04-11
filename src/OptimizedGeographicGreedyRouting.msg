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

import inet.common.INETDefs;
import inet.common.TlvOptions;
import inet.common.geometry.Geometry;
import inet.common.packet.chunk.Chunk;
import inet.networklayer.common.L3Address;

cplusplus {{
#include "OptimizedGeographicGreedyRoutingDefs.h"
}}

namespace inet;

enum GpsrForwardingMode {
    GREEDY_ROUTING = 1; // Default mode
    BACKUP_ROUTING = 2;
};

enum GpsrPlanarizationMode {
    GPSR_NO_PLANARIZATION = 0;
    GPSR_GG_PLANARIZATION = 1;
    GPSR_RNG_PLANARIZATION = 2;
};

//
// The GPSR beacon packet is sent periodically by all GPSR routers to notify
// the neighbors about the router's address and position.
//

cplusplus {{
    #include <vector>
    typedef std::vector<L3Address> L3AddressVector;
    typedef std::vector<Coord> CoordVector;
    typedef std::vector<double> DoubleVector;  // Define DoubleVector for betweenness values
    typedef std::vector<int> IntegerVector;    // Define IntegerVector for queue lengths
}}

class L3AddressVector {
    @existingClass; // This tells OMNeT++ to treat this as a predefined C++ class
}

class CoordVector {
    @existingClass; // This tells OMNeT++ to treat this as a predefined C++ class
}

class DoubleVector {
    @existingClass; // This tells OMNeT++ that DoubleVector is a predefined C++ class
}

class IntegerVector {
    @existingClass; // This tells OMNeT++ that IntegerVector is a predefined C++ class
}

class OptimizedGeographicGreedyRoutingBeacon extends FieldsChunk {
    L3Address address;  // Node's own L3Address
    Coord position;     // Node's own position
    double betweenness;  // Betweenness centrality of the node itself
    int queueLength;  // Queue length of the node itself

    // One-hop data
    L3AddressVector oneHopNeighborAddresses;  // Vector of L3Addresses
    CoordVector oneHopNeighborPositions;      // Vector of Coords
    DoubleVector oneHopNeighborBetweennesses; // Vector of betweenness values for one-hop neighbors
    IntegerVector oneHopNeighborQueueLengths; // Vector of queue lengths for one-hop neighbors

    // Two-hop data
    L3AddressVector twoHopNeighborAddresses;  // Vector of L3Addresses
    CoordVector twoHopNeighborPositions;      // Vector of Coords
    DoubleVector twoHopNeighborBetweennesses; // Vector of betweenness values for two-hop neighbors
    IntegerVector twoHopNeighborQueueLengths; // Vector of queue lengths for two-hop neighbors

    // Three-hop data
    L3AddressVector threeHopNeighborAddresses;  // Vector of L3Addresses
    CoordVector threeHopNeighborPositions;      // Vector of Coords
    DoubleVector threeHopNeighborBetweennesses; // Vector of betweenness values for three-hop neighbors
    IntegerVector threeHopNeighborQueueLengths; // Vector of queue lengths for three-hop neighbors
}

//
// The GPSROption is used to add extra routing information for network datagrams.
//
// For more information, see the GPSR paper
// http://www.eecs.harvard.edu/~htk/publication/2000-mobi-karp-kung.pdf
//
class OptimizedGeographicGreedyRoutingOption extends TlvOptionBase {
    GpsrForwardingMode routingMode;
    Coord destinationPosition;               // D
    L3Address senderAddress; // Address of the previous node in the path

    // Backup routing specific fields
    Coord backupStartPosition;               // Position at the start of backup routing
    L3Address backupStartAddress;            // Address of the node at the start of backup routing
    double backupStartExpectedAdvance;            // Address of the node at the start of backup routing
}

