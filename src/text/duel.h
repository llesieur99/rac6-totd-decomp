/* The object of the class whose vtable is at 0x00844228: two parties,
 * each a node and those it faces, and the bearers a group gives them. */
#ifndef DUEL_H
#define DUEL_H
#include "node.h"
struct Party {
    Handle self; Handle others[6]; unsigned limit; int f_3c;
    Handle &other(int i) { return others[i]; }
};
struct Bearer { char pad_0[0x14]; Node *body; char pad_18[0x240]; Handle handle; char pad_260[0x2E0]; int f_540; bool f_544; float f_548; };
struct Leader { char pad_0[0x54]; int f_54; };
struct Duel {
    void *table;
    int f_4;
    Leader *leader;
    char pad_c[0xC];
    Party parties[2];
    int limit;
    int group;
    bool strict;
    float strength[2];
    float wait[2];
};
struct Members { int f_0; unsigned short count; int f_8; } __attribute__((packed, aligned(2)));
extern "C" Handle g_10650288;
extern "C" void sub_CC738(Party *);
extern "C" void sub_CC630(Party *, Node *);
extern "C" bool sub_CC698(Party *, Node *);
extern "C" bool sub_CC4C0(Party *, Node *);
extern "C" void sub_CC450(Party *, Node *);
#endif
