#define _POSIX_C_SOURCE 200809L
#include <signal.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <time.h>
#include <unistd.h>

static pid_t spawn_server(char **args) {
    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        exit(1);
    }
    if (pid == 0) {
        execvp("cserver", args);
        perror("execl");
        fprintf(stderr, "cserver bin not found in PATH\n");
        _exit(1);
    }
    return pid;
}

int main(int argc, char **argv) {
    if(argc < 1){
        printf("Enter the .html file\n");
        return 1;
    }
    if(argc > 2){
        printf("Enter one arg\n");
        return 1;
    }
    char *watch_file = argv[1];
    struct stat st;

    if (stat(watch_file, &st) != 0) {
        perror("stat");
        return 1;
    }
    char *args[] = {"./cserver", watch_file, NULL};

    time_t last_mtime = st.st_mtime;
    pid_t child = spawn_server(args);

    struct timespec delay = { .tv_sec = 0, .tv_nsec = 500 * 1000 * 1000L }; // 500ms

    while (1) {
        nanosleep(&delay, NULL);
        if (stat(watch_file, &st) == 0 && st.st_mtime != last_mtime) {
            last_mtime = st.st_mtime;
            printf("[watcher] %s changed. Reboot server...\n", watch_file);
            fflush(stdout);

            kill(child, SIGTERM);
            waitpid(child, NULL, 0);
            child = spawn_server(args);
        }
    }
}
