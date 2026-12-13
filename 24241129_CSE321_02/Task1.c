#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
void *make_fibonacci(void *arg);
void *find_in_fibonacci(void *arg);
int term_limit;           
long long int *fib_array;         
int search_count;   
int *search_list;         

int main() {
    pthread_t t_generate, t_search;

    printf("Enter the term of fibonacci sequence:\n");
    scanf("%d", &term_limit);

    printf("How many numbers you are willing to search?:\n");
    scanf("%d", &search_count);

    search_list = (int *)malloc(search_count * sizeof(int));
    if (search_list == NULL) {
        perror("Memory allocation failed");
        exit(1);
    }

    for (int i = 0; i < search_count; i++) {
        printf("Enter search %d:\n", i + 1);
        scanf("%d", &search_list[i]);
    }
    pthread_create(&t_generate, NULL, make_fibonacci, NULL);
    pthread_join(t_generate, NULL);

    pthread_create(&t_search, NULL, find_in_fibonacci, NULL);
    pthread_join(t_search, NULL);

    free(fib_array);
    free(search_list);

    return 0;
}

void *make_fibonacci(void *arg) {
    fib_array = (int *)malloc((term_limit + 1) * sizeof(int));
    if (fib_array == NULL) {
        perror("Memory allocation failed");
        exit(1);
    }

    if (term_limit >= 0) fib_array[0] = 0;
    if (term_limit >= 1) fib_array[1] = 1;

    for (int i = 2; i <= term_limit; i++) {
        fib_array[i] = fib_array[i - 1] + fib_array[i - 2];
    }

    for (int i = 0; i <= term_limit; i++) {
        printf("a[%d] = %lld\n", i, fib_array[i]);
    }

    pthread_exit(NULL);
}

void *find_in_fibonacci(void *arg) {
    for (int i = 0; i < search_count; i++) {
        int idx = search_list[i];
        if (idx >= 0 && idx <= term_limit) {
            printf("result of search #%d = %lld\n", i + 1, fib_array[idx]);
        } else {
            printf("result of search #%d = -1\n", i + 1);
        }
    }
    pthread_exit(NULL);
}