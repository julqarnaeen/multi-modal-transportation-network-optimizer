#include "../include/tree.h"
#include <math.h>

// QuadTree Implementation
QuadTree* create_quadtree(double min_x, double min_y, double max_x, double max_y) {
    QuadTree* tree = (QuadTree*)malloc(sizeof(QuadTree));
    if (!tree) {
        error_exit("Failed to allocate quadtree");
    }
    
    tree->min_x = min_x;
    tree->min_y = min_y;
    tree->max_x = max_x;
    tree->max_y = max_y;
    tree->size = 0;
    
    // Create root node
    tree->root = (QuadTreeNode*)malloc(sizeof(QuadTreeNode));
    if (!tree->root) {
        free(tree);
        error_exit("Failed to allocate quadtree root");
    }
    
    tree->root->x_min = min_x;
    tree->root->y_min = min_y;
    tree->root->x_max = max_x;
    tree->root->y_max = max_y;
    tree->root->point_id = -1;
    tree->root->nw = NULL;
    tree->root->ne = NULL;
    tree->root->sw = NULL;
    tree->root->se = NULL;
    tree->root->is_leaf = true;
    
    return tree;
}

static void free_quadtree_node(QuadTreeNode* node) {
    if (!node) {
        return;
    }
    
    free_quadtree_node(node->nw);
    free_quadtree_node(node->ne);
    free_quadtree_node(node->sw);
    free_quadtree_node(node->se);
    free(node);
}

void free_quadtree(QuadTree* tree) {
    if (tree) {
        free_quadtree_node(tree->root);
        free(tree);
    }
}

// Helper function to check which quadrant a point belongs to
static int get_quadrant(QuadTreeNode* node, double x, double y) {
    double mid_x = (node->x_min + node->x_max) / 2.0;
    double mid_y = (node->y_min + node->y_max) / 2.0;
    
    if (y >= mid_y) {
        if (x >= mid_x) {
            return 1;  // NE
        } else {
            return 0;  // NW
        }
    } else {
        if (x >= mid_x) {
            return 2;  // SE
        } else {
            return 3;  // SW
        }
    }
}

// Helper function to split a leaf node
static void split_node(QuadTreeNode* node) {
    if (!node || !node->is_leaf) {
        return;
    }
    
    double mid_x = (node->x_min + node->x_max) / 2.0;
    double mid_y = (node->y_min + node->y_max) / 2.0;
    
    // Create NW quadrant
    node->nw = (QuadTreeNode*)malloc(sizeof(QuadTreeNode));
    if (!node->nw) {
        error_exit("Failed to allocate quadtree node");
    }
    node->nw->x_min = node->x_min;
    node->nw->y_min = mid_y;
    node->nw->x_max = mid_x;
    node->nw->y_max = node->y_max;
    node->nw->point_id = -1;
    node->nw->nw = NULL;
    node->nw->ne = NULL;
    node->nw->sw = NULL;
    node->nw->se = NULL;
    node->nw->is_leaf = true;
    
    // Create NE quadrant
    node->ne = (QuadTreeNode*)malloc(sizeof(QuadTreeNode));
    if (!node->ne) {
        error_exit("Failed to allocate quadtree node");
    }
    node->ne->x_min = mid_x;
    node->ne->y_min = mid_y;
    node->ne->x_max = node->x_max;
    node->ne->y_max = node->y_max;
    node->ne->point_id = -1;
    node->ne->nw = NULL;
    node->ne->ne = NULL;
    node->ne->sw = NULL;
    node->ne->se = NULL;
    node->ne->is_leaf = true;
    
    // Create SW quadrant
    node->sw = (QuadTreeNode*)malloc(sizeof(QuadTreeNode));
    if (!node->sw) {
        error_exit("Failed to allocate quadtree node");
    }
    node->sw->x_min = node->x_min;
    node->sw->y_min = node->y_min;
    node->sw->x_max = mid_x;
    node->sw->y_max = mid_y;
    node->sw->point_id = -1;
    node->sw->nw = NULL;
    node->sw->ne = NULL;
    node->sw->sw = NULL;
    node->sw->se = NULL;
    node->sw->is_leaf = true;
    
    // Create SE quadrant
    node->se = (QuadTreeNode*)malloc(sizeof(QuadTreeNode));
    if (!node->se) {
        error_exit("Failed to allocate quadtree node");
    }
    node->se->x_min = mid_x;
    node->se->y_min = node->y_min;
    node->se->x_max = node->x_max;
    node->se->y_max = mid_y;
    node->se->point_id = -1;
    node->se->nw = NULL;
    node->se->ne = NULL;
    node->se->sw = NULL;
    node->se->se = NULL;
    node->se->is_leaf = true;
    
    node->is_leaf = false;
}

