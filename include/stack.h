#ifndef STACK_H
#define STACK_H

#include "common.h"
#include "linked_list.h"

// Path exploration stack
typedef struct PathNode {
    int vertex_id;
    struct PathNode* next;
} PathNode;

typedef struct {
    PathNode* top;
    int size;
} PathStack;

// Backtracking stack for route optimization
typedef struct RouteState {
    Route* route;
    double cost;
    struct RouteState* next;
} RouteState;

typedef struct {
    RouteState* top;
    int size;
} BacktrackStack;

// Navigation history entry
typedef struct NavHistoryEntry {
    char* location_name;
    double lat;
    double lon;
    struct NavHistoryEntry* next;
} NavHistoryEntry;

typedef struct {
    NavHistoryEntry* top;
    int size;
} NavigationHistory;

// Function prototypes
PathStack* create_path_stack();
void free_path_stack(PathStack* stack);
void path_stack_push(PathStack* stack, int vertex_id);
int path_stack_pop(PathStack* stack);
int path_stack_peek(PathStack* stack);
bool path_stack_is_empty(PathStack* stack);

BacktrackStack* create_backtrack_stack();
void free_backtrack_stack(BacktrackStack* stack);
void backtrack_stack_push(BacktrackStack* stack, Route* route, double cost);
RouteState* backtrack_stack_pop(BacktrackStack* stack);
RouteState* backtrack_stack_peek(BacktrackStack* stack);
bool backtrack_stack_is_empty(BacktrackStack* stack);

NavigationHistory* create_navigation_history();
void free_navigation_history(NavigationHistory* history);
void navigation_history_push(NavigationHistory* history, const char* location_name, double lat, double lon);
NavHistoryEntry* navigation_history_pop(NavigationHistory* history);
NavHistoryEntry* navigation_history_peek(NavigationHistory* history);
bool navigation_history_is_empty(NavigationHistory* history);

#endif // STACK_H
