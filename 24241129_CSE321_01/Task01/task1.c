#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argCount, char *argList[]) {
    if (argCount != 2) {
        printf("Format: %s output_file.txt\n", argList[0]);
        return 1;
    }

    FILE *fp = fopen(argList[1], "a");
    if (fp == NULL) {
        perror("Cannot open file");
        return 1;
    }

    char textLine[1024];

    printf("Type text to save (type -1 to finish):\n");

    while (1) {
        printf("Input: ");
        fgets(textLine, sizeof(textLine), stdin);

        textLine[strcspn(textLine, "\n")] = '\0';

        if (strcmp(textLine, "-1") == 0) {
            break;
        }

        fprintf(fp, "%s\n", textLine);
    }

    fclose(fp);
    printf("Saved successfully to '%s'.\n", argList[1]);
    return 0;
}
