#include "../include/common.h"

// Utility function to exit with error message
void error_exit(const char* message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(EXIT_FAILURE);
}

// Safe string duplication function
char* strdup_safe(const char* str) {
    if (str == NULL) {
        return NULL;
    }
    
    char* new_str = (char*)malloc(strlen(str) + 1);
    if (new_str == NULL) {
        error_exit("Memory allocation failed");
    }
    
    strcpy(new_str, str);
    return new_str;
}
