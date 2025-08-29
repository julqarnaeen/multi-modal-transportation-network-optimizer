#include "../include/network.h"
#include <math.h>

// Network Creation and Management
TransportNetwork* create_transport_network(int num_nodes) {
    TransportNetwork* network = (TransportNetwork*)malloc(sizeof(TransportNetwork));
    if (!network) {
        error_exit("Failed to allocate transport network");
    }
    
    network->num_nodes = num_nodes;
    
    // Allocate node information arrays
    network->node_names = (char**)malloc(num_nodes * sizeof(char*));
    network->latitudes = (double*)malloc(num_nodes * sizeof(double));
    network->longitudes = (double*)malloc(num_nodes * sizeof(double));
    
    if (!network->node_names || !network->latitudes || !network->longitudes) {
        if (network->node_names) free(network->node_names);
        if (network->latitudes) free(network->latitudes);
        if (network->longitudes) free(network->longitudes);
        free(network);
        error_exit("Failed to allocate network node data");
    }
    
    // Initialize node information
    for (int i = 0; i < num_nodes; i++) {
        network->node_names[i] = NULL;
        network->latitudes[i] = 0.0;
        network->longitudes[i] = 0.0;
    }
    
    // Create adjacency matrix
    network->distances = create_adjacency_matrix(num_nodes);
    
    // Create adjacency lists (segments)
    network->segments = (NetworkSegment**)malloc(num_nodes * sizeof(NetworkSegment*));
    if (!network->segments) {
        free(network->node_names);
        free(network->latitudes);
        free(network->longitudes);
        free_adjacency_matrix(network->distances);
        free(network);
        error_exit("Failed to allocate network segments");
    }
    
    for (int i = 0; i < num_nodes; i++) {
        network->segments[i] = NULL;
    }
    
    // Initialize spatial index with a default covering area
    network->spatial_index = create_quadtree(-180.0, -90.0, 180.0, 90.0);
    
    // Create network hierarchy
    network->hierarchy = create_network_hierarchy("Transportation Network");
    
    // Create modification history
    network->history = create_modification_history();
    
    // Create junction queues for traffic simulation
    network->junction_queues = (TrafficQueue**)malloc(num_nodes * sizeof(TrafficQueue*));
    if (!network->junction_queues) {
        free(network->node_names);
        free(network->latitudes);
        free(network->longitudes);
        free_adjacency_matrix(network->distances);
        free(network->segments);
        free_quadtree(network->spatial_index);
        free_network_hierarchy(network->hierarchy);
        free_modification_history(network->history);
        free(network);
        error_exit("Failed to allocate junction queues");
    }
    
    for (int i = 0; i < num_nodes; i++) {
        network->junction_queues[i] = create_traffic_queue();
    }
    
    // Add initial history entry
    add_history_entry(network->history, "Network created");
    
    return network;
}

void free_transport_network(TransportNetwork* network) {
    if (!network) {
        return;
    }
    
    // Free node information arrays
    if (network->node_names) {
        for (int i = 0; i < network->num_nodes; i++) {
            if (network->node_names[i]) {
                free(network->node_names[i]);
            }
        }
        free(network->node_names);
    }
    
    if (network->latitudes) {
        free(network->latitudes);
    }
    
    if (network->longitudes) {
        free(network->longitudes);
    }
    
    // Free adjacency matrix
    if (network->distances) {
        free_adjacency_matrix(network->distances);
    }
    
    // Free adjacency lists
    if (network->segments) {
        for (int i = 0; i < network->num_nodes; i++) {
            NetworkSegment* current = network->segments[i];
            while (current) {
                NetworkSegment* temp = current;
                current = current->next;
                free_network_segment(temp);
            }
        }
        free(network->segments);
    }
    
    // Free spatial index
    if (network->spatial_index) {
        free_quadtree(network->spatial_index);
    }
    
    // Free network hierarchy
    if (network->hierarchy) {
        free_network_hierarchy(network->hierarchy);
    }
    
    // Free modification history
    if (network->history) {
        free_modification_history(network->history);
    }
    
    // Free junction queues
    if (network->junction_queues) {
        for (int i = 0; i < network->num_nodes; i++) {
            free_traffic_queue(network->junction_queues[i]);
        }
        free(network->junction_queues);
    }
    
    free(network);
}