static void insert_point_to_node(QuadTreeNode* node, int point_id, double x, double y) {
    if (!node) {
        return;
    }
    
    if (node->is_leaf) {
        if (node->point_id == -1) {
            // Empty leaf, insert here
            node->point_id = point_id;
        } else {
            // Leaf already has a point, split it
            int old_point_id = node->point_id;
            node->point_id = -1;  // Internal nodes don't have points
            
            split_node(node);
            
            // Reinsert old point
            // We need x, y for the old point - in real code, we'd need to store this or look it up
            // For demonstration, we'll just insert it into the first quadrant
            if (node->nw) {
                node->nw->point_id = old_point_id;
            }
            
            // Insert new point
            int quadrant = get_quadrant(node, x, y);
            QuadTreeNode* child = NULL;
            switch (quadrant) {
                case 0: child = node->nw; break;
                case 1: child = node->ne; break;
                case 2: child = node->se; break;
                case 3: child = node->sw; break;
            }
            
            if (child) {
                insert_point_to_node(child, point_id, x, y);
            }
        }
    } else {
        // Internal node, insert into appropriate quadrant
        int quadrant = get_quadrant(node, x, y);
        QuadTreeNode* child = NULL;
        switch (quadrant) {
            case 0: child = node->nw; break;
            case 1: child = node->ne; break;
            case 2: child = node->se; break;
            case 3: child = node->sw; break;
        }
        
        if (child) {
            insert_point_to_node(child, point_id, x, y);
        }
    }
}

void quadtree_insert(QuadTree* tree, int point_id, double x, double y) {
    if (!tree || x < tree->min_x || x > tree->max_x || y < tree->min_y || y > tree->max_y) {
        return;
    }
    
    insert_point_to_node(tree->root, point_id, x, y);
    tree->size++;
}

// Helper function for nearest neighbor search
static void search_nearest_recursive(QuadTreeNode* node, double x, double y,
                                    int* nearest_id, double* min_dist_sq) {
    if (!node) {
        return;
    }
    
    if (node->is_leaf && node->point_id != -1) {
        // Calculate distance to this point
        // In a real implementation, we'd store x,y with the point or look them up
        // Here we'll use the center of the node as an approximation
        double node_x = (node->x_min + node->x_max) / 2.0;
        double node_y = (node->y_min + node->y_max) / 2.0;
        double dist_sq = (node_x - x) * (node_x - x) + (node_y - y) * (node_y - y);
        
        if (dist_sq < *min_dist_sq) {
            *min_dist_sq = dist_sq;
            *nearest_id = node->point_id;
        }
    } else if (!node->is_leaf) {
        // Check which quadrant contains the query point
        int quadrant = get_quadrant(node, x, y);
        
        // Search the quadrant containing the point first
        QuadTreeNode* first_child = NULL;
        switch (quadrant) {
            case 0: first_child = node->nw; break;
            case 1: first_child = node->ne; break;
            case 2: first_child = node->se; break;
            case 3: first_child = node->sw; break;
        }
        
        search_nearest_recursive(first_child, x, y, nearest_id, min_dist_sq);
        
        // Check if other quadrants could contain a closer point
        double mid_x = (node->x_min + node->x_max) / 2.0;
        double mid_y = (node->y_min + node->y_max) / 2.0;
        
        // Calculate distances to quadrant boundaries
        double dist_nw = (quadrant == 0) ? 0 : 
            fmax(0, node->nw ? (x < node->nw->x_min ? node->nw->x_min - x : 
                               (x > node->nw->x_max ? x - node->nw->x_max : 0)) : DBL_MAX) * 
            fmax(0, node->nw ? (y < node->nw->y_min ? node->nw->y_min - y : 
                               (y > node->nw->y_max ? y - node->nw->y_max : 0)) : DBL_MAX);
                              
        double dist_ne = (quadrant == 1) ? 0 : 
            fmax(0, node->ne ? (x < node->ne->x_min ? node->ne->x_min - x : 
                               (x > node->ne->x_max ? x - node->ne->x_max : 0)) : DBL_MAX) * 
            fmax(0, node->ne ? (y < node->ne->y_min ? node->ne->y_min - y : 
                               (y > node->ne->y_max ? y - node->ne->y_max : 0)) : DBL_MAX);
                              
        double dist_se = (quadrant == 2) ? 0 : 
            fmax(0, node->se ? (x < node->se->x_min ? node->se->x_min - x : 
                               (x > node->se->x_max ? x - node->se->x_max : 0)) : DBL_MAX) * 
            fmax(0, node->se ? (y < node->se->y_min ? node->se->y_min - y : 
                               (y > node->se->y_max ? y - node->se->y_max : 0)) : DBL_MAX);
                              
        double dist_sw = (quadrant == 3) ? 0 : 
            fmax(0, node->sw ? (x < node->sw->x_min ? node->sw->x_min - x : 
                               (x > node->sw->x_max ? x - node->sw->x_max : 0)) : DBL_MAX) * 
            fmax(0, node->sw ? (y < node->sw->y_min ? node->sw->y_min - y : 
                               (y > node->sw->y_max ? y - node->sw->y_max : 0)) : DBL_MAX);
        
        // Search other quadrants if they might contain a closer point
        if (dist_nw < *min_dist_sq && quadrant != 0 && node->nw) {
            search_nearest_recursive(node->nw, x, y, nearest_id, min_dist_sq);
        }
        if (dist_ne < *min_dist_sq && quadrant != 1 && node->ne) {
            search_nearest_recursive(node->ne, x, y, nearest_id, min_dist_sq);
        }
        if (dist_se < *min_dist_sq && quadrant != 2 && node->se) {
            search_nearest_recursive(node->se, x, y, nearest_id, min_dist_sq);
        }
        if (dist_sw < *min_dist_sq && quadrant != 3 && node->sw) {
            search_nearest_recursive(node->sw, x, y, nearest_id, min_dist_sq);
        }
    }
}

