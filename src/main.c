#include "../include/common.h"
#include "../include/network.h"
#include "../include/cli.h"
#include <time.h>

// Create a sample network for testing
TransportNetwork* create_sample_network() {
    // Create a network with 10 nodes
    TransportNetwork* network = create_transport_network(10);
    
    // Add nodes (id, name, latitude, longitude)
    add_node(network, 0, "New York", 40.7128, -74.0060);
    add_node(network, 1, "Boston", 42.3601, -71.0589);
    add_node(network, 2, "Philadelphia", 39.9526, -75.1652);
    add_node(network, 3, "Washington DC", 38.9072, -77.0369);
    add_node(network, 4, "Chicago", 41.8781, -87.6298);
    add_node(network, 5, "Miami", 25.7617, -80.1918);
    add_node(network, 6, "Dallas", 32.7767, -96.7970);
    add_node(network, 7, "Denver", 39.7392, -104.9903);
    add_node(network, 8, "Los Angeles", 34.0522, -118.2437);
    add_node(network, 9, "Seattle", 47.6062, -122.3321);
    
    // Add road connections (from, to, mode, distance, time, cost, emissions)
    // New York connections
    add_connection(network, 0, 1, ROAD, 215.0, 4.0, 25.0, 10.0);  // NY to Boston
    add_connection(network, 0, 2, ROAD, 95.0, 2.0, 15.0, 5.0);   // NY to Philly
    add_connection(network, 0, 3, ROAD, 225.0, 4.5, 30.0, 12.0);  // NY to DC
    
    // Boston connections
    add_connection(network, 1, 0, ROAD, 215.0, 4.0, 25.0, 10.0);  // Boston to NY
    
    // Philadelphia connections
    add_connection(network, 2, 0, ROAD, 95.0, 2.0, 15.0, 5.0);   // Philly to NY
    add_connection(network, 2, 3, ROAD, 140.0, 3.0, 20.0, 8.0);   // Philly to DC
    
    // Washington DC connections
    add_connection(network, 3, 2, ROAD, 140.0, 3.0, 20.0, 8.0);   // DC to Philly
    add_connection(network, 3, 5, ROAD, 1050.0, 16.0, 120.0, 50.0); // DC to Miami
    
    // Chicago connections
    add_connection(network, 4, 0, ROAD, 790.0, 12.0, 100.0, 40.0);  // Chicago to NY
    add_connection(network, 4, 6, ROAD, 925.0, 14.0, 110.0, 45.0);  // Chicago to Dallas
    add_connection(network, 4, 7, ROAD, 1000.0, 15.0, 120.0, 48.0); // Chicago to Denver
    
    // Miami connections
    add_connection(network, 5, 6, ROAD, 1340.0, 20.0, 150.0, 60.0); // Miami to Dallas
    
    // Dallas connections
    add_connection(network, 6, 7, ROAD, 790.0, 12.0, 95.0, 38.0);  // Dallas to Denver
    add_connection(network, 6, 8, ROAD, 1435.0, 21.0, 170.0, 68.0); // Dallas to LA
    
    // Denver connections
    add_connection(network, 7, 8, ROAD, 1020.0, 15.0, 125.0, 50.0); // Denver to LA
    add_connection(network, 7, 9, ROAD, 1330.0, 20.0, 160.0, 64.0); // Denver to Seattle
    
    // Los Angeles connections
    add_connection(network, 8, 9, ROAD, 1135.0, 18.0, 140.0, 56.0); // LA to Seattle
    
    // Seattle connections
    add_connection(network, 9, 7, ROAD, 1330.0, 20.0, 160.0, 64.0); // Seattle to Denver
    
    // Add rail connections
    add_connection(network, 0, 1, RAIL, 215.0, 3.5, 40.0, 4.0);  // NY to Boston
    add_connection(network, 1, 0, RAIL, 215.0, 3.5, 40.0, 4.0);  // Boston to NY
    add_connection(network, 0, 2, RAIL, 95.0, 1.5, 30.0, 2.0);   // NY to Philly
    add_connection(network, 2, 0, RAIL, 95.0, 1.5, 30.0, 2.0);   // Philly to NY
    add_connection(network, 2, 3, RAIL, 140.0, 2.0, 35.0, 3.0);   // Philly to DC
    add_connection(network, 3, 2, RAIL, 140.0, 2.0, 35.0, 3.0);   // DC to Philly
    add_connection(network, 0, 4, RAIL, 790.0, 16.0, 150.0, 15.0); // NY to Chicago
    add_connection(network, 4, 0, RAIL, 790.0, 16.0, 150.0, 15.0); // Chicago to NY
    
    // Add air connections
    add_connection(network, 0, 4, AIR, 740.0, 2.5, 300.0, 80.0);  // NY to Chicago
    add_connection(network, 4, 0, AIR, 740.0, 2.5, 300.0, 80.0);  // Chicago to NY
    add_connection(network, 0, 5, AIR, 1090.0, 3.0, 350.0, 90.0);  // NY to Miami
    add_connection(network, 5, 0, AIR, 1090.0, 3.0, 350.0, 90.0);  // Miami to NY
    add_connection(network, 0, 8, AIR, 2450.0, 6.0, 500.0, 150.0); // NY to LA
    add_connection(network, 8, 0, AIR, 2450.0, 6.0, 500.0, 150.0); // LA to NY
    add_connection(network, 4, 8, AIR, 1750.0, 4.5, 400.0, 120.0); // Chicago to LA
    add_connection(network, 8, 4, AIR, 1750.0, 4.5, 400.0, 120.0); // LA to Chicago
    add_connection(network, 6, 8, AIR, 1240.0, 3.0, 350.0, 100.0); // Dallas to LA
    add_connection(network, 8, 6, AIR, 1240.0, 3.0, 350.0, 100.0); // LA to Dallas
    
    // Add waterway connections
    add_connection(network, 0, 5, WATERWAY, 1150.0, 60.0, 90.0, 30.0);  // NY to Miami
    add_connection(network, 5, 0, WATERWAY, 1150.0, 60.0, 90.0, 30.0);  // Miami to NY
    
    return network;
}

int main() {
    // Initialize random seed
    srand((unsigned int)time(NULL));
    
    // Display welcome message
    printf("Multi-Modal Transportation Network Optimizer\n");
    printf("===========================================\n");
    printf("This program demonstrates data structures and algorithms for\n");
    printf("transportation network optimization.\n\n");
    
    // Create a sample network or empty network
    char choice;
    TransportNetwork* network = NULL;
    
    printf("Would you like to load a sample network? (y/n): ");
    scanf(" %c", &choice);
    getchar();  // Consume the newline
    
    if (choice == 'y' || choice == 'Y') {
        printf("Creating sample network...\n");
        network = create_sample_network();
        printf("Sample network created with 10 cities and multiple transport connections.\n");
    } else {
        int num_nodes;
        printf("Enter the number of nodes for your network: ");
        scanf("%d", &num_nodes);
        getchar();  // Consume the newline
        
        if (num_nodes <= 0) {
            printf("Invalid number of nodes. Creating a default network with 5 nodes.\n");
            num_nodes = 5;
        }
        
        network = create_transport_network(num_nodes);
        printf("Empty network created with %d nodes.\n", num_nodes);
    }
    
    // Run the command-line interface
    run_cli(network);
    
    // Clean up
    free_transport_network(network);
    
    printf("Thank you for using the Multi-Modal Transportation Network Optimizer.\n");
    
    return 0;
}
