#include <stdio.h>
#include <string.h>
#include "structures.c"
#include "acl.c"
#include "capability.c"

int main() {
    User users[MAX_USERS] = {
        {"Alice"}, {"Bob"}, {"Charlie"}, {"David"}, {"Eve"}
    };

    Resource resources[MAX_RESOURCES] = {
        {"File1"}, {"File2"}, {"File3"}, {"File4"}, {"File5"}
    };

    ACLControlledResource aclResources[MAX_RESOURCES];
    for (int i = 0; i < MAX_RESOURCES; i++) {
        aclResources[i].resource = resources[i];
        aclResources[i].aclCount = 0;
    }

    aclResources[0].entries[0] = (ACLEntry){"Alice", READ | WRITE};
    aclResources[0].entries[1] = (ACLEntry){"Bob", READ};
    aclResources[0].aclCount = 2;

    aclResources[1].entries[0] = (ACLEntry){"Charlie", READ | EXECUTE};
    aclResources[1].entries[1] = (ACLEntry){"David", WRITE};
    aclResources[1].aclCount = 2;

    aclResources[2].entries[0] = (ACLEntry){"Eve", READ | WRITE | EXECUTE};
    aclResources[2].aclCount = 1;

    aclResources[3].entries[0] = (ACLEntry){"Alice", READ};
    aclResources[3].entries[1] = (ACLEntry){"Eve", WRITE | EXECUTE};
    aclResources[3].aclCount = 2;

    aclResources[4].entries[0] = (ACLEntry){"Bob", READ | WRITE};
    aclResources[4].aclCount = 1;

    CapabilityUser capabilityUsers[MAX_USERS];
    for (int i = 0; i < MAX_USERS; i++) {
        strcpy(capabilityUsers[i].username, users[i].name);
        capabilityUsers[i].capabilityCount = 0;
    }

    capabilityUsers[0].capabilities[0] = (Capability){"File1", READ | WRITE};
    capabilityUsers[0].capabilities[1] = (Capability){"File3", READ};
    capabilityUsers[0].capabilityCount = 2;

    capabilityUsers[1].capabilities[0] = (Capability){"File4", READ | WRITE};
    capabilityUsers[1].capabilities[1] = (Capability){"File5", EXECUTE};
    capabilityUsers[1].capabilityCount = 2;

    capabilityUsers[2].capabilities[0] = (Capability){"File2", READ | EXECUTE};
    capabilityUsers[2].capabilityCount = 1;

    capabilityUsers[3].capabilities[0] = (Capability){"File1", WRITE};
    capabilityUsers[3].capabilities[1] = (Capability){"File5", READ};
    capabilityUsers[3].capabilityCount = 2;

    capabilityUsers[4].capabilities[0] = (Capability){"File3", READ | WRITE | EXECUTE};
    capabilityUsers[4].capabilityCount = 1;

    printf("\n--- Testing ACL Access ---\n");
    checkACLAccess(&aclResources[0], "Alice", READ);
    checkACLAccess(&aclResources[0], "Bob", WRITE);
    checkACLAccess(&aclResources[1], "Charlie", EXECUTE);
    checkACLAccess(&aclResources[3], "Eve", EXECUTE);
    checkACLAccess(&aclResources[2], "Bob", READ);
    checkACLAccess(&aclResources[4], "Eve", READ);

    printf("\n--- Testing Capability Access ---\n");
    checkCapabilityAccess(&capabilityUsers[0], "File1", WRITE);
    checkCapabilityAccess(&capabilityUsers[1], "File5", EXECUTE);
    checkCapabilityAccess(&capabilityUsers[2], "File2", READ);
    checkCapabilityAccess(&capabilityUsers[3], "File5", READ);
    checkCapabilityAccess(&capabilityUsers[4], "File3", EXECUTE);
    checkCapabilityAccess(&capabilityUsers[0], "File4", WRITE);

    return 0;
}
