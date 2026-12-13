#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    pid_t process_A, process_B;

    process_A = fork();

    if (process_A < 0) {
        perror("Fork Failed");
        return 0;
    }

    if (process_A == 0) {
        process_B = fork();

        if (process_B < 0) {
            perror("Fork Failed");
            return 0;
        }

        if (process_B == 0) {
            printf("I am grandchild\n");
            return 0;
        } else {
            wait(NULL);
            printf("I am child\n");
            return 0;
        }
    } else {
        wait(NULL);
        printf("I am parent\n");
    }

    return 0;
}
