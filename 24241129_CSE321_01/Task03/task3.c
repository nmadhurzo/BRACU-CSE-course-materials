#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/mman.h>
#include <sys/types.h>
int main() {
    int *process_count = mmap(NULL, sizeof(int), PROT_READ | PROT_WRITE,
                              MAP_SHARED | MAP_ANONYMOUS, -1, 0);
    if (process_count == MAP_FAILED) {
        perror("mmap");
        exit(1);
    }
    *process_count = 1; 

    pid_t a, b, c;
    a = fork();
    b = fork();
    c = fork();
    if (a > 0 && b > 0 && c > 0) {
        while (wait(NULL) > 0);
        printf("Total processes created: %d\n", *process_count);
    } else {
        (*process_count)++;

        if (getpid() % 2 == 1) {
            printf("Child PID %d is odd \E2\86\92 creating extra child...\n", getpid());
            pid_t extra = fork();
            if (extra < 0) {
                perror("fork");
                exit(1);
            }
            if (extra == 0) {
                (*process_count)++;
            }
        }
    }

    munmap(process_count, sizeof(int));
    return 0;
}