bool add_node(TransportNetwork* network, int id, const char* name, double lat, double lon) {
    if (!network || !name || id < 0 || id >= network->num_nodes || network->node_names[id] != NULL) {
        return false;
    }
    
    network->node_names[id] = strdup_safe(name);
    network->latitudes[id] = lat;
    network->longitudes[id] = lon;
    
    // Add to spatial index
    quadtree_insert(network->spatial_index, id, lon, lat);
    
    // Add to hierarchy (under root)
    hierarchy_insert(network->hierarchy, network->hierarchy->root, id, name, ROAD);
    
    // Add history entry
    char history_msg[256];
    snprintf(history_msg, sizeof(history_msg), "Added node %d: %s at (%f, %f)", id, name, lat, lon);
    add_history_entry(network->history, history_msg);
    
    return true;
}

bool add_connection(TransportNetwork* network, int from_id, int to_id, 
                  TransportMode mode, double distance, double time, 
                  double cost, double emissions) {
    if (!network || from_id < 0 || to_id < 0 || 
        from_id >= network->num_nodes || to_id >= network->num_nodes) {
        return false;
    }
    
    // Update adjacency matrix for distance
    set_edge(network->distances, from_id, to_id, distance, mode);
    
    // Create and add network segment
    NetworkSegment* segment = create_network_segment(from_id, to_id, mode, distance, time, cost, emissions);
    add_network_segment_to_list(&(network->segments[from_id]), segment);
    
    // Add history entry
    char history_msg[256];
    char* mode_str;
    switch (mode) {
        case ROAD: mode_str = "ROAD"; break;
        case RAIL: mode_str = "RAIL"; break;
        case WATERWAY: mode_str = "WATERWAY"; break;
        case AIR: mode_str = "AIR"; break;
        default: mode_str = "UNKNOWN"; break;
    }
    
    snprintf(history_msg, sizeof(history_msg), 
             "Added %s connection from %d to %d: dist=%f, time=%f, cost=%f",
             mode_str, from_id, to_id, distance, time, cost);
    add_history_entry(network->history, history_msg);
    
    return true;
}

