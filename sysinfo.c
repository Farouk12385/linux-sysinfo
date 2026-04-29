#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

void run_command(int i) {
    switch(i) {
        case 0:
            printf("=== KERNEL INFO (uname) ===\n");
            execlp("uname", "uname", "-a", NULL);
            break;

        case 1:
            printf("\n=== SYSTEM UPTIME ===\n");
            execlp("uptime", "uptime", NULL);
            break;

        case 2:
            printf("\n=== DISK USAGE ===\n");
            execlp("df", "df", "-h", NULL);
            break;

        case 3:
            printf("\n=== MEMORY USAGE ===\n");
            execlp("free", "free", "-h", NULL);
            break;
    }

    // لو exec فشل
    perror("exec failed");
    exit(1);
}

int main() {
    pid_t pids[4];

    for (int i = 0; i < 4; i++) {
        pids[i] = fork();

        if (pids[i] < 0) {
            perror("fork failed");
            exit(1);
        }

        if (pids[i] == 0) {
            // child process
            run_command(i);
        }
    }

    // parent waits for all children
    for (int i = 0; i < 4; i++) {
        int status;
        waitpid(pids[i], &status, 0);

        if (WIFEXITED(status)) {
            printf("\nChild %d exited with status %d\n", i, WEXITSTATUS(status));
        } else {
            printf("\nChild %d terminated abnormally\n", i);
        }
    }

    printf("\n=== ALL PROCESSES COMPLETED ===\n");

    return 0;
}
