/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Seven functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_CAD18`: a leaf routine.
 * * `sub_CAD70`: a leaf routine and three branches.
 * * `sub_CAE18`: a routine of one call and one branch.
 * * `sub_CAEB8`: a routine of one call and four branches.
 * * `sub_CB000`: a routine of three calls and seven branches.
 * * `sub_CB178`: a routine of one call and four branches.
 * * `sub_CB3D8`: a routine of three calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_CAD18`
 * Address  : 0x000CAD18
 * Extent   : 0x000CAD18 .. 0x000CAD6C (84 bytes, 21 instructions)
 * Symbol   : `sub_CAD70`
 * Address  : 0x000CAD70
 * Extent   : 0x000CAD70 .. 0x000CAE18 (168 bytes, 42 instructions)
 * Symbol   : `sub_CAE18`
 * Address  : 0x000CAE18
 * Extent   : 0x000CAE18 .. 0x000CAEB8 (160 bytes, 40 instructions)
 * Symbol   : `sub_CAEB8`
 * Address  : 0x000CAEB8
 * Extent   : 0x000CAEB8 .. 0x000CB000 (328 bytes, 82 instructions)
 * Symbol   : `sub_CB000`
 * Address  : 0x000CB000
 * Extent   : 0x000CB000 .. 0x000CB178 (376 bytes, 94 instructions)
 * Symbol   : `sub_CB178`
 * Address  : 0x000CB178
 * Extent   : 0x000CB178 .. 0x000CB2C0 (328 bytes, 82 instructions)
 * Symbol   : `sub_CB3D8`
 * Address  : 0x000CB3D8
 * Extent   : 0x000CB3D8 .. 0x000CB478 (160 bytes, 40 instructions)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10650288`, at 0x10650288 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008903D8, 0x008903E0, 0x008903E4, 0x008903E8,
 *            0x008903EC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_CAD18.cpp
 *
 * The source of `sub_CAD70`, `sub_CAE18`, `sub_CAEB8`, `sub_CB000`,
 * `sub_CB178` and `sub_CB3D8` is by cadelass, who wrote it from the
 * European build, BCES00052 v01.00, and matched it there.  Here it has the
 * disc's addresses, and callers and callees stand in one file and share
 * their types.  The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "user.h"
#include "node.h"

extern State g_10731D00;

extern "C" void sub_CAD18(User *p, int id)
{
    if (p->choice_count < 64) {
        p->choices[p->choice_count].id = id;
        p->choices[p->choice_count].weight = g_10731D00.now;
        p->choice_count++;
    }
}

extern "C" void sub_CAD70(User *p, int id)
{
    u8 i;
    for (i = 0; i < p->choice_count; i++) {
        if (p->choices[i].id == id) {
            p->choice_count--;
            p->choices[i] = p->choices[p->choice_count];
            p->choices[p->choice_count].id = -1;
            return;
        }
    }
}

extern "C" void sub_CAE18(User *p, Handle user, int id)
{
    if (p->claim_count < 64) {
        sub_CAD70(p, id);
        p->claims[p->claim_count].user = user;
        p->claims[p->claim_count].id = id;
        p->claim_count++;
    }
}

extern "C" Handle g_10650288;

extern "C" void sub_CAEB8(User *p, Handle user)
{
    u8 i;
    for (i = 0; i < p->claim_count; i++) {
        if (p->claims[i].user == user) {
            p->claim_count--;
            sub_CAD18(p, p->claims[i].id);
            p->claims[i] = p->claims[p->claim_count];
            p->claims[p->claim_count].id = -1;
            p->claims[p->claim_count].user = g_10650288;
        }
    }
}

extern "C" void sub_CB000(User *p)
{
    u8 i;
    for (i = 0; i < p->claim_count; i++) {
        Handle user = p->claims[i].user;
        Node *n = lookup(key_of(user));
        if (n) {
            Unit *u = n->unit;
            if (!u || u->table->gone(u))
                sub_CAEB8(p, user);
        } else {
            sub_CAEB8(p, user);
        }
    }
}

extern "C" void sub_CB178(User *p, int id)
{
    u8 i;
    for (i = 0; i < p->claim_count; i++) {
        if (p->claims[i].id == id) {
            p->claim_count--;
            sub_CAD18(p, p->claims[i].id);
            p->claims[i] = p->claims[p->claim_count];
            p->claims[p->claim_count].id = -1;
            p->claims[p->claim_count].user = g_10650288;
        }
    }
}

extern "C" int sub_CB3D8(User *p, Actor *a, Vec pos)
{
    int id = p->table->choose(p, a, pos);
    if (id != -1) {
        Handle user = a->body->handle;
        sub_CAEB8(p, user);
        sub_CAE18(p, user, id);
    }
    return id;
}
