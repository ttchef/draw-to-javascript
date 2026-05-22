#ifndef PORTAL_FILE_DIALOG_H
#define PORTAL_FILE_DIALOG_H

// Open file dialog using xdg-desktop-portal compatible tools
// Returns a heap-allocated string that must be freed by the caller, or NULL on cancel/error
char* portal_open_file_dialog(const char* title, const char* filters);

// Save file dialog using xdg-desktop-portal compatible tools
// Returns a heap-allocated string that must be freed by the caller, or NULL on cancel/error
char* portal_save_file_dialog(const char* title, const char* default_name, const char* filters);

#endif // PORTAL_FILE_DIALOG_H