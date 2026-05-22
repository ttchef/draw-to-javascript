#ifndef PORTAL_FILE_DIALOG_H
#define PORTAL_FILE_DIALOG_H

char* portal_open_file_dialog(const char* title, const char* filters);

char* portal_save_file_dialog(const char* title, const char* default_name, const char* filters);

#endif // PORTAL_FILE_DIALOG_H
