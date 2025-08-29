#ifndef CLI_H
#define CLI_H

#include "common.h"
#include "network.h"

// Command line interface functions
void display_help();
void run_cli(TransportNetwork* network);
bool process_command(TransportNetwork* network, const char* command);

// Command handlers
bool handle_add_node(TransportNetwork* network, char* args);
bool handle_add_connection(TransportNetwork* network, char* args);
bool handle_find_path(TransportNetwork* network, char* args);
bool handle_analyze_network(TransportNetwork* network, char* args);
bool handle_simulate_traffic(TransportNetwork* network, char* args);
bool handle_save_network(TransportNetwork* network, char* args);
bool handle_load_network(TransportNetwork** network, char* args);

#endif // CLI_H
