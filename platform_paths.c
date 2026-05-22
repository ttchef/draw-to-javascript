#include "platform_paths.h"
#include <raylib.h>
#include <stdlib.h>
#include <string.h>

#ifdef _WIN32
#define PATH_SEPARATOR "\\"
#else
#define PATH_SEPARATOR "/"
#endif

static char* resource_base_path = NULL;

void init_resource_paths(void) {
    if (resource_base_path) return;

    // Get the application directory
    const char* app_dir = GetApplicationDirectory();

    // Calculate base resource path
    size_t base_len = strlen(app_dir) + strlen("res") + 2;
    resource_base_path = (char*)malloc(base_len);
    strcpy(resource_base_path, app_dir);

    // Ensure path ends with separator
    size_t len = strlen(resource_base_path);
    if (len > 0 && resource_base_path[len - 1] != PATH_SEPARATOR[0]) {
        strcat(resource_base_path, PATH_SEPARATOR);
    }
    strcat(resource_base_path, "res");
    strcat(resource_base_path, PATH_SEPARATOR);
}

const char* get_resource_path(const char* relative_path) {
    if (!resource_base_path) {
        init_resource_paths();
    }

    if (!relative_path) return resource_base_path;

    // Combine base path with relative path
    size_t full_len = strlen(resource_base_path) + strlen(relative_path) + 1;
    char* full_path = (char*)malloc(full_len);
    strcpy(full_path, resource_base_path);
    strcat(full_path, relative_path);

    return full_path; // Note: caller should free this, but for simplicity in current usage
}