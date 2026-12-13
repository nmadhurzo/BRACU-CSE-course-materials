#include <stdio.h>
#include <unistd.h>
#include <sys/wait.h>

int main() {
    int size;
    printf("Enter the number of elements: ");
    scanf("%d", &size);

    int array[size];
    printf("Enter %d numbers: ", size);
    for (int i = 0; i < size; i++) {
        scanf("%d", &array[i]);
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("Error: fork failed");
        return 1;
    }

    if (pid == 0) {
        for (int i = 0; i < size - 1; i++) {
            for (int j = i + 1; j < size; j++) {
                if (array[i] < array[j]) {
                    int temp = array[i];
                    array[i] = array[j];
                    array[j] = temp;
                }
            }
        }
        printf("Child process sorted array: ");
        for (int i = 0; i < size; i++) {
            printf("%d ", array[i]);
        }
        printf("\n");
        return 0;
    } else {
        wait(NULL);
        printf("Parent process odd/even status:\n");
        for (int i = 0; i < size; i++) {
            if (array[i] % 2 == 0)
                printf("%d is even\n", array[i]);
            else
                printf("%d is odd\n", array[i]);
        }
    }

    return 0;
}
