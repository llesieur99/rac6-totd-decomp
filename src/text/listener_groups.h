#ifndef LISTENER_GROUPS_H
#define LISTENER_GROUPS_H
typedef unsigned long long Handle;
typedef struct { char pad[8496]; Handle handle; char tail[152]; } Group;
typedef struct Listener Listener;
typedef struct { char pad[8]; void (*notify)(Listener *, void *); } ListenerTable;
struct Listener { ListenerTable *table; Listener *next; };
typedef struct {
    char pad[4];
    Group *items[4];
    int index[4];
    int count;
    Listener *head;
} Manager;
#endif
