/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Seven functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_CB508`: a leaf routine and one branch.
 * * `sub_CB558`: a routine of two calls and three branches.
 * * `sub_CB628`: a routine of one call and one branch.
 * * `sub_CB7C8`: a routine of three calls and five branches.
 * * `sub_CB8F8`: a routine of one call and four branches.
 * * `sub_CB9E0`: a routine of five calls and four branches.
 * * `sub_CBB48`: a routine of two calls and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_CB508`
 * Address  : 0x000CB508
 * Extent   : 0x000CB508 .. 0x000CB544 (60 bytes, 15 instructions)
 * Symbol   : `sub_CB558`
 * Address  : 0x000CB558
 * Extent   : 0x000CB558 .. 0x000CB628 (208 bytes, 52 instructions)
 * Symbol   : `sub_CB628`
 * Address  : 0x000CB628
 * Extent   : 0x000CB628 .. 0x000CB688 (96 bytes, 24 instructions)
 * Symbol   : `sub_CB7C8`
 * Address  : 0x000CB7C8
 * Extent   : 0x000CB7C8 .. 0x000CB8F8 (304 bytes, 76 instructions)
 * Symbol   : `sub_CB8F8`
 * Address  : 0x000CB8F8
 * Extent   : 0x000CB8F8 .. 0x000CB9E0 (232 bytes, 58 instructions)
 * Symbol   : `sub_CB9E0`
 * Address  : 0x000CB9E0
 * Extent   : 0x000CB9E0 .. 0x000CBB48 (360 bytes, 90 instructions)
 * Symbol   : `sub_CBB48`
 * Address  : 0x000CBB48
 * Extent   : 0x000CBB48 .. 0x000CBBA4 (92 bytes, 23 instructions)
 * Callee   : `sub_CC630`, at 0x000CC630 (disc)
 * Callee   : `sub_11A50`, at 0x00011A50 (disc)
 * Callee   : `sub_CC4C0`, at 0x000CC4C0 (disc)
 * Callee   : `sub_CC738`, at 0x000CC738 (disc)
 * Callee   : `sub_CC698`, at 0x000CC698 (disc)
 * Callee   : `sub_CC450`, at 0x000CC450 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10650288`, at 0x10650288 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008903F8, 0x008903FC, 0x00890400, 0x00890408 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_CB508.cpp
 *
 * The source of `sub_CB508`, `sub_CB558`, `sub_CB7C8`, `sub_CB8F8`,
 * `sub_CB9E0` and `sub_CBB48` is by cadelass, who wrote it from the
 * European build, BCES00052 v01.00, and matched it there.  Here it has the
 * disc's addresses, and callers and callees stand in one file and share
 * their types.  The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "duel.h"

extern "C" unsigned sub_CB508(Duel *p, Node *n)
{
    Handle h = n->handle;
    if (p->parties[0].self == h)
        return 0;
    return p->parties[1].self == h ? 1 : -1;
}

extern "C" void sub_CB558(Duel *p, Bearer *a)
{
    Node *n = lookup(key_of(a->handle));
    if (n) {
        int i = sub_CB508(p, n);
        if (i != -1)
            sub_CC630(&p->parties[i], a->body);
    }
}

extern "C" int *sub_11A50(Unit *, int);

extern "C" bool sub_CB628(Duel *, Node *n)
{
    int *state = sub_11A50(n->unit, 111);
    if (*state == 1)
        return true;
    return false;
}

extern "C" bool sub_CB7C8(Duel *p, Bearer *a)
{
    Node *n = lookup(key_of(a->handle));
    if (a->f_544) {
        unsigned i = sub_CB508(p, n);
        Party *mine = &p->parties[i];
        if ((u8)sub_CC4C0(mine, a->body))
            return true;
        for (unsigned j = 0; j < 2; j++)
            if (i != j)
                sub_CC630(mine, a->body);
    }
    return false;
}

extern "C" unsigned sub_CB8F8(Duel *p)
{
    for (unsigned i = 0; i < 2; i++) {
        Party &q = p->parties[i];
        if (g_10650288 == q.self)
            return i;
        if (!lookup(key_of(q.self))) {
            sub_CC738(&q);
            return i;
        }
    }
    return -1;
}

extern "C" u8 sub_CB9E0(Duel *p, Bearer *a)
{
    Node *n = lookup(key_of(a->handle));
    if (!n)
        return false;
    if (!sub_CB628(p, n))
        return true;
    int i = sub_CB508(p, n);
    if (i == -1) {
        i = sub_CB8F8(p);
        sub_CC450(&p->parties[i], n);
    }
    return (u8)sub_CC698(&p->parties[i], a->body);
}

extern "C" int sub_CBB48(Duel *p, Bearer *a)
{
    if (sub_CB7C8(p, a))
        return true;
    return sub_CB9E0(p, a);
}
