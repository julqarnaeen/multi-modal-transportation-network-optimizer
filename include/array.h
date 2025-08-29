#ifndef ARRAY_H
#define ARRAY_H

#include "common.h"

// 2D Adjacency Matrix
typedef struct {
    int size;
    double** matrix;
    TransportMode* mode_matrix;
} AdjacencyMatrix;

// Grid for traffic density
typedef struct {
    int rows;
    int cols;
    double** grid;
} TrafficGrid;

// Timetable for scheduled services
typedef struct {
    int num_services;
    int num_stops;
    int** departure_times; // [service_id][stop_id]
    int** arrival_times;   // [service_id][stop_id]
} Timetable;

// Function prototypes
AdjacencyMatrix* create_adjacency_matrix(int size);
void free_adjacency_matrix(AdjacencyMatrix* matrix);
void set_edge(AdjacencyMatrix* matrix, int from, int to, double weight, TransportMode mode);
double get_edge_weight(AdjacencyMatrix* matrix, int from, int to);
TransportMode get_edge_mode(AdjacencyMatrix* matrix, int from, int to);

TrafficGrid* create_traffic_grid(int rows, int cols);
void free_traffic_grid(TrafficGrid* grid);
void set_grid_value(TrafficGrid* grid, int row, int col, double value);
double get_grid_value(TrafficGrid* grid, int row, int col);

Timetable* create_timetable(int num_services, int num_stops);
void free_timetable(Timetable* timetable);
void set_timetable_entry(Timetable* timetable, int service_id, int stop_id, int departure, int arrival);
void get_timetable_entry(Timetable* timetable, int service_id, int stop_id, int* departure, int* arrival);

#endif // ARRAY_H
