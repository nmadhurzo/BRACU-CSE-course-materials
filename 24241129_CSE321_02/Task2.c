#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include <time.h>

int max_students = 10;
int lobby_capacity = 3;
int in_lobby = 0;
int total_done = 0;

pthread_mutex_t lock_var;
sem_t sem_students;
sem_t sem_consultant;

void* fn_student(void* arg);
void* fn_consultant(void* arg);

int main() {
    srand(time(NULL));

    pthread_t consultant_tid;
    pthread_t student_tid[max_students];

    pthread_mutex_init(&lock_var, NULL);
    sem_init(&sem_students, 0, 0);
    sem_init(&sem_consultant, 0, 0);

    pthread_create(&consultant_tid, NULL, fn_consultant, NULL);

    for (int i = 0; i < max_students; i++) {
        pthread_create(&student_tid[i], NULL, fn_student, (void*)(long)i);
        sleep(rand() % 3 +1); // 1-3 seconds between arrivals,less time will create no seats for students
    }

    for (int i = 0; i < max_students; i++) {
        pthread_join(student_tid[i], NULL);
    }

    sem_post(&sem_students);
    pthread_join(consultant_tid, NULL);

    pthread_mutex_destroy(&lock_var);
    sem_destroy(&sem_students);
    sem_destroy(&sem_consultant);

    return 0;
}

void* fn_student(void* arg) {
    int sid = (long)arg;

    pthread_mutex_lock(&lock_var);
    if (in_lobby < lobby_capacity) {
        in_lobby++;
        printf("Student %d started waiting for consultation\n", sid);
        printf("Number of students now waiting: %d\n", in_lobby);

        sem_post(&sem_students);
        pthread_mutex_unlock(&lock_var);

        sem_wait(&sem_consultant);
        printf("Student %d is getting consultation\n", sid);
        sleep(rand() % 3+1); // consultation time 0-3 sec
        printf("Student %d finished getting consultation and left\n", sid);

        pthread_mutex_lock(&lock_var);
        total_done++;
        printf("Number of served students: %d\n", total_done);
        pthread_mutex_unlock(&lock_var);
    } else {
        total_done++;
        printf("No chairs remaining in lobby. Student %d leaving...\n", sid);
        printf("Student %d finished getting consultation and left\n", sid);
        pthread_mutex_unlock(&lock_var);
    }

    return NULL;
}

void* fn_consultant(void* arg) {
    while (total_done < max_students) {
        sem_wait(&sem_students);
        if (total_done >= max_students) break;

        pthread_mutex_lock(&lock_var);
        if (in_lobby > 0) {
            in_lobby--;
            printf("A waiting student started getting consultation\n");
            printf("Number of students now waiting: %d\n", in_lobby);
            printf("ST giving consultation\n");
            pthread_mutex_unlock(&lock_var);

            sem_post(&sem_consultant);
            sleep(rand() % 3 + 1); // consultant busy 1-3 sec
        } else {
            pthread_mutex_unlock(&lock_var);
        }
    }
    return NULL;
}