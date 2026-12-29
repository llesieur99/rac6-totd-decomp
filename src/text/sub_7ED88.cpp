/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_7ED88`
 * Address  : 0x0007ED88 (disc)
 * Extent   : 0x0007ED88 .. 0x0007EDEC (100 bytes, 25 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088B1F8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_7ED88.cpp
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

extern "C" Entry *sub_7ED88(Queue *q)
{
    if (!q->count) return 0;
    Word index = wrap(q->next - q->count);
    q->count--;
    return &q->entries[index];
}
