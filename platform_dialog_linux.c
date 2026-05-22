#ifdef __linux__

#include "platform_dialog.h"
#include <stdlib.h>
#include <string.h>

// External declarations from portal_file_dialog.c
extern char* portal_open_file_dialog(const char* title, const char* filters);
extern char* portal_save_file_dialog(const char* title, const char* default_name, const char* filters);

char* platform_open_file_dialog(const char* title, const char* filters) {
    if (!title || !filters) return NULL;

    char* result = portal_open_file_dialog(title, filters);
    if (result) {
        char* allocated_result = malloc(strlen(result) + 1);
        strcpy(allocated_result, result);
        return allocated_result;
    }
    return NULL;
}

char* platform_save_file_dialog(const char* title, const char* default_name, const char* filters) {
    if (!title || !filters) return NULL;

    char* result = portal_save_file_dialog(title, default_name, filters);
    if (result) {
        char* allocated_result = malloc(strlen(result) + 1);
        strcpy(allocated_result, result);
        return allocated_result;
    }
    return NULL;
}

#endif // __linux__