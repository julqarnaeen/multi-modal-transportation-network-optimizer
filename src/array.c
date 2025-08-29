#include "../include/array.h"

// Adjacency Matrix Implementation
AdjacencyMatrix* create_adjacency_matrix(int size) {
    AdjacencyMatrix* matrix = (AdjacencyMatrix*)malloc(sizeof(AdjacencyMatrix));
    if (!matrix) {
        error_exit("Failed to allocate adjacency matrix");
    }
    
    matrix->size = size;
    
    // Allocate the weight matrix
    matrix->matrix = (double**)malloc(size * sizeof(double*));
    if (!matrix->matrix) {
        free(matrix);
        error_exit("Failed to allocate adjacency matrix data");
    }
    
    // Allocate the mode matrix
    matrix->mode_matrix = (TransportMode*)malloc(size * size * sizeof(TransportMode));
    if (!matrix->mode_matrix) {
        free(matrix->matrix);
        free(matrix);
        error_exit("Failed to allocate mode matrix");
    }
    
    // Initialize all cells
    for (int i = 0; i < size; i++) {
        matrix->matrix[i] = (double*)malloc(size * sizeof(double));
        if (!matrix->matrix[i]) {
            for (int j = 0; j < i; j++) {
                free(matrix->matrix[j]);
            }
            free(matrix->matrix);
            free(matrix->mode_matrix);
            free(matrix);
            error_exit("Failed to allocate adjacency matrix row");
        }
        
        // Initialize with infinity for non-connected nodes
        for (int j = 0; j < size; j++) {
            matrix->matrix[i][j] = i == j ? 0 : DBL_MAX;
            matrix->mode_matrix[i * size + j] = ROAD;  // Default mode
        }
    }
    
    return matrix;
}

void free_adjacency_matrix(AdjacencyMatrix* matrix) {
    if (matrix) {
        if (matrix->matrix) {
            for (int i = 0; i < matrix->size; i++) {
                free(matrix->matrix[i]);
            }
            free(matrix->matrix);
        }
        if (matrix->mode_matrix) {
            free(matrix->mode_matrix);
        }
        free(matrix);
    }
}

void set_edge(AdjacencyMatrix* matrix, int from, int to, double weight, TransportMode mode) {
    if (!matrix || from < 0 || to < 0 || from >= matrix->size || to >= matrix->size) {
        return;
    }
    
    matrix->matrix[from][to] = weight;
    matrix->mode_matrix[from * matrix->size + to] = mode;
}

double get_edge_weight(AdjacencyMatrix* matrix, int from, int to) {
    if (!matrix || from < 0 || to < 0 || from >= matrix->size || to >= matrix->size) {
        return DBL_MAX;
    }
    
    return matrix->matrix[from][to];
}

TransportMode get_edge_mode(AdjacencyMatrix* matrix, int from, int to) {
    if (!matrix || from < 0 || to < 0 || from >= matrix->size || to >= matrix->size) {
        return ROAD;
    }
    
    return matrix->mode_matrix[from * matrix->size + to];
}

// Traffic Grid Implementation
TrafficGrid* create_traffic_grid(int rows, int cols) {
    TrafficGrid* grid = (TrafficGrid*)malloc(sizeof(TrafficGrid));
    if (!grid) {
        error_exit("Failed to allocate traffic grid");
    }
    
    grid->rows = rows;
    grid->cols = cols;
    
    grid->grid = (double**)malloc(rows * sizeof(double*));
    if (!grid->grid) {
        free(grid);
        error_exit("Failed to allocate traffic grid data");
    }
    
    for (int i = 0; i < rows; i++) {
        grid->grid[i] = (double*)malloc(cols * sizeof(double));
        if (!grid->grid[i]) {
            for (int j = 0; j < i; j++) {
                free(grid->grid[j]);
            }
            free(grid->grid);
            free(grid);
            error_exit("Failed to allocate traffic grid row");
        }
        
        // Initialize with zero traffic
        for (int j = 0; j < cols; j++) {
            grid->grid[i][j] = 0.0;
        }
    }
    
    return grid;
}

