
#ifndef STRUCTURES_INCLUDED
#define STRUCTURES_INCLUDED

#define MAX_USERS 5
#define MAX_RESOURCES 5
#define MAX_NAME_LEN 20

typedef enum {
    READ = 1,    
    WRITE = 2,   
    EXECUTE = 4  
} Permission;

typedef struct {
    char name[MAX_NAME_LEN];
} User;

typedef struct {
    char name[MAX_NAME_LEN];
} Resource;

typedef struct {
    char username[MAX_NAME_LEN];
    int permissions;
} ACLEntry;

typedef struct {
    Resource resource;
    ACLEntry entries[MAX_USERS];
    int aclCount;
} ACLControlledResource;

typedef struct {
    char resourceName[MAX_NAME_LEN];
    int permissions;
} Capability;

typedef struct {
    char username[MAX_NAME_LEN];
    Capability capabilities[MAX_RESOURCES];
    int capabilityCount;
} CapabilityUser;

#endif