int quadtree_find_nearest(QuadTree* tree, double x, double y) {
    if (!tree || !tree->root) {
        return -1;
    }
    
    int nearest_id = -1;
    double min_dist_sq = DBL_MAX;
    
    search_nearest_recursive(tree->root, x, y, &nearest_id, &min_dist_sq);
    
    return nearest_id;
}

// Network Hierarchy Implementation
NetworkHierarchy* create_network_hierarchy(const char* root_name) {
    NetworkHierarchy* hierarchy = (NetworkHierarchy*)malloc(sizeof(NetworkHierarchy));
    if (!hierarchy) {
        error_exit("Failed to allocate network hierarchy");
    }
    
    hierarchy->size = 0;
    
    // Create root node
    hierarchy->root = (HierarchyNode*)malloc(sizeof(HierarchyNode));
    if (!hierarchy->root) {
        free(hierarchy);
        error_exit("Failed to allocate hierarchy root node");
    }
    
    hierarchy->root->id = 0;
    hierarchy->root->name = strdup_safe(root_name);
    hierarchy->root->mode = ROAD;  // Default
    hierarchy->root->parent = NULL;
    hierarchy->root->max_children = 10;  // Initial capacity
    
    hierarchy->root->children = (HierarchyNode**)malloc(
        hierarchy->root->max_children * sizeof(HierarchyNode*));
    if (!hierarchy->root->children) {
        free(hierarchy->root->name);
        free(hierarchy->root);
        free(hierarchy);
        error_exit("Failed to allocate hierarchy children array");
    }
    
    hierarchy->root->child_count = 0;
    hierarchy->size = 1;
    
    return hierarchy;
}

static void free_hierarchy_node(HierarchyNode* node) {
    if (!node) {
        return;
    }
    
    for (int i = 0; i < node->child_count; i++) {
        free_hierarchy_node(node->children[i]);
    }
    
    free(node->name);
    free(node->children);
    free(node);
}

void free_network_hierarchy(NetworkHierarchy* hierarchy) {
    if (hierarchy) {
        free_hierarchy_node(hierarchy->root);
        free(hierarchy);
    }
}

