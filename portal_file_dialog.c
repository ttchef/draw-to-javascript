#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

static char* call_zenity(const char* zenity_args) {
    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("pipe");
        return NULL;
    }

    pid_t pid = fork();
    if (pid == -1) {
        perror("fork");
        close(pipefd[0]);
        close(pipefd[1]);
        return NULL;
    }

    if (pid == 0) {
        close(pipefd[0]);
        dup2(pipefd[1], STDOUT_FILENO); 
        close(pipefd[1]);

        execlp("zenity", "zenity", "--file-selection", zenity_args, NULL);

        execlp("kdialog", "kdialog", "--getopenfilename", NULL);

        _exit(1);
    } else { 
        close(pipefd[1]); 

        char buffer[4096];
        ssize_t bytes_read = read(pipefd[0], buffer, sizeof(buffer) - 1);
        close(pipefd[0]);

        int status;
        waitpid(pid, &status, 0);

        if (bytes_read > 0 && WIFEXITED(status) && WEXITSTATUS(status) == 0) {
            buffer[bytes_read] = '\0';

            while (bytes_read > 0 && (buffer[bytes_read - 1] == '\n' || buffer[bytes_read - 1] == '\r')) {
                buffer[--bytes_read] = '\0';
            }

            return strdup(buffer);
        }
    }

    return NULL;
}

char* portal_open_file_dialog(const char* title, const char* filters) {
    char args[512];
    snprintf(args, sizeof(args), "--title=%s", title);

    if (filters && strstr(filters, "*.png")) {
        strncat(args, " --file-filter=Images | *.png *.jpg *.jpeg *.bmp", sizeof(args) - strlen(args) - 1);
    } else if (filters && strstr(filters, "*.txt")) {
        strncat(args, " --file-filter=Text Files | *.txt *.js", sizeof(args) - strlen(args) - 1);
    }

    return call_zenity(args);
}

char* portal_save_file_dialog(const char* title, const char* default_name, const char* filters) {
    char args[512];
    snprintf(args, sizeof(args), "--title=%s --save --confirm-overwrite", title);

    if (default_name && strlen(default_name) > 0) {
        strncat(args, " --filename=", sizeof(args) - strlen(args) - 1);
        strncat(args, default_name, sizeof(args) - strlen(args) - 1);
    }

    if (filters && strstr(filters, "*.png")) {
        strncat(args, " --file-filter=PNG Images | *.png", sizeof(args) - strlen(args) - 1);
    } else if (filters && strstr(filters, "*.txt")) {
        strncat(args, " --file-filter=Text Files | *.txt *.js", sizeof(args) - strlen(args) - 1);
    }

    return call_zenity(args);
}