// Dijkstra's algorithm for shortest path
PathResult* find_shortest_path(TransportNetwork* network, int start_id, int end_id, 
                            OptimizationCriteria criteria) {
    if (!network || start_id < 0 || end_id < 0 || 
        start_id >= network->num_nodes || end_id >= network->num_nodes) {
        return NULL;
    }
    
    // Create arrays for Dijkstra's algorithm
    double* distances = (double*)malloc(network->num_nodes * sizeof(double));
    int* previous = (int*)malloc(network->num_nodes * sizeof(int));
    TransportMode* modes = (TransportMode*)malloc(network->num_nodes * sizeof(TransportMode));
    bool* visited = (bool*)malloc(network->num_nodes * sizeof(bool));
    
    if (!distances || !previous || !modes || !visited) {
        if (distances) free(distances);
        if (previous) free(previous);
        if (modes) free(modes);
        if (visited) free(visited);
        return NULL;
    }
    
    // Initialize arrays
    for (int i = 0; i < network->num_nodes; i++) {
        distances[i] = (i == start_id) ? 0 : DBL_MAX;
        previous[i] = -1;
        modes[i] = ROAD;
        visited[i] = false;
    }
    
    // Dijkstra's algorithm
    for (int count = 0; count < network->num_nodes; count++) {
        // Find vertex with minimum distance
        int u = -1;
        double min_dist = DBL_MAX;
        
        for (int v = 0; v < network->num_nodes; v++) {
            if (!visited[v] && distances[v] < min_dist) {
                min_dist = distances[v];
                u = v;
            }
        }
        
        if (u == -1 || u == end_id) {
            break;  // All remaining vertices are inaccessible or we've reached the destination
        }
        
        visited[u] = true;
        
        // Update distances to adjacent vertices
        NetworkSegment* segment = network->segments[u];
        while (segment) {
            int v = segment->to_id;
            double weight = 0.0;
            
            // Use appropriate weight based on criteria
            switch (criteria) {
                case DISTANCE:
                    weight = segment->distance;
                    break;
                case TIME:
                    weight = segment->time;
                    break;
                case COST:
                    weight = segment->cost;
                    break;
                case EMISSIONS:
                    weight = segment->emissions;
                    break;
            }
            
            if (!visited[v] && distances[u] != DBL_MAX && 
                distances[u] + weight < distances[v]) {
                distances[v] = distances[u] + weight;
                previous[v] = u;
                modes[v] = segment->mode;
            }
            
            segment = segment->next;
        }
    }
    
    // Construct path if end_id is reachable
    if (distances[end_id] == DBL_MAX) {
        free(distances);
        free(previous);
        free(modes);
        free(visited);
        return NULL;  // No path found
    }
    
    // Count path length
    int path_length = 1;  // Start with end_id
    int current = end_id;
    
    while (previous[current] != -1) {
        path_length++;
        current = previous[current];
    }
    
    // Allocate path result
    PathResult* result = (PathResult*)malloc(sizeof(PathResult));
    if (!result) {
        free(distances);
        free(previous);
        free(modes);
        free(visited);
        return NULL;
    }
    
    result->path = (int*)malloc(path_length * sizeof(int));
    result->modes = (TransportMode*)malloc(path_length * sizeof(TransportMode));
    
    if (!result->path || !result->modes) {
        if (result->path) free(result->path);
        if (result->modes) free(result->modes);
        free(result);
        free(distances);
        free(previous);
        free(modes);
        free(visited);
        return NULL;
    }
    
    // Fill path in reverse order
    current = end_id;
    for (int i = path_length - 1; i >= 0; i--) {
        result->path[i] = current;
        result->modes[i] = modes[current];
        current = previous[current];
    }
    
    result->path_length = path_length;
    result->total_distance = 0.0;
    result->total_time = 0.0;
    result->total_cost = 0.0;
    result->total_emissions = 0.0;
    
    // Calculate totals
    for (int i = 0; i < path_length - 1; i++) {
        int from = result->path[i];
        int to = result->path[i + 1];
        NetworkSegment* segment = find_network_segment(network->segments[from], from, to);
        
        if (segment) {
            result->total_distance += segment->distance;
            result->total_time += segment->time;
            result->total_cost += segment->cost;
            result->total_emissions += segment->emissions;
        }
    }
    
    free(distances);
    free(previous);
    free(modes);
    free(visited);
    
    return result;
}

// Helper function to check if a mode is allowed in multi-modal path
static bool is_mode_allowed(TransportMode current_mode, TransportMode preferred_mode) {
    return preferred_mode == current_mode || preferred_mode == ROAD;
}

