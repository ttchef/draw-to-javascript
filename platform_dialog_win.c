#ifdef _WIN32

#include "platform_dialog.h"
#include "libtinyfiledialogs/tinyfiledialogs.h"
#include <stdlib.h>
#include <string.h>

char* platform_open_file_dialog(const char* title, const char* filters) {
    if (!title || !filters) return NULL;

    // Parse filters for tinyfiledialogs
    // Expected format: "Description1|*.ext1;*.ext2|Description2|*.ext3"
    // For tinyfiledialogs, we need to count filter pairs and separate them

    int filter_count = 0;
    const char* p = filters;
    while (*p) {
        if (*p == '|') filter_count++;
        p++;
    }
    filter_count = (filter_count + 1) / 2; // Each filter has description + pattern

    if (filter_count == 0) return NULL;

    // Allocate arrays for filter patterns and descriptions
    const char** filter_patterns = malloc(filter_count * sizeof(const char*));
    char* filter_desc = malloc(strlen(filters) + 1);
    strcpy(filter_desc, filters);

    // Convert format for tinyfiledialogs
    int current_filter = 0;
    char* token = strtok(filter_desc, "|");
    char* description = NULL;

    while (token != NULL && current_filter < filter_count) {
        if (current_filter % 2 == 0) {
            description = token;
        } else {
            filter_patterns[current_filter / 2] = token;
        }
        token = strtok(NULL, "|");
        current_filter++;
    }

    // Open file dialog
    char* result = tinyfd_openFileDialog(
        title,
        "",
        filter_count,
        filter_patterns,
        description,
        0
    );

    free(filter_patterns);
    free(filter_desc);

    if (result) {
        char* allocated_result = malloc(strlen(result) + 1);
        strcpy(allocated_result, result);
        return allocated_result;
    }

    return NULL;
}

char* platform_save_file_dialog(const char* title, const char* default_name, const char* filters) {
    if (!title || !filters) return NULL;

    // Parse filters for tinyfiledialogs
    int filter_count = 0;
    const char* p = filters;
    while (*p) {
        if (*p == '|') filter_count++;
        p++;
    }
    filter_count = (filter_count + 1) / 2;

    if (filter_count == 0) return NULL;

    const char** filter_patterns = malloc(filter_count * sizeof(const char*));
    char* filter_desc = malloc(strlen(filters) + 1);
    strcpy(filter_desc, filters);

    int current_filter = 0;
    char* token = strtok(filter_desc, "|");
    char* description = NULL;

    while (token != NULL && current_filter < filter_count) {
        if (current_filter % 2 == 0) {
            description = token;
        } else {
            filter_patterns[current_filter / 2] = token;
        }
        token = strtok(NULL, "|");
        current_filter++;
    }

    char* result = tinyfd_saveFileDialog(
        title,
        default_name ? default_name : "",
        filter_count,
        filter_patterns,
        description
    );

    free(filter_patterns);
    free(filter_desc);

    if (result) {
        char* allocated_result = malloc(strlen(result) + 1);
        strcpy(allocated_result, result);
        return allocated_result;
    }

    return NULL;
}

#endif // _WIN32