void free_traffic_grid(TrafficGrid* grid) {
    if (grid) {
        if (grid->grid) {
            for (int i = 0; i < grid->rows; i++) {
                free(grid->grid[i]);
            }
            free(grid->grid);
        }
        free(grid);
    }
}

void set_grid_value(TrafficGrid* grid, int row, int col, double value) {
    if (!grid || row < 0 || col < 0 || row >= grid->rows || col >= grid->cols) {
        return;
    }
    
    grid->grid[row][col] = value;
}

double get_grid_value(TrafficGrid* grid, int row, int col) {
    if (!grid || row < 0 || col < 0 || row >= grid->rows || col >= grid->cols) {
        return 0.0;
    }
    
    return grid->grid[row][col];
}

// Timetable Implementation
Timetable* create_timetable(int num_services, int num_stops) {
    Timetable* timetable = (Timetable*)malloc(sizeof(Timetable));
    if (!timetable) {
        error_exit("Failed to allocate timetable");
    }
    
    timetable->num_services = num_services;
    timetable->num_stops = num_stops;
    
    // Allocate departure times
    timetable->departure_times = (int**)malloc(num_services * sizeof(int*));
    if (!timetable->departure_times) {
        free(timetable);
        error_exit("Failed to allocate departure times");
    }
    
    // Allocate arrival times
    timetable->arrival_times = (int**)malloc(num_services * sizeof(int*));
    if (!timetable->arrival_times) {
        free(timetable->departure_times);
        free(timetable);
        error_exit("Failed to allocate arrival times");
    }
    
    // Initialize times
    for (int i = 0; i < num_services; i++) {
        timetable->departure_times[i] = (int*)malloc(num_stops * sizeof(int));
        timetable->arrival_times[i] = (int*)malloc(num_stops * sizeof(int));
        
        if (!timetable->departure_times[i] || !timetable->arrival_times[i]) {
            for (int j = 0; j < i; j++) {
                free(timetable->departure_times[j]);
                free(timetable->arrival_times[j]);
            }
            if (timetable->departure_times[i]) free(timetable->departure_times[i]);
            if (timetable->arrival_times[i]) free(timetable->arrival_times[i]);
            free(timetable->departure_times);
            free(timetable->arrival_times);
            free(timetable);
            error_exit("Failed to allocate timetable service");
        }
        
        // Initialize with -1 (no service)
        for (int j = 0; j < num_stops; j++) {
            timetable->departure_times[i][j] = -1;
            timetable->arrival_times[i][j] = -1;
        }
    }
    
    return timetable;
}

void free_timetable(Timetable* timetable) {
    if (timetable) {
        if (timetable->departure_times) {
            for (int i = 0; i < timetable->num_services; i++) {
                free(timetable->departure_times[i]);
            }
            free(timetable->departure_times);
        }
        
        if (timetable->arrival_times) {
            for (int i = 0; i < timetable->num_services; i++) {
                free(timetable->arrival_times[i]);
            }
            free(timetable->arrival_times);
        }
        
        free(timetable);
    }
}

void set_timetable_entry(Timetable* timetable, int service_id, int stop_id, int departure, int arrival) {
    if (!timetable || service_id < 0 || stop_id < 0 || 
        service_id >= timetable->num_services || stop_id >= timetable->num_stops) {
        return;
    }
    
    timetable->departure_times[service_id][stop_id] = departure;
    timetable->arrival_times[service_id][stop_id] = arrival;
}

void get_timetable_entry(Timetable* timetable, int service_id, int stop_id, int* departure, int* arrival) {
    if (!timetable || service_id < 0 || stop_id < 0 || 
        service_id >= timetable->num_services || stop_id >= timetable->num_stops) {
        if (departure) *departure = -1;
        if (arrival) *arrival = -1;
        return;
    }
    
    if (departure) *departure = timetable->departure_times[service_id][stop_id];
    if (arrival) *arrival = timetable->arrival_times[service_id][stop_id];
}
