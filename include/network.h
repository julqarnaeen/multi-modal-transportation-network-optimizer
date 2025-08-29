#ifndef NETWORK_H
#define NETWORK_H

#include "common.h"
#include "array.h"
#include "linked_list.h"
#include "queue.h"
#include "stack.h"
#include "tree.h"

// Transportation network representation
typedef struct {
    int num_nodes;
    char** node_names;
    double* latitudes;
    double* longitudes;
    
    AdjacencyMatrix* distances;
    NetworkSegment** segments;  // Array of linked lists (adjacency list)
    
    QuadTree* spatial_index;
    NetworkHierarchy* hierarchy;
    ModificationHistory* history;
    
    // For traffic simulation
    TrafficQueue** junction_queues;
} TransportNetwork;

// Path finding result
typedef struct {
    int* path;
    int path_length;
    TransportMode* modes;
    double total_distance;
    double total_time;
    double total_cost;
    double total_emissions;
} PathResult;

// Function prototypes
TransportNetwork* create_transport_network(int num_nodes);
void free_transport_network(TransportNetwork* network);

bool add_node(TransportNetwork* network, int id, const char* name, double lat, double lon);
bool add_connection(TransportNetwork* network, int from_id, int to_id, 
                  TransportMode mode, double distance, double time, 
                  double cost, double emissions);

PathResult* find_shortest_path(TransportNetwork* network, int start_id, int end_id, 
                            OptimizationCriteria criteria);
PathResult* find_multimodal_path(TransportNetwork* network, int start_id, int end_id, 
                               OptimizationCriteria criteria, TransportMode preferred_mode);

void analyze_bottlenecks(TransportNetwork* network, double threshold);
void simulate_traffic_flow(TransportNetwork* network, int num_iterations);
void print_network_statistics(TransportNetwork* network);

bool save_network_to_file(TransportNetwork* network, const char* filename);
TransportNetwork* load_network_from_file(const char* filename);

#endif // NETWORK_H
