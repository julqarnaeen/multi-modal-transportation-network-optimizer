#ifndef QUEUE_H
#define QUEUE_H

#include "common.h"

// Basic route request
typedef struct {
    int start_id;
    int end_id;
    OptimizationCriteria criteria;
    TransportMode preferred_mode;
    int priority;  // Higher number = higher priority
} RouteRequest;

// Queue node for route requests
typedef struct RequestNode {
    RouteRequest request;
    struct RequestNode* next;
} RequestNode;

// Priority queue for route requests
typedef struct {
    RequestNode* front;
    RequestNode* rear;
    int size;
} RequestQueue;

// Queue node for BFS traversal
typedef struct BFSNode {
    int vertex_id;
    int depth;
    struct BFSNode* next;
} BFSNode;

// Queue for BFS traversal
typedef struct {
    BFSNode* front;
    BFSNode* rear;
    int size;
} BFSQueue;

// Traffic junction entity
typedef struct {
    int vehicle_count;
    double avg_wait_time;
} TrafficJunction;

// Queue node for vehicles at a junction
typedef struct VehicleNode {
    int vehicle_id;
    double arrival_time;
    double wait_time;
    struct VehicleNode* next;
} VehicleNode;

// Queue for traffic simulation
typedef struct {
    VehicleNode* front;
    VehicleNode* rear;
    int size;
    TrafficJunction junction_data;
} TrafficQueue;

// Function prototypes
RequestQueue* create_request_queue();
void free_request_queue(RequestQueue* queue);
void request_enqueue(RequestQueue* queue, RouteRequest request);
RouteRequest request_dequeue(RequestQueue* queue);
RouteRequest request_peek(RequestQueue* queue);
bool request_queue_is_empty(RequestQueue* queue);

BFSQueue* create_bfs_queue();
void free_bfs_queue(BFSQueue* queue);
void bfs_enqueue(BFSQueue* queue, int vertex_id, int depth);
BFSNode* bfs_dequeue(BFSQueue* queue);
BFSNode* bfs_peek(BFSQueue* queue);
bool bfs_queue_is_empty(BFSQueue* queue);

TrafficQueue* create_traffic_queue();
void free_traffic_queue(TrafficQueue* queue);
void traffic_enqueue(TrafficQueue* queue, int vehicle_id, double arrival_time);
VehicleNode* traffic_dequeue(TrafficQueue* queue);
VehicleNode* traffic_peek(TrafficQueue* queue);
bool traffic_queue_is_empty(TrafficQueue* queue);
void update_traffic_statistics(TrafficQueue* queue, double current_time);

#endif // QUEUE_H
