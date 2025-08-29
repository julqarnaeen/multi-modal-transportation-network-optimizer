#include "../include/cli.h"
#include "../include/common.h"
#include "../include/network.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Display help information about available commands
void display_help() {
    printf("\nAvailable Commands:\n");
    printf("=================\n");
    printf("help                                     - Display this help information\n");
    printf("add_node <id> <name> <latitude> <longitude>  - Add a new node to the network\n");
    printf("add_connection <from> <to> <mode> <distance> <time> <cost> <emissions> - Add a connection\n");
    printf("find_path <start> <end> <criteria>      - Find shortest path between nodes\n");
    printf("analyze                                 - Analyze network statistics\n");
    printf("simulate <iterations>                   - Simulate traffic flow\n");
    printf("save <filename>                         - Save network to file\n");
    printf("load <filename>                         - Load network from file\n");
    printf("exit                                    - Exit the program\n");
    printf("\nTransport Modes:\n");
    printf("  0 - ROAD\n");
    printf("  1 - RAIL\n");
    printf("  2 - WATERWAY\n");
    printf("  3 - AIR\n");
    printf("\nOptimization Criteria:\n");
    printf("  0 - DISTANCE\n");
    printf("  1 - TIME\n");
    printf("  2 - COST\n");
    printf("  3 - EMISSIONS\n");
}

// Main CLI loop
void run_cli(TransportNetwork* network) {
    char command[256];
    
    printf("\nEnter commands ('help' for assistance, 'exit' to quit):\n");
    
    while (true) {
        printf("\n> ");
        if (fgets(command, sizeof(command), stdin) == NULL) {
            break;
        }
        
        // Remove trailing newline
        size_t len = strlen(command);
        if (len > 0 && command[len-1] == '\n') {
            command[len-1] = '\0';
        }
        
        // Exit command
        if (strcmp(command, "exit") == 0) {
            printf("Exiting program...\n");
            break;
        }
        
        // Process the command
        if (!process_command(network, command)) {
            printf("Error processing command. Type 'help' for available commands.\n");
        }
    }
}

// Process a command string
bool process_command(TransportNetwork* network, const char* command) {
    char cmd_copy[256];
    strncpy(cmd_copy, command, sizeof(cmd_copy) - 1);
    cmd_copy[sizeof(cmd_copy) - 1] = '\0';
    
    // Split the command and arguments
    char* cmd = strtok(cmd_copy, " ");
    if (!cmd) {
        return false;
    }
    
    char* args = strtok(NULL, "");
    
    // Handle different commands
    if (strcmp(cmd, "help") == 0) {
        display_help();
        return true;
    }
    else if (strcmp(cmd, "add_node") == 0) {
        return handle_add_node(network, args);
    }
    else if (strcmp(cmd, "add_connection") == 0) {
        return handle_add_connection(network, args);
    }
    else if (strcmp(cmd, "find_path") == 0) {
        return handle_find_path(network, args);
    }
    else if (strcmp(cmd, "analyze") == 0) {
        return handle_analyze_network(network, args);
    }
    else if (strcmp(cmd, "simulate") == 0) {
        return handle_simulate_traffic(network, args);
    }
    else if (strcmp(cmd, "save") == 0) {
        return handle_save_network(network, args);
    }
    else if (strcmp(cmd, "load") == 0) {
        return handle_load_network(&network, args);
    }
    
    // Invalid command
    return false;
}

