#include <stdio.h>
#include <string.h>
#include "structures.c"
#include "utils.c"

void checkCapabilityAccess(CapabilityUser *user, const char *resourceName, int perm) {
    for (int i = 0; i < user->capabilityCount; i++) {
        if (strcmp(user->capabilities[i].resourceName, resourceName) == 0) {
            if (hasPermission(user->capabilities[i].permissions, perm)) {
                printf("Capability Check: User %s requests ", user->username);
                printPermissions(perm);
                printf("on %s: Access GRANTED\n", resourceName);
            } else {
                printf("Capability Check: User %s requests ", user->username);
                printPermissions(perm);
                printf("on %s: Access DENIED\n", resourceName);
            }
            return;
        }
    }
    printf("Capability Check: User %s has NO capability for %s: Access DENIED\n",
           user->username, resourceName);
}
