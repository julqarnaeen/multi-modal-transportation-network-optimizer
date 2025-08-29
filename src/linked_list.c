#include "../include/linked_list.h"
#include <time.h>

// Route Implementation
Route* create_route() {
    Route* route = (Route*)malloc(sizeof(Route));
    if (!route) {
        error_exit("Failed to allocate route");
    }
    
    route->head = NULL;
    route->tail = NULL;
    route->count = 0;
    route->total_distance = 0.0;
    route->total_time = 0.0;
    
    return route;
}

void free_route(Route* route) {
    if (!route) {
        return;
    }
    
    RouteNode* current = route->head;
    while (current) {
        RouteNode* temp = current;
        current = current->next;
        free(temp->waypoint.name);
        free(temp);
    }
    
    free(route);
}

void add_waypoint_to_route(Route* route, Waypoint waypoint, double distance_to_next, double time_to_next) {
    if (!route) {
        return;
    }
    
    RouteNode* node = (RouteNode*)malloc(sizeof(RouteNode));
    if (!node) {
        error_exit("Failed to allocate route node");
    }
    
    node->waypoint = waypoint;
    node->waypoint.name = strdup_safe(waypoint.name);
    node->distance_to_next = distance_to_next;
    node->time_to_next = time_to_next;
    node->next = NULL;
    
    if (!route->head) {
        route->head = node;
        route->tail = node;
    } else {
        route->tail->next = node;
        route->tail = node;
    }
    
    route->count++;
    route->total_distance += distance_to_next;
    route->total_time += time_to_next;
}

RouteNode* get_route_node(Route* route, int index) {
    if (!route || index < 0 || index >= route->count) {
        return NULL;
    }
    
    RouteNode* current = route->head;
    for (int i = 0; i < index; i++) {
        if (!current) {
            return NULL;
        }
        current = current->next;
    }
    
    return current;
}

// Network Segment Implementation
NetworkSegment* create_network_segment(int from_id, int to_id, TransportMode mode, 
                                      double distance, double time, double cost, 
                                      double emissions) {
    NetworkSegment* segment = (NetworkSegment*)malloc(sizeof(NetworkSegment));
    if (!segment) {
        error_exit("Failed to allocate network segment");
    }
    
    segment->from_id = from_id;
    segment->to_id = to_id;
    segment->mode = mode;
    segment->distance = distance;
    segment->time = time;
    segment->cost = cost;
    segment->emissions = emissions;
    segment->active = true;
    segment->next = NULL;
    
    return segment;
}

void free_network_segment(NetworkSegment* segment) {
    free(segment);
}

void add_network_segment_to_list(NetworkSegment** head, NetworkSegment* segment) {
    if (!head || !segment) {
        return;
    }
    
    segment->next = *head;
    *head = segment;
}

NetworkSegment* find_network_segment(NetworkSegment* head, int from_id, int to_id) {
    NetworkSegment* current = head;
    
    while (current) {
        if (current->from_id == from_id && current->to_id == to_id) {
            return current;
        }
        current = current->next;
    }
    
    return NULL;
}

// Modification History Implementation
ModificationHistory* create_modification_history() {
    ModificationHistory* history = (ModificationHistory*)malloc(sizeof(ModificationHistory));
    if (!history) {
        error_exit("Failed to allocate modification history");
    }
    
    history->head = NULL;
    history->tail = NULL;
    history->count = 0;
    
    return history;
}

void free_modification_history(ModificationHistory* history) {
    if (!history) {
        return;
    }
    
    HistoryEntry* current = history->head;
    while (current) {
        HistoryEntry* temp = current;
        current = current->next;
        free(temp->description);
        free(temp->timestamp);
        free(temp);
    }
    
    free(history);
}

void add_history_entry(ModificationHistory* history, const char* description) {
    if (!history || !description) {
        return;
    }
    
    HistoryEntry* entry = (HistoryEntry*)malloc(sizeof(HistoryEntry));
    if (!entry) {
        error_exit("Failed to allocate history entry");
    }
    
    entry->description = strdup_safe(description);
    
    // Get current timestamp
    time_t now = time(NULL);
    char timestamp[64];
    strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
    entry->timestamp = strdup_safe(timestamp);
    
    entry->next = NULL;
    
    if (!history->head) {
        history->head = entry;
        history->tail = entry;
    } else {
        history->tail->next = entry;
        history->tail = entry;
    }
    
    history->count++;
}

HistoryEntry* get_history_entry(ModificationHistory* history, int index) {
    if (!history || index < 0 || index >= history->count) {
        return NULL;
    }
    
    HistoryEntry* current = history->head;
    for (int i = 0; i < index; i++) {
        if (!current) {
            return NULL;
        }
        current = current->next;
    }
    
    return current;
}