PathResult* find_multimodal_path(TransportNetwork* network, int start_id, int end_id, 
                               OptimizationCriteria criteria, TransportMode preferred_mode) {
    if (!network || start_id < 0 || end_id < 0 || 
        start_id >= network->num_nodes || end_id >= network->num_nodes) {
        return NULL;
    }
    
    // Create arrays for modified Dijkstra's algorithm
    double* distances = (double*)malloc(network->num_nodes * sizeof(double));
    int* previous = (int*)malloc(network->num_nodes * sizeof(int));
    TransportMode* modes = (TransportMode*)malloc(network->num_nodes * sizeof(TransportMode));
    bool* visited = (bool*)malloc(network->num_nodes * sizeof(bool));
    
    if (!distances || !previous || !modes || !visited) {
        if (distances) free(distances);
        if (previous) free(previous);
        if (modes) free(modes);
        if (visited) free(visited);
        return NULL;
    }
    
    // Initialize arrays
    for (int i = 0; i < network->num_nodes; i++) {
        distances[i] = (i == start_id) ? 0 : DBL_MAX;
        previous[i] = -1;
        modes[i] = ROAD;
        visited[i] = false;
    }
    
    // Modified Dijkstra's algorithm for multi-modal path
    for (int count = 0; count < network->num_nodes; count++) {
        // Find vertex with minimum distance
        int u = -1;
        double min_dist = DBL_MAX;
        
        for (int v = 0; v < network->num_nodes; v++) {
            if (!visited[v] && distances[v] < min_dist) {
                min_dist = distances[v];
                u = v;
            }
        }
        
        if (u == -1 || u == end_id) {
            break;  // All remaining vertices are inaccessible or we've reached the destination
        }
        
        visited[u] = true;
        
        // Update distances to adjacent vertices
        NetworkSegment* segment = network->segments[u];
        while (segment) {
            int v = segment->to_id;
            
            // Check if this mode of transport is allowed
            if (is_mode_allowed(segment->mode, preferred_mode)) {
                double weight = 0.0;
                
                // Use appropriate weight based on criteria
                switch (criteria) {
                    case DISTANCE:
                        weight = segment->distance;
                        break;
                    case TIME:
                        weight = segment->time;
                        break;
                    case COST:
                        weight = segment->cost;
                        break;
                    case EMISSIONS:
                        weight = segment->emissions;
                        break;
                }
                
                // Add mode switching penalty if changing modes
                if (u != start_id && modes[u] != segment->mode) {
                    weight += 10.0;  // Arbitrary penalty for switching modes
                }
                
                if (!visited[v] && distances[u] != DBL_MAX && 
                    distances[u] + weight < distances[v]) {
                    distances[v] = distances[u] + weight;
                    previous[v] = u;
                    modes[v] = segment->mode;
                }
            }
            
            segment = segment->next;
        }
    }
    
    // Construct path if end_id is reachable
    if (distances[end_id] == DBL_MAX) {
        free(distances);
        free(previous);
        free(modes);
        free(visited);
        return NULL;  // No path found
    }
    
    // Count path length
    int path_length = 1;  // Start with end_id
    int current = end_id;
    
    while (previous[current] != -1) {
        path_length++;
        current = previous[current];
    }
    
    // Allocate path result
    PathResult* result = (PathResult*)malloc(sizeof(PathResult));
    if (!result) {
        free(distances);
        free(previous);
        free(modes);
        free(visited);
        return NULL;
    }
    
    result->path = (int*)malloc(path_length * sizeof(int));
    result->modes = (TransportMode*)malloc(path_length * sizeof(TransportMode));
    
    if (!result->path || !result->modes) {
        if (result->path) free(result->path);
        if (result->modes) free(result->modes);
        free(result);
        free(distances);
        free(previous);
        free(modes);
        free(visited);
        return NULL;
    }
    
    // Fill path in reverse order
    current = end_id;
    for (int i = path_length - 1; i >= 0; i--) {
        result->path[i] = current;
        result->modes[i] = modes[current];
        current = previous[current];
    }
    
    result->path_length = path_length;
    result->total_distance = 0.0;
    result->total_time = 0.0;
    result->total_cost = 0.0;
    result->total_emissions = 0.0;
    
    // Calculate totals
    for (int i = 0; i < path_length - 1; i++) {
        int from = result->path[i];
        int to = result->path[i + 1];
        NetworkSegment* segment = find_network_segment(network->segments[from], from, to);
        
        if (segment) {
            result->total_distance += segment->distance;
            result->total_time += segment->time;
            result->total_cost += segment->cost;
            result->total_emissions += segment->emissions;
        }
    }
    
    free(distances);
    free(previous);
    free(modes);
    free(visited);
    
    return result;
}

