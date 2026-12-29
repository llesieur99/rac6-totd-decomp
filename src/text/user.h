/* The object of the class whose vtable is at 0x008441D8, and of the
 * class at 0x00844150 derived from it: it keeps the clues a level offers
 * (`choices`) and who holds each one taken (`claims`). */
#ifndef CLUE_USER_H
#define CLUE_USER_H
typedef unsigned char u8;

struct Handle {
    unsigned long long v;
    bool operator==(const Handle &o) const { return v == o.v; }
};

struct __attribute__((aligned(16))) Vec { float x, y, z, w; };

struct Choice { int id; float weight; };
struct Claim { Handle user; int id; Claim() {} };

struct Unit;
struct UnitTable { char pad_0[60]; bool (*gone)(Unit *); };
struct Unit { UnitTable *table; };
struct Node {
    char pad_0[0x30];
    Vec pos;
    Unit *unit;
    char pad_44[4];
    Handle handle;
    char pad_50[0x14];
    unsigned key;
    unsigned flags; char pad_6c[0x114];
};
struct Actor { char pad_0[0x14]; Node *body; };

struct User;
struct UserTable {
    char pad_0[56];
    int (*choose)(User *, Actor *, Vec);
    float (*weigh)(User *, Actor *, Vec, Choice *);
};
struct User {
    UserTable *table;
    int f_4;
    char pad_8[0xC];
    int group;
    Choice choices[64];
    Claim claims[64];
    u8 choice_count;
    u8 claim_count;
};
struct State { char pad_0[0xB4]; float now; };
#endif
