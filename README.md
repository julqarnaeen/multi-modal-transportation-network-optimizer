# Multi-Modal Transportation Network Optimizer

A program that demonstrates data structures and algorithms for transportation network optimization.

## Overview

This system allows for the management and optimization of multi-modal transportation networks, supporting different modes of transportation like road, rail, waterway, and air connections between cities. It provides features to analyze network statistics and find optimal paths based on various criteria such as distance, time, cost, and emissions.

## Features

- Create custom transportation networks or load a sample network
- Add nodes (cities) and connections between them
- Find optimal paths based on distance, time, cost, or emissions
- Analyze network statistics
- Simulate traffic flow
- Save and load networks from files

## How to Run

1. Navigate to the `bin` folder in the project directory
2. Run the executable file:
   ```
   .\transport_optimizer.exe
   ```
3. Follow the on-screen prompts to:
   - Create a sample network or define your own
   - Use the command-line interface to interact with the system

## Available Commands

- `help` - Display help information
- `add_node <id> <name> <latitude> <longitude>` - Add a new node to the network
- `add_connection <from> <to> <mode> <distance> <time> <cost> <emissions>` - Add a connection
- `find_path <start> <end> <criteria>` - Find shortest path between nodes
- `analyze` - Analyze network statistics
- `simulate <iterations>` - Simulate traffic flow
- `save <filename>` - Save network to file
- `load <filename>` - Load network from file
- `exit` - Exit the program

## Transport Modes
- 0 - ROAD
- 1 - RAIL
- 2 - WATERWAY
- 3 - AIR

## Optimization Criteria
- 0 - DISTANCE
- 1 - TIME
- 2 - COST
- 3 - EMISSIONS

```

## Implementation Details

Built in C with focus on memory efficiency and performance, making it suitable for large-scale transportation network analysis and optimization tasks.