// Handle add_node command
bool handle_add_node(TransportNetwork* network, char* args) {
    if (!network || !args) {
        printf("Missing arguments for add_node command.\n");
        return false;
    }
    
    int id;
    char name[128];
    double lat, lon;
    
    // Make a copy of args to avoid modifying the original
    char args_copy[256];
    strncpy(args_copy, args, sizeof(args_copy) - 1);
    args_copy[sizeof(args_copy) - 1] = '\0';
    
    // Parse the ID first
    char* id_str = strtok(args_copy, " ");
    if (!id_str) {
        printf("Error: Missing node ID.\n");
        return false;
    }
    
    id = atoi(id_str);
    
    // Parse the rest of the arguments
    char* remaining = strtok(NULL, "");
    if (!remaining) {
        printf("Error: Missing node name, latitude, and longitude.\n");
        return false;
    }
    
    // Debugging: Print the remaining arguments
    printf("Debug - Remaining arguments: '%s'\n", remaining);
    
    // Check for quoted name
    if (remaining[0] == '"') {
        char* name_start = remaining + 1;
        char* name_end = strchr(name_start, '"');
        
        if (!name_end) {
            printf("Error: Missing closing quote for node name.\n");
            return false;
        }
        
        // Extract the name
        size_t name_len = name_end - name_start;
        if (name_len >= sizeof(name)) {
            name_len = sizeof(name) - 1;
        }
        strncpy(name, name_start, name_len);
        name[name_len] = '\0';
        
        // Parse latitude and longitude from text after the closing quote
        char* coords = name_end + 1;
        while (*coords && isspace(*coords)) {
            coords++;
        }
        
        // Debugging: Print the coordinates string
        printf("Debug - Coordinates string: '%s'\n", coords);
        
        if (sscanf(coords, "%lf %lf", &lat, &lon) != 2) {
            printf("Error: Invalid or missing latitude/longitude values.\n");
            return false;
        }
    } else {
        // Try to parse as separate arguments (no quoted name)
        if (sscanf(remaining, "%127s %lf %lf", name, &lat, &lon) != 3) {
            printf("Error: Invalid arguments format.\n");
            printf("Usage: add_node <id> <name or \"name with spaces\"> <latitude> <longitude>\n");
            return false;
        }
    }
      // Check if we need to resize the network
    if (id >= network->num_nodes) {
        printf("Resizing network to accommodate new node ID %d...\n", id);
        
        // Allocate new arrays with increased size
        int new_size = id + 1;
        char** new_names = (char**)realloc(network->node_names, new_size * sizeof(char*));
        double* new_lats = (double*)realloc(network->latitudes, new_size * sizeof(double));
        double* new_lons = (double*)realloc(network->longitudes, new_size * sizeof(double));
        
        if (!new_names || !new_lats || !new_lons) {
            printf("Error: Failed to resize network.\n");
            return false;
        }
        
        // Initialize new elements
        for (int i = network->num_nodes; i < new_size; i++) {
            new_names[i] = NULL;
            new_lats[i] = 0.0;
            new_lons[i] = 0.0;
        }
        
        // Update network
        network->node_names = new_names;
        network->latitudes = new_lats;
        network->longitudes = new_lons;
        
        // Resize adjacency matrix
        // Note: This is simplistic - in a real app, we'd need to preserve existing connections
        free_adjacency_matrix(network->distances);
        network->distances = create_adjacency_matrix(new_size);
        
        // Resize segments array
        NetworkSegment** new_segments = (NetworkSegment**)realloc(
            network->segments, new_size * sizeof(NetworkSegment*));
        if (!new_segments) {
            printf("Error: Failed to resize network segments.\n");
            return false;
        }
        
        // Initialize new segments
        for (int i = network->num_nodes; i < new_size; i++) {
            new_segments[i] = NULL;
        }
        network->segments = new_segments;
          // Resize junction queues
        TrafficQueue** new_queues = (TrafficQueue**)realloc(
            network->junction_queues, new_size * sizeof(TrafficQueue*));
        if (!new_queues) {
            printf("Error: Failed to resize junction queues.\n");
            return false;
        }
        
        // Initialize new queues
        for (int i = network->num_nodes; i < new_size; i++) {
            new_queues[i] = create_traffic_queue();
        }
        network->junction_queues = new_queues;
        
        // Update network size
        int old_size = network->num_nodes;
        network->num_nodes = new_size;
        
        // Add modification history entry
        char history_msg[256];
        snprintf(history_msg, sizeof(history_msg), "Network resized from %d to %d nodes", 
                old_size, new_size);
        add_history_entry(network->history, history_msg);
    }
    
    // Add the node to the network
    if (add_node(network, id, name, lat, lon)) {
        printf("Node added: ID=%d, Name='%s', Location=(%f, %f)\n", 
               id, name, lat, lon);
        return true;
    } else {
        printf("Failed to add node. Check if ID is valid and not already used.\n");
        return false;
    }
}

// Handle add_connection command
bool handle_add_connection(TransportNetwork* network, char* args) {
    if (!network || !args) {
        return false;
    }
    
    int from_id, to_id;
    int mode_int;
    double distance, time, cost, emissions;
    
    // Parse arguments
    if (sscanf(args, "%d %d %d %lf %lf %lf %lf", 
               &from_id, &to_id, &mode_int, 
               &distance, &time, &cost, &emissions) != 7) {
        printf("Error: Invalid arguments for add_connection.\n");
        printf("Usage: add_connection <from> <to> <mode> <distance> <time> <cost> <emissions>\n");
        return false;
    }
    
    // Validate mode
    if (mode_int < ROAD || mode_int > AIR) {
        printf("Error: Invalid transport mode. Must be between 0 (ROAD) and 3 (AIR).\n");
        return false;
    }
    
    TransportMode mode = (TransportMode)mode_int;
    
    // Add the connection
    if (add_connection(network, from_id, to_id, mode, distance, time, cost, emissions)) {
        const char* mode_names[] = {"ROAD", "RAIL", "WATERWAY", "AIR"};
        printf("Connection added: From=%d, To=%d, Mode=%s, Distance=%.2f, Time=%.2f, Cost=%.2f, Emissions=%.2f\n",
               from_id, to_id, mode_names[mode], distance, time, cost, emissions);
        return true;
    } else {
        printf("Failed to add connection. Check if node IDs are valid.\n");
        return false;
    }
}

