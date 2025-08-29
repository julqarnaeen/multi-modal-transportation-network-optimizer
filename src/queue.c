#include "../include/queue.h"

// Request Queue Implementation
RequestQueue* create_request_queue() {
    RequestQueue* queue = (RequestQueue*)malloc(sizeof(RequestQueue));
    if (!queue) {
        error_exit("Failed to allocate request queue");
    }
    
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
    
    return queue;
}

void free_request_queue(RequestQueue* queue) {
    if (!queue) {
        return;
    }
    
    RequestNode* current = queue->front;
    while (current) {
        RequestNode* temp = current;
        current = current->next;
        free(temp);
    }
    
    free(queue);
}

void request_enqueue(RequestQueue* queue, RouteRequest request) {
    if (!queue) {
        return;
    }
    
    RequestNode* node = (RequestNode*)malloc(sizeof(RequestNode));
    if (!node) {
        error_exit("Failed to allocate request node");
    }
    
    node->request = request;
    node->next = NULL;
    
    if (queue->rear == NULL) {
        queue->front = node;
        queue->rear = node;
    } else {
        // Priority queue insertion based on priority
        if (request.priority > queue->front->request.priority) {
            // Insert at front
            node->next = queue->front;
            queue->front = node;
        } else {
            // Find correct position
            RequestNode* current = queue->front;
            RequestNode* prev = NULL;
            
            while (current && current->request.priority >= request.priority) {
                prev = current;
                current = current->next;
            }
            
            if (prev) {
                node->next = prev->next;
                prev->next = node;
                if (prev == queue->rear) {
                    queue->rear = node;
                }
            }
        }
    }
    
    queue->size++;
}

RouteRequest request_dequeue(RequestQueue* queue) {
    RouteRequest empty_request = {-1, -1, DISTANCE, ROAD, 0};
    
    if (!queue || !queue->front) {
        return empty_request;
    }
    
    RequestNode* temp = queue->front;
    RouteRequest request = temp->request;
    
    queue->front = queue->front->next;
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    
    free(temp);
    queue->size--;
    
    return request;
}

RouteRequest request_peek(RequestQueue* queue) {
    RouteRequest empty_request = {-1, -1, DISTANCE, ROAD, 0};
    
    if (!queue || !queue->front) {
        return empty_request;
    }
    
    return queue->front->request;
}

bool request_queue_is_empty(RequestQueue* queue) {
    return queue == NULL || queue->size == 0;
}

// BFS Queue Implementation
BFSQueue* create_bfs_queue() {
    BFSQueue* queue = (BFSQueue*)malloc(sizeof(BFSQueue));
    if (!queue) {
        error_exit("Failed to allocate BFS queue");
    }
    
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
    
    return queue;
}

void free_bfs_queue(BFSQueue* queue) {
    if (!queue) {
        return;
    }
    
    BFSNode* current = queue->front;
    while (current) {
        BFSNode* temp = current;
        current = current->next;
        free(temp);
    }
    
    free(queue);
}

void bfs_enqueue(BFSQueue* queue, int vertex_id, int depth) {
    if (!queue) {
        return;
    }
    
    BFSNode* node = (BFSNode*)malloc(sizeof(BFSNode));
    if (!node) {
        error_exit("Failed to allocate BFS node");
    }
    
    node->vertex_id = vertex_id;
    node->depth = depth;
    node->next = NULL;
    
    if (queue->rear == NULL) {
        queue->front = node;
        queue->rear = node;
    } else {
        queue->rear->next = node;
        queue->rear = node;
    }
    
    queue->size++;
}

BFSNode* bfs_dequeue(BFSQueue* queue) {
    if (!queue || !queue->front) {
        return NULL;
    }
    
    BFSNode* node = queue->front;
    queue->front = queue->front->next;
    
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    
    node->next = NULL;  // Detach from queue
    queue->size--;
    
    return node;
}

BFSNode* bfs_peek(BFSQueue* queue) {
    if (!queue) {
        return NULL;
    }
    
    return queue->front;
}

bool bfs_queue_is_empty(BFSQueue* queue) {
    return queue == NULL || queue->size == 0;
}

// Traffic Queue Implementation
TrafficQueue* create_traffic_queue() {
    TrafficQueue* queue = (TrafficQueue*)malloc(sizeof(TrafficQueue));
    if (!queue) {
        error_exit("Failed to allocate traffic queue");
    }
    
    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
    queue->junction_data.vehicle_count = 0;
    queue->junction_data.avg_wait_time = 0.0;
    
    return queue;
}

void free_traffic_queue(TrafficQueue* queue) {
    if (!queue) {
        return;
    }
    
    VehicleNode* current = queue->front;
    while (current) {
        VehicleNode* temp = current;
        current = current->next;
        free(temp);
    }
    
    free(queue);
}

void traffic_enqueue(TrafficQueue* queue, int vehicle_id, double arrival_time) {
    if (!queue) {
        return;
    }
    
    VehicleNode* node = (VehicleNode*)malloc(sizeof(VehicleNode));
    if (!node) {
        error_exit("Failed to allocate vehicle node");
    }
    
    node->vehicle_id = vehicle_id;
    node->arrival_time = arrival_time;
    node->wait_time = 0.0;
    node->next = NULL;
    
    if (queue->rear == NULL) {
        queue->front = node;
        queue->rear = node;
    } else {
        queue->rear->next = node;
        queue->rear = node;
    }
    
    queue->size++;
    queue->junction_data.vehicle_count++;
}

VehicleNode* traffic_dequeue(TrafficQueue* queue) {
    if (!queue || !queue->front) {
        return NULL;
    }
    
    VehicleNode* node = queue->front;
    queue->front = queue->front->next;
    
    if (queue->front == NULL) {
        queue->rear = NULL;
    }
    
    node->next = NULL;  // Detach from queue
    queue->size--;
    
    return node;
}

VehicleNode* traffic_peek(TrafficQueue* queue) {
    if (!queue) {
        return NULL;
    }
    
    return queue->front;
}

bool traffic_queue_is_empty(TrafficQueue* queue) {
    return queue == NULL || queue->size == 0;
}

void update_traffic_statistics(TrafficQueue* queue, double current_time) {
    if (!queue) {
        return;
    }
    
    double total_wait_time = 0.0;
    int count = 0;
    
    VehicleNode* current = queue->front;
    while (current) {
        current->wait_time = current_time - current->arrival_time;
        total_wait_time += current->wait_time;
        count++;
        current = current->next;
    }
    
    if (count > 0) {
        queue->junction_data.avg_wait_time = total_wait_time / count;
    } else {
        queue->junction_data.avg_wait_time = 0.0;
    }
}
