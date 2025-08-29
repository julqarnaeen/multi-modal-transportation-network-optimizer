#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "common.h"

// Waypoint for route representation
typedef struct {
    int id;
    char* name;
    double lat;
    double lon;
    TransportMode mode;
} Waypoint;

// Node in a linked list
typedef struct RouteNode {
    Waypoint waypoint;
    double distance_to_next;
    double time_to_next;
    struct RouteNode* next;
} RouteNode;

// Route as a linked list
typedef struct {
    RouteNode* head;
    RouteNode* tail;
    int count;
    double total_distance;
    double total_time;
} Route;

// Network segment
typedef struct NetworkSegment {
    int from_id;
    int to_id;
    TransportMode mode;
    double distance;
    double time;
    double cost;
    double emissions;
    bool active;
    struct NetworkSegment* next;
} NetworkSegment;

// Network modification history entry
typedef struct HistoryEntry {
    char* description;
    char* timestamp;
    struct HistoryEntry* next;
} HistoryEntry;

// History tracker
typedef struct {
    HistoryEntry* head;
    HistoryEntry* tail;
    int count;
} ModificationHistory;

// Function prototypes
Route* create_route();
void free_route(Route* route);
void add_waypoint_to_route(Route* route, Waypoint waypoint, double distance_to_next, double time_to_next);
RouteNode* get_route_node(Route* route, int index);

NetworkSegment* create_network_segment(int from_id, int to_id, TransportMode mode, 
                                      double distance, double time, double cost, 
                                      double emissions);
void free_network_segment(NetworkSegment* segment);
void add_network_segment_to_list(NetworkSegment** head, NetworkSegment* segment);
NetworkSegment* find_network_segment(NetworkSegment* head, int from_id, int to_id);

ModificationHistory* create_modification_history();
void free_modification_history(ModificationHistory* history);
void add_history_entry(ModificationHistory* history, const char* description);
HistoryEntry* get_history_entry(ModificationHistory* history, int index);

#endif // LINKED_LIST_H