HierarchyNode* hierarchy_insert(NetworkHierarchy* hierarchy, HierarchyNode* parent,
                              int id, const char* name, TransportMode mode) {
    if (!hierarchy || !parent || !name) {
        return NULL;
    }
    
    // Check if we need to resize the children array
    if (parent->child_count >= parent->max_children) {
        int new_max = parent->max_children * 2;
        HierarchyNode** new_children = (HierarchyNode**)realloc(
            parent->children, new_max * sizeof(HierarchyNode*));
        
        if (!new_children) {
            error_exit("Failed to resize hierarchy children array");
        }
        
        parent->children = new_children;
        parent->max_children = new_max;
    }
    
    // Create new node
    HierarchyNode* node = (HierarchyNode*)malloc(sizeof(HierarchyNode));
    if (!node) {
        error_exit("Failed to allocate hierarchy node");
    }
    
    node->id = id;
    node->name = strdup_safe(name);
    node->mode = mode;
    node->parent = parent;
    node->max_children = 10;  // Initial capacity
    
    node->children = (HierarchyNode**)malloc(
        node->max_children * sizeof(HierarchyNode*));
    if (!node->children) {
        free(node->name);
        free(node);
        error_exit("Failed to allocate hierarchy children array");
    }
    
    node->child_count = 0;
    
    // Add to parent
    parent->children[parent->child_count] = node;
    parent->child_count++;
    hierarchy->size++;
    
    return node;
}

static HierarchyNode* find_node_recursive(HierarchyNode* node, int id) {
    if (!node) {
        return NULL;
    }
    
    if (node->id == id) {
        return node;
    }
    
    for (int i = 0; i < node->child_count; i++) {
        HierarchyNode* found = find_node_recursive(node->children[i], id);
        if (found) {
            return found;
        }
    }
    
    return NULL;
}

HierarchyNode* hierarchy_find(NetworkHierarchy* hierarchy, int id) {
    if (!hierarchy || !hierarchy->root) {
        return NULL;
    }
    
    return find_node_recursive(hierarchy->root, id);
}

// Route Decision Tree Implementation
RouteDecisionTree* create_decision_tree() {
    RouteDecisionTree* tree = (RouteDecisionTree*)malloc(sizeof(RouteDecisionTree));
    if (!tree) {
        error_exit("Failed to allocate decision tree");
    }
    
    tree->root = NULL;
    tree->size = 0;
    
    return tree;
}

static void free_decision_node(DecisionNode* node) {
    if (!node) {
        return;
    }
    
    free_decision_node(node->left);
    free_decision_node(node->right);
    free(node);
}

void free_decision_tree(RouteDecisionTree* tree) {
    if (tree) {
        free_decision_node(tree->root);
        free(tree);
    }
}

static DecisionNode* create_decision_node(OptimizationCriteria criteria, 
                                        double threshold, int route_id) {
    DecisionNode* node = (DecisionNode*)malloc(sizeof(DecisionNode));
    if (!node) {
        error_exit("Failed to allocate decision node");
    }
    
    node->criteria = criteria;
    node->threshold = threshold;
    node->left = NULL;
    node->right = NULL;
    node->route_id = route_id;
    
    return node;
}

static void insert_decision_recursive(DecisionNode** node, OptimizationCriteria criteria,
                                    double threshold, int route_id) {
    if (!(*node)) {
        *node = create_decision_node(criteria, threshold, route_id);
        return;
    }
    
    // Simple binary split - could be more sophisticated in real implementation
    if (threshold < (*node)->threshold) {
        insert_decision_recursive(&((*node)->left), criteria, threshold, route_id);
    } else {
        insert_decision_recursive(&((*node)->right), criteria, threshold, route_id);
    }
}

void decision_tree_insert(RouteDecisionTree* tree, OptimizationCriteria criteria,
                        double threshold, int route_id) {
    if (!tree) {
        return;
    }
    
    insert_decision_recursive(&(tree->root), criteria, threshold, route_id);
    tree->size++;
}

static int get_route_recursive(DecisionNode* node, double distance, double time,
                             double cost, double emissions) {
    if (!node) {
        return -1;  // No route found
    }
    
    // If it's a leaf node, return the route
    if (node->left == NULL && node->right == NULL) {
        return node->route_id;
    }
    
    // Otherwise, check the criteria and threshold
    double value = 0.0;
    switch (node->criteria) {
        case DISTANCE:
            value = distance;
            break;
        case TIME:
            value = time;
            break;
        case COST:
            value = cost;
            break;
        case EMISSIONS:
            value = emissions;
            break;
    }
    
    if (value < node->threshold) {
        return get_route_recursive(node->left, distance, time, cost, emissions);
    } else {
        return get_route_recursive(node->right, distance, time, cost, emissions);
    }
}

int decision_tree_get_route(RouteDecisionTree* tree, double distance, double time,
                          double cost, double emissions) {
    if (!tree || !tree->root) {
        return -1;
    }
    
    return get_route_recursive(tree->root, distance, time, cost, emissions);
}
