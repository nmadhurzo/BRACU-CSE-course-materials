#include <stdio.h>
#include "structures.c"

void printPermissions(int perm) {
    if (perm & READ) printf("READ ");
    if (perm & WRITE) printf("WRITE ");
    if (perm & EXECUTE) printf("EXECUTE ");
}

int hasPermission(int userPerm, int requiredPerm) {
    return (userPerm & requiredPerm) == requiredPerm;
}