void analyze_bottlenecks(TransportNetwork* network, double threshold) {
    if (!network) {
        return;
    }
    
    printf("Analyzing network bottlenecks (threshold: %.2f):\n", threshold);
    
    for (int i = 0; i < network->num_nodes; i++) {
        // Count outgoing connections
        int connection_count = 0;
        double total_time = 0.0;
        
        NetworkSegment* segment = network->segments[i];
        while (segment) {
            connection_count++;
            total_time += segment->time;
            segment = segment->next;
        }
        
        // Calculate average time
        double avg_time = connection_count > 0 ? total_time / connection_count : 0.0;
        
        // Check if this is a bottleneck
        if (connection_count > 0 && avg_time > threshold) {
            printf("Bottleneck detected at node %d (%s): %d connections, avg time: %.2f\n",
                   i, network->node_names[i], connection_count, avg_time);
        }
    }
}

void simulate_traffic_flow(TransportNetwork* network, int num_iterations) {
    if (!network) {
        return;
    }
    
    printf("Simulating traffic flow for %d iterations:\n", num_iterations);
    
    // Reset all junction queues
    for (int i = 0; i < network->num_nodes; i++) {
        TrafficQueue* queue = network->junction_queues[i];
        while (!traffic_queue_is_empty(queue)) {
            VehicleNode* vehicle = traffic_dequeue(queue);
            free(vehicle);
        }
    }
    
    // Generate some random traffic
    for (int i = 0; i < network->num_nodes; i++) {
        int num_vehicles = rand() % 10;  // 0-9 vehicles per junction
        for (int v = 0; v < num_vehicles; v++) {
            traffic_enqueue(network->junction_queues[i], v, 0.0);
        }
    }
    
    // Run simulation iterations
    for (int iter = 0; iter < num_iterations; iter++) {
        printf("Iteration %d:\n", iter);
        
        // Process traffic at each junction
        for (int i = 0; i < network->num_nodes; i++) {
            TrafficQueue* queue = network->junction_queues[i];
            
            // Update statistics
            update_traffic_statistics(queue, iter);
            
            // Process some vehicles (dequeue them)
            int vehicles_to_process = rand() % 3;  // 0-2 vehicles per iteration
            for (int v = 0; v < vehicles_to_process && !traffic_queue_is_empty(queue); v++) {
                VehicleNode* vehicle = traffic_dequeue(queue);
                
                // Find a random outgoing connection
                NetworkSegment* segment = network->segments[i];
                int num_outgoing = 0;
                NetworkSegment* chosen_segment = NULL;
                
                // Count outgoing connections
                while (segment) {
                    num_outgoing++;
                    segment = segment->next;
                }
                
                // Choose a random outgoing connection
                if (num_outgoing > 0) {
                    int chosen_idx = rand() % num_outgoing;
                    segment = network->segments[i];
                    
                    for (int j = 0; j < chosen_idx; j++) {
                        segment = segment->next;
                    }
                    
                    chosen_segment = segment;
                    
                    // Move vehicle to the next junction
                    if (chosen_segment) {
                        int next_junction = chosen_segment->to_id;
                        traffic_enqueue(network->junction_queues[next_junction], 
                                       vehicle->vehicle_id, iter + 1.0);
                    }
                }
                
                free(vehicle);
            }
            
            // Print statistics
            printf("  Junction %d (%s): %d vehicles, avg wait: %.2f\n",
                   i, network->node_names[i], 
                   queue->size, queue->junction_data.avg_wait_time);
        }
    }
}

