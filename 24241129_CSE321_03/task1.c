#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <sys/wait.h>

struct shared {
    char sel[100];
    int  b;
};

static int read_int_line(void) {
    char line[128];
    if (!fgets(line, sizeof(line), stdin)) return 0;
    return atoi(line);
}

int main(void) {
    int fd[2];
    if (pipe(fd) == -1) {
        perror("pipe");
        return 1;
    }
    key_t key = ftok(".", 'B');
    if (key == -1) { perror("ftok"); return 1; }
    int shmid = shmget(key, sizeof(struct shared), IPC_CREAT | 0666);
    if (shmid == -1) { perror("shmget"); return 1; }
    struct shared *sh = (struct shared *)shmat(shmid, NULL, 0);
    if (sh == (void *)-1) { perror("shmat"); return 1; }
    printf("Provide Your Input From Given Options:\n");
    printf("1. Type a to Add Money\n");
    printf("2. Type w to Withdraw Money\n");
    printf("3. Type c to Check Balance\n");

    char line[128];
    if (!fgets(line, sizeof(line), stdin)) {
        fprintf(stderr, "Input error\n");
        shmdt(sh);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    }

    char sel = '\0';
    for (size_t i = 0; line[i]; ++i) {
        if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n' && line[i] != '\r') {
            sel = line[i];
            break;
        }
    }
    if (sel == '\0') sel = ' '; 

    sh->sel[0] = sel;
    sh->sel[1] = '\0';
    sh->b = 1000;

    printf("\nYour selection: %c\n\n", sel);

    pid_t pid = fork();
    if (pid < 0) {
        perror("fork");
        shmdt(sh);
        shmctl(shmid, IPC_RMID, NULL);
        return 1;
    } else if (pid == 0) {
        // Child: opr
        close(fd[0]); 

        if (sh->sel[0] == 'a') {
            printf("Enter amount to be added:\n");
            int amt = read_int_line();
            if (amt > 0) {
                sh->b += amt;
                printf("Balance added successfully\n");
                printf("Updated balance after addition:\n%d\n", sh->b);
            } else {
                printf("Adding failed, Invalid amount\n");
            }
        } else if (sh->sel[0] == 'w') {
            printf("Enter amount to be withdrawn:\n");
            int amt = read_int_line();
            if (amt > 0 && amt < sh->b) {
                sh->b -= amt;
                printf("Balance withdrawn successfully\n");
                printf("Updated balance after withdrawal:\n%d\n", sh->b);
            } else {
                printf("Withdrawal failed, Invalid amount\n");
            }
        } else if (sh->sel[0] == 'c') {
            printf("Your current balance is:\n%d\n", sh->b);
        } else {
            printf("Invalid selection\n");
        }

        const char *msg = "Thank you for using\n";
        (void)write(fd[1], msg, strlen(msg));
        close(fd[1]);

        shmdt(sh);
        _exit(0);
    } else {
        waitpid(pid, NULL, 0);
        close(fd[1]);
        char buff[128] = {0};
        ssize_t n = read(fd[0], buff, sizeof(buff) - 1);
        if (n > 0) {
            printf("%s", buff);
        }
        close(fd[0]);

        shmdt(sh);
        shmctl(shmid, IPC_RMID, NULL); 
    }
    return 0;
}
