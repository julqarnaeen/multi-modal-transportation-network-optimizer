#include "../include/stack.h"

// Path Stack Implementation
PathStack* create_path_stack() {
    PathStack* stack = (PathStack*)malloc(sizeof(PathStack));
    if (!stack) {
        error_exit("Failed to allocate path stack");
    }
    
    stack->top = NULL;
    stack->size = 0;
    
    return stack;
}

void free_path_stack(PathStack* stack) {
    if (!stack) {
        return;
    }
    
    PathNode* current = stack->top;
    while (current) {
        PathNode* temp = current;
        current = current->next;
        free(temp);
    }
    
    free(stack);
}

void path_stack_push(PathStack* stack, int vertex_id) {
    if (!stack) {
        return;
    }
    
    PathNode* node = (PathNode*)malloc(sizeof(PathNode));
    if (!node) {
        error_exit("Failed to allocate path node");
    }
    
    node->vertex_id = vertex_id;
    node->next = stack->top;
    stack->top = node;
    stack->size++;
}

int path_stack_pop(PathStack* stack) {
    if (!stack || !stack->top) {
        return -1;  // Invalid vertex
    }
    
    PathNode* temp = stack->top;
    int vertex_id = temp->vertex_id;
    stack->top = temp->next;
    free(temp);
    stack->size--;
    
    return vertex_id;
}

int path_stack_peek(PathStack* stack) {
    if (!stack || !stack->top) {
        return -1;  // Invalid vertex
    }
    
    return stack->top->vertex_id;
}

bool path_stack_is_empty(PathStack* stack) {
    return stack == NULL || stack->size == 0;
}

// Backtrack Stack Implementation
BacktrackStack* create_backtrack_stack() {
    BacktrackStack* stack = (BacktrackStack*)malloc(sizeof(BacktrackStack));
    if (!stack) {
        error_exit("Failed to allocate backtrack stack");
    }
    
    stack->top = NULL;
    stack->size = 0;
    
    return stack;
}

void free_backtrack_stack(BacktrackStack* stack) {
    if (!stack) {
        return;
    }
    
    RouteState* current = stack->top;
    while (current) {
        RouteState* temp = current;
        current = current->next;
        free_route(temp->route);
        free(temp);
    }
    
    free(stack);
}

// Helper function to clone a route
static Route* clone_route(Route* original) {
    if (!original) {
        return NULL;
    }
    
    Route* clone = create_route();
    RouteNode* current = original->head;
    
    while (current) {
        add_waypoint_to_route(clone, current->waypoint, current->distance_to_next, current->time_to_next);
        current = current->next;
    }
    
    return clone;
}

void backtrack_stack_push(BacktrackStack* stack, Route* route, double cost) {
    if (!stack || !route) {
        return;
    }
    
    RouteState* state = (RouteState*)malloc(sizeof(RouteState));
    if (!state) {
        error_exit("Failed to allocate route state");
    }
    
    state->route = clone_route(route);
    state->cost = cost;
    state->next = stack->top;
    stack->top = state;
    stack->size++;
}

RouteState* backtrack_stack_pop(BacktrackStack* stack) {
    if (!stack || !stack->top) {
        return NULL;
    }
    
    RouteState* state = stack->top;
    stack->top = state->next;
    state->next = NULL;  // Detach from stack
    stack->size--;
    
    return state;
}

RouteState* backtrack_stack_peek(BacktrackStack* stack) {
    return stack ? stack->top : NULL;
}

bool backtrack_stack_is_empty(BacktrackStack* stack) {
    return stack == NULL || stack->size == 0;
}

// Navigation History Implementation
NavigationHistory* create_navigation_history() {
    NavigationHistory* history = (NavigationHistory*)malloc(sizeof(NavigationHistory));
    if (!history) {
        error_exit("Failed to allocate navigation history");
    }
    
    history->top = NULL;
    history->size = 0;
    
    return history;
}

void free_navigation_history(NavigationHistory* history) {
    if (!history) {
        return;
    }
    
    NavHistoryEntry* current = history->top;
    while (current) {
        NavHistoryEntry* temp = current;
        current = current->next;
        free(temp->location_name);
        free(temp);
    }
    
    free(history);
}

void navigation_history_push(NavigationHistory* history, const char* location_name, double lat, double lon) {
    if (!history || !location_name) {
        return;
    }
    
    NavHistoryEntry* entry = (NavHistoryEntry*)malloc(sizeof(NavHistoryEntry));
    if (!entry) {
        error_exit("Failed to allocate navigation history entry");
    }
    
    entry->location_name = strdup_safe(location_name);
    entry->lat = lat;
    entry->lon = lon;
    entry->next = history->top;
    history->top = entry;
    history->size++;
}

NavHistoryEntry* navigation_history_pop(NavigationHistory* history) {
    if (!history || !history->top) {
        return NULL;
    }
    
    NavHistoryEntry* entry = history->top;
    history->top = entry->next;
    entry->next = NULL;  // Detach from history
    history->size--;
    
    return entry;
}

NavHistoryEntry* navigation_history_peek(NavigationHistory* history) {
    return history ? history->top : NULL;
}

bool navigation_history_is_empty(NavigationHistory* history) {
    return history == NULL || history->size == 0;
}
