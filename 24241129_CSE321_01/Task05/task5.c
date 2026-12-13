#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t child_pid, gc1, gc2, gc3;

    printf("1. Parent process ID: %d\n", getpid());

    child_pid = fork(); 
    if (child_pid < 0) {
        perror("fork failed");
        return 1;
    }

    if (child_pid == 0) {
        printf("2. Child process ID: %d\n", getpid());
        gc1 = fork();
        if (gc1 == 0) {
            printf("3. Grand Child process ID: %d\n", getpid());
            return 0;
        }
        wait(NULL); 
        gc2 = fork();
        if (gc2 == 0) {
            printf("4. Grand Child process ID: %d\n", getpid());
            return 0;
        }
        wait(NULL);
        gc3 = fork();
        if (gc3 == 0) {
            printf("5. Grand Child process ID: %d\n", getpid());
            return 0;
        }
        wait(NULL); 
    } else {
        wait(NULL);
    }
    return 0;
}