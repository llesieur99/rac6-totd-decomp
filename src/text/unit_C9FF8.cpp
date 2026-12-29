/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Five functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_C9FF8`: a leaf routine and five branches.
 * * `sub_CA0F0`: a leaf routine.
 * * `sub_CA130`: a routine of three calls and four branches.
 * * `sub_CA1F0`: a routine of one call and four branches.
 * * `sub_CA2C0`: a routine of one call and five branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C9FF8`
 * Address  : 0x000C9FF8
 * Extent   : 0x000C9FF8 .. 0x000CA0F0 (248 bytes, 62 instructions)
 * Symbol   : `sub_CA0F0`
 * Address  : 0x000CA0F0
 * Extent   : 0x000CA0F0 .. 0x000CA130 (64 bytes, 16 instructions)
 * Symbol   : `sub_CA130`
 * Address  : 0x000CA130
 * Extent   : 0x000CA130 .. 0x000CA1F0 (192 bytes, 48 instructions)
 * Symbol   : `sub_CA1F0`
 * Address  : 0x000CA1F0
 * Extent   : 0x000CA1F0 .. 0x000CA2C0 (208 bytes, 52 instructions)
 * Symbol   : `sub_CA2C0`
 * Address  : 0x000CA2C0
 * Extent   : 0x000CA2C0 .. 0x000CA3D8 (280 bytes, 70 instructions)
 * Callee   : `sub_13C20`, at 0x00013C20 (disc)
 * Callee   : `sub_13C70`, at 0x00013C70 (disc)
 * Callee   : `sub_128E0`, at 0x000128E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_C9FF8.cpp
 *
 * The source of `sub_C9FF8`, `sub_CA0F0`, `sub_CA130`, `sub_CA1F0` and
 * `sub_CA2C0` is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses, and callers and callees stand in one file.  The names, the
 * types and the layouts are inferences; a type or a global that two
 * functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

#include "places.h"

extern "C" void sub_C9FF8(Places *p)
{
    for (u8 i = 0; i < p->count - 1; i++) {
        for (u8 j = 1; j < p->count; j++) {
            if (p->places[j - 1].rank > p->places[j].rank) {
                Place t = p->places[j];
                p->places[j] = p->places[j - 1];
                p->places[j - 1] = Place(t.node, t.rank, t.room, t.used, t.f_7);
            }
        }
    }
}

extern "C" void sub_CA0F0(Places *p, unsigned node, u8 rank, u8 room)
{
    if (p->count < 15) {
        Place *q = &p->places[p->count++];
        q->node = node;
        q->rank = rank;
        q->room = room;
        sub_C9FF8(p);
    }
}

extern "C" void sub_CA130(Places *p, unsigned node, signed char n)
{
    if (!sub_13C20(&p->tickets)) {
        Ticket *t = sub_13C70(&p->tickets);
        do {
            Ticket *next = t->next;
            if (t->node == node) {
                n--;
                sub_128E0(&p->tickets, t);
            }
            t = next;
        } while (t && n);
    }
}

extern "C" void sub_CA1F0(Places *p, unsigned node)
{
    for (u8 i = 0; i < p->count; i++) {
        if (p->places[i].node == node) {
            Place *q = &p->places[i];
            q->node = 0;
            q->rank = 255;
            q->room = 0;
            q->used = 0;
            sub_CA130(p, node, -1);
            sub_C9FF8(p);
            return;
        }
    }
}

extern "C" void sub_CA2C0(Places *p, unsigned node, u8 rank, u8 room)
{
    for (u8 i = 0; i < p->count; i++) {
        if (p->places[i].node == node) {
            signed char n = p->places[i].room - room;
            if (n > 0)
                sub_CA130(p, node, n);
            p->places[i].rank = rank;
            p->places[i].room = room;
            p->places[i].used -= n;
            sub_C9FF8(p);
            return;
        }
    }
}
