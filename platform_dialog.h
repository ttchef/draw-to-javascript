#ifndef PLATFORM_DIALOG_H
#define PLATFORM_DIALOG_H

#include <stddef.h>

// Platform abstraction for file dialogs
// These functions return a string that must be freed by the caller
char* platform_open_file_dialog(const char* title, const char* filters);
char* platform_save_file_dialog(const char* title, const char* default_name, const char* filters);

#endif // PLATFORM_DIALOG_H