// Handle find_path command
bool handle_find_path(TransportNetwork* network, char* args) {
    if (!network || !args) {
        return false;
    }
    
    int start_id, end_id, criteria_int;
    
    // Parse arguments
    if (sscanf(args, "%d %d %d", &start_id, &end_id, &criteria_int) != 3) {
        printf("Error: Invalid arguments for find_path.\n");
        printf("Usage: find_path <start> <end> <criteria>\n");
        return false;
    }
    
    // Validate criteria
    if (criteria_int < DISTANCE || criteria_int > EMISSIONS) {
        printf("Error: Invalid optimization criteria. Must be between 0 (DISTANCE) and 3 (EMISSIONS).\n");
        return false;
    }
    
    OptimizationCriteria criteria = (OptimizationCriteria)criteria_int;
    
    // Find the path
    PathResult* result = find_shortest_path(network, start_id, end_id, criteria);
    if (result) {
        printf("Path found from %d to %d optimizing for ", start_id, end_id);
        switch (criteria) {
            case DISTANCE: printf("DISTANCE"); break;
            case TIME: printf("TIME"); break;
            case COST: printf("COST"); break;
            case EMISSIONS: printf("EMISSIONS"); break;
        }
        printf("\n");
        
        // Print path
        printf("Path: ");
        for (int i = 0; i < result->path_length; i++) {
            printf("%d", result->path[i]);
            if (i < result->path_length - 1) {
                printf(" -> ");
            }
        }
        printf("\n");
        
        // Print details
        printf("Total Distance: %.2f km\n", result->total_distance);
        printf("Total Time: %.2f hours\n", result->total_time);
        printf("Total Cost: $%.2f\n", result->total_cost);
        printf("Total Emissions: %.2f kg CO2\n", result->total_emissions);
        
        // Clean up
        free(result->path);
        free(result->modes);
        free(result);
        return true;
    } else {
        printf("No path found between nodes %d and %d.\n", start_id, end_id);
        return false;
    }
}

// Handle analyze_network command
bool handle_analyze_network(TransportNetwork* network, char* args) {
    if (!network) {
        return false;
    }
    
    printf("Analyzing network...\n");
    print_network_statistics(network);
    
    double threshold = 0.75;  // Default threshold
    if (args) {
        sscanf(args, "%lf", &threshold);
    }
    
    analyze_bottlenecks(network, threshold);
    return true;
}

// Handle simulate_traffic command
bool handle_simulate_traffic(TransportNetwork* network, char* args) {
    if (!network) {
        return false;
    }
    
    int iterations = 100;  // Default number of iterations
    if (args) {
        sscanf(args, "%d", &iterations);
    }
    
    if (iterations <= 0) {
        printf("Error: Number of iterations must be positive.\n");
        return false;
    }
    
    printf("Simulating traffic flow for %d iterations...\n", iterations);
    simulate_traffic_flow(network, iterations);
    return true;
}

// Handle save_network command
bool handle_save_network(TransportNetwork* network, char* args) {
    if (!network || !args) {
        printf("Error: Missing filename for save operation.\n");
        return false;
    }
    
    // Get filename (first argument)
    char* filename = strtok(args, " ");
    if (!filename) {
        printf("Error: Missing filename for save operation.\n");
        return false;
    }
    
    // Save the network
    if (save_network_to_file(network, filename)) {
        printf("Network saved to '%s'.\n", filename);
        return true;
    } else {
        printf("Failed to save network to '%s'.\n", filename);
        return false;
    }
}

// Handle load_network command
bool handle_load_network(TransportNetwork** network_ptr, char* args) {
    if (!network_ptr || !args) {
        printf("Error: Missing filename for load operation.\n");
        return false;
    }
    
    // Get filename (first argument)
    char* filename = strtok(args, " ");
    if (!filename) {
        printf("Error: Missing filename for load operation.\n");
        return false;
    }
    
    // Load the network
    TransportNetwork* new_network = load_network_from_file(filename);
    if (new_network) {
        // Free the old network if it exists
        if (*network_ptr) {
            free_transport_network(*network_ptr);
        }
        
        // Update the pointer
        *network_ptr = new_network;
        printf("Network loaded from '%s'.\n", filename);
        return true;
    } else {
        printf("Failed to load network from '%s'.\n", filename);
        return false;
    }
}