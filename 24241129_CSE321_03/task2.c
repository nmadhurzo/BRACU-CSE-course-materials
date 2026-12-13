#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/ipc.h>
#include <sys/msg.h>
#include <sys/wait.h>

struct msg {
    long int type;   
    char txt[6];     
};

#define T_LOGIN_TO_OTP   1
#define T_OTP_TO_LOGIN   2
#define T_OTP_TO_MAIL    3
#define T_MAIL_TO_LOGIN  4

int main(void) {
    key_t key = ftok(".", 'M');
    if (key == -1) { perror("ftok"); return 1; }
    int qid = msgget(key, IPC_CREAT | 0666);
    if (qid == -1) { perror("msgget"); return 1; }

  
    printf("Please enter the workspace name:\n");

    char ws[128];
    if (!fgets(ws, sizeof(ws), stdin)) {
        fprintf(stderr, "Input error\n");
        msgctl(qid, IPC_RMID, NULL);
        return 1;
    }
 
    ws[strcspn(ws, "\r\n")] = 0;

    if (strcmp(ws, "cse321") != 0) {
        printf("Invalid workspace name\n");
        msgctl(qid, IPC_RMID, NULL);
        return 0;
    }

    struct msg m = {0};
    m.type = T_LOGIN_TO_OTP;
   
    strncpy(m.txt, "ok", sizeof(m.txt)-1);

    if (msgsnd(qid, &m, sizeof(m.txt), 0) == -1) {
        perror("msgsnd login->otp");
        msgctl(qid, IPC_RMID, NULL);
        return 1;
    }
    printf("Workspace name sent to otp generator from log in: %s\n\n", ws);

    pid_t pid_otp = fork();
    if (pid_otp < 0) {
        perror("fork");
        msgctl(qid, IPC_RMID, NULL);
        return 1;
    } else if (pid_otp == 0) {
        
        struct msg r = {0};

       
        if (msgrcv(qid, &r, sizeof(r.txt), T_LOGIN_TO_OTP, 0) == -1) {
            perror("msgrcv otp<-login");
            _exit(1);
        }
        printf("OTP generator received workspace name from log in: cse321\n\n");

     
        struct msg s = {0};
        snprintf(s.txt, sizeof(s.txt), "%d", (int)getpid());

        
        s.type = T_OTP_TO_LOGIN;
        if (msgsnd(qid, &s, sizeof(s.txt), 0) == -1) {
            perror("msgsnd otp->login");
            _exit(1);
        }
        printf("OTP sent to log in from OTP generator: %s\n", s.txt);

       
        s.type = T_OTP_TO_MAIL;
        if (msgsnd(qid, &s, sizeof(s.txt), 0) == -1) {
            perror("msgsnd otp->mail");
            _exit(1);
        }
        printf("OTP sent to mail from OTP generator: %s\n", s.txt);

     
        pid_t pid_mail = fork();
        if (pid_mail < 0) {
            perror("fork mail");
            _exit(1);
        } else if (pid_mail == 0) {
           
            struct msg rm = {0};
            if (msgrcv(qid, &rm, sizeof(rm.txt), T_OTP_TO_MAIL, 0) == -1) {
                perror("msgrcv mail<-otp");
                _exit(1);
            }
            printf("Mail received OTP from OTP generator: %s\n", rm.txt);

         
            rm.type = T_MAIL_TO_LOGIN;
            if (msgsnd(qid, &rm, sizeof(rm.txt), 0) == -1) {
                perror("msgsnd mail->login");
                _exit(1);
            }
            printf("OTP sent to log in from mail: %s\n", rm.txt);
            _exit(0);
        } else {
      
            waitpid(pid_mail, NULL, 0);
            _exit(0);
        }
    } else {
        waitpid(pid_otp, NULL, 0);

        struct msg r1 = {0}, r2 = {0};
        if (msgrcv(qid, &r1, sizeof(r1.txt), T_OTP_TO_LOGIN, 0) == -1) {
            perror("msgrcv login<-otp");
            msgctl(qid, IPC_RMID, NULL);
            return 1;
        }
        printf("Log in received OTP from OTP generator: %s\n", r1.txt);

        if (msgrcv(qid, &r2, sizeof(r2.txt), T_MAIL_TO_LOGIN, 0) == -1) {
            perror("msgrcv login<-mail");
            msgctl(qid, IPC_RMID, NULL);
            return 1;
        }
        printf("Log in received OTP from mail: %s\n", r2.txt);

        if (strncmp(r1.txt, r2.txt, sizeof(r1.txt)) == 0) {
            printf("OTP Verified\n");
        } else {
            printf("OTP Incorrect\n");
        }
        msgctl(qid, IPC_RMID, NULL);
    }

    return 0;
}
