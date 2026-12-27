/* The set of groups a manager walks, at 0x10616290.  Only the fields the
 * code reaches are written; the names are descriptive. */
#ifndef EU_MANAGER_GROUPS_H
#define EU_MANAGER_GROUPS_H

struct Holder;
struct Slot32 {
    char pad_0[6];
    unsigned short id;
    char pad_8[0x14];
    Holder *holder;
};
struct Groups {
    unsigned *members;
};
struct Member {
    char pad_0[0xc];
    unsigned flags;
};
struct Manager {
    float time;
    char pad_4[0x14];
    unsigned slot_count;
    char pad_1c[4];
    struct GroupList *list;
    Slot32 *slots;
    char pad_28[0xc];
    Member *members;
    char pad_38[0x888];
    int ids[50];
    int handles[50];
    int count;
};
struct GroupList {
    char pad_0[8];
    unsigned count;
};
extern Manager g_10616290;
#endif
