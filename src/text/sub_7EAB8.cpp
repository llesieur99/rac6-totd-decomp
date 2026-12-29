/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_7EAB8`
 * Address  : 0x0007EAB8 (disc)
 * Extent   : 0x0007EAB8 .. 0x0007EB44 (140 bytes, 35 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088B1F8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_7EAB8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

typedef unsigned int Word;
typedef struct { Word field[32]; } Entry;
typedef struct {
    Entry entries[8];
    Word next, count;
} Queue;

static inline Word wrap(Word index)
{
    Word adjusted = index + 8;
    Word negative = ((long long)index - 0xfffffff8LL) >> 63;
    Word value = adjusted - ((adjusted - index) & negative);
    Word below = ((long long)value - 8) >> 63;
    Word reduced = value - 8;
    return reduced - ((reduced - value) & below);
}

extern "C" Entry *sub_7EAB8(Queue *q)
{
    Entry *e = &q->entries[q->next];
    e->field[11] = e->field[10] = -1;
    e->field[13] = e->field[12] = 1;
    e->field[14] = 0;
    q->next = wrap(q->next + 1);
    q->count++;
    return e;
}