void print_network_statistics(TransportNetwork* network) {
    if (!network) {
        return;
    }
    
    printf("\nNetwork Statistics:\n");
    printf("Number of nodes: %d\n", network->num_nodes);
    
    // Count connections by mode
    int total_connections = 0;
    int road_connections = 0;
    int rail_connections = 0;
    int waterway_connections = 0;
    int air_connections = 0;
    
    for (int i = 0; i < network->num_nodes; i++) {
        NetworkSegment* segment = network->segments[i];
        while (segment) {
            total_connections++;
            
            switch (segment->mode) {
                case ROAD: road_connections++; break;
                case RAIL: rail_connections++; break;
                case WATERWAY: waterway_connections++; break;
                case AIR: air_connections++; break;
            }
            
            segment = segment->next;
        }
    }
    
    printf("Total connections: %d\n", total_connections);
    printf("  Road connections: %d\n", road_connections);
    printf("  Rail connections: %d\n", rail_connections);
    printf("  Waterway connections: %d\n", waterway_connections);
    printf("  Air connections: %d\n", air_connections);
    
    // Print modification history
    printf("\nModification History:\n");
    for (int i = 0; i < network->history->count; i++) {
        HistoryEntry* entry = get_history_entry(network->history, i);
        if (entry) {
            printf("%s: %s\n", entry->timestamp, entry->description);
        }
    }
}

bool save_network_to_file(TransportNetwork* network, const char* filename) {
    if (!network || !filename) {
        return false;
    }
    
    FILE* file = fopen(filename, "w");
    if (!file) {
        return false;
    }
    
    // Write number of nodes
    fprintf(file, "%d\n", network->num_nodes);
    
    // Write node information
    for (int i = 0; i < network->num_nodes; i++) {
        fprintf(file, "%d,%s,%.6f,%.6f\n", i, 
                network->node_names[i] ? network->node_names[i] : "Unknown",
                network->latitudes[i], network->longitudes[i]);
    }
    
    // Write connections
    for (int i = 0; i < network->num_nodes; i++) {
        NetworkSegment* segment = network->segments[i];
        while (segment) {
            fprintf(file, "C,%d,%d,%d,%.6f,%.6f,%.6f,%.6f\n",
                   segment->from_id, segment->to_id, segment->mode,
                   segment->distance, segment->time, segment->cost, segment->emissions);
            segment = segment->next;
        }
    }
    
    fclose(file);
    
    // Add history entry
    char history_msg[256];
    snprintf(history_msg, sizeof(history_msg), "Network saved to %s", filename);
    add_history_entry(network->history, history_msg);
    
    return true;
}

TransportNetwork* load_network_from_file(const char* filename) {
    if (!filename) {
        return NULL;
    }
    
    FILE* file = fopen(filename, "r");
    if (!file) {
        return NULL;
    }
    
    // Read number of nodes
    int num_nodes;
    if (fscanf(file, "%d\n", &num_nodes) != 1 || num_nodes <= 0) {
        fclose(file);
        return NULL;
    }
    
    // Create network
    TransportNetwork* network = create_transport_network(num_nodes);
    if (!network) {
        fclose(file);
        return NULL;
    }
    
    // Read node information
    char line[512];
    char name[256];
    
    for (int i = 0; i < num_nodes; i++) {
        if (!fgets(line, sizeof(line), file)) {
            free_transport_network(network);
            fclose(file);
            return NULL;
        }
        
        int id;
        double lat, lon;
        
        if (sscanf(line, "%d,%255[^,],%lf,%lf", &id, name, &lat, &lon) != 4) {
            free_transport_network(network);
            fclose(file);
            return NULL;
        }
        
        add_node(network, id, name, lat, lon);
    }
    
    // Read connections
    while (fgets(line, sizeof(line), file)) {
        char type;
        int from_id, to_id, mode;
        double distance, time, cost, emissions;
        
        if (sscanf(line, "%c,%d,%d,%d,%lf,%lf,%lf,%lf", 
                  &type, &from_id, &to_id, &mode, 
                  &distance, &time, &cost, &emissions) != 8) {
            continue;
        }
        
        if (type == 'C') {
            add_connection(network, from_id, to_id, (TransportMode)mode, 
                          distance, time, cost, emissions);
        }
    }
    
    fclose(file);
    
    // Add history entry
    char history_msg[256];
    snprintf(history_msg, sizeof(history_msg), "Network loaded from %s", filename);
    add_history_entry(network->history, history_msg);
    
    return network;
}
