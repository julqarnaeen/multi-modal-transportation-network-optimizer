#ifndef COMMON_H
#define COMMON_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <limits.h>
#include <float.h>

// Common enums and definitions
typedef enum {
    ROAD,
    RAIL,
    WATERWAY,
    AIR
} TransportMode;

typedef enum {
    DISTANCE,
    TIME,
    COST,
    EMISSIONS
} OptimizationCriteria;

// Common utility functions
void error_exit(const char* message);
char* strdup_safe(const char* str);

#endif // COMMON_H
