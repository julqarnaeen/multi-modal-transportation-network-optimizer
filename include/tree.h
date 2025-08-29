#ifndef TREE_H
#define TREE_H

#include "common.h"

// Quadtree node for spatial partitioning
typedef struct QuadTreeNode {
    double x_min, y_min, x_max, y_max;  // Bounding box
    int point_id;  // -1 if not a leaf/point
    struct QuadTreeNode* nw;  // Northwest child
    struct QuadTreeNode* ne;  // Northeast child
    struct QuadTreeNode* sw;  // Southwest child
    struct QuadTreeNode* se;  // Southeast child
    bool is_leaf;
} QuadTreeNode;

// Quadtree for spatial organization
typedef struct {
    QuadTreeNode* root;
    int size;
    double min_x, min_y, max_x, max_y;  // Overall boundaries
} QuadTree;

// Node in hierarchical network tree
typedef struct HierarchyNode {
    int id;
    char* name;
    TransportMode mode;
    struct HierarchyNode** children;
    int child_count;
    int max_children;
    struct HierarchyNode* parent;
} HierarchyNode;

// Hierarchical network representation
typedef struct {
    HierarchyNode* root;
    int size;
} NetworkHierarchy;

// Decision tree node for route selection
typedef struct DecisionNode {
    OptimizationCriteria criteria;
    double threshold;
    struct DecisionNode* left;   // Less than threshold
    struct DecisionNode* right;  // Greater than or equal
    int route_id;  // -1 if not a leaf/result
} DecisionNode;

// Decision tree for route selection
typedef struct {
    DecisionNode* root;
    int size;
} RouteDecisionTree;

// Function prototypes
QuadTree* create_quadtree(double min_x, double min_y, double max_x, double max_y);
void free_quadtree(QuadTree* tree);
void quadtree_insert(QuadTree* tree, int point_id, double x, double y);
int quadtree_find_nearest(QuadTree* tree, double x, double y);

NetworkHierarchy* create_network_hierarchy(const char* root_name);
void free_network_hierarchy(NetworkHierarchy* hierarchy);
HierarchyNode* hierarchy_insert(NetworkHierarchy* hierarchy, HierarchyNode* parent, 
                              int id, const char* name, TransportMode mode);
HierarchyNode* hierarchy_find(NetworkHierarchy* hierarchy, int id);

RouteDecisionTree* create_decision_tree();
void free_decision_tree(RouteDecisionTree* tree);
void decision_tree_insert(RouteDecisionTree* tree, OptimizationCriteria criteria, 
                        double threshold, int route_id);
int decision_tree_get_route(RouteDecisionTree* tree, double distance, double time, 
                          double cost, double emissions);

#endif // TREE_H
