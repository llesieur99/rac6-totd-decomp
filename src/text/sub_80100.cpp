/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_80100`
 * Address  : 0x00080100 (disc)
 * Extent   : 0x00080100 .. 0x00080210 (272 bytes, 68 instructions)
 * Callee   : `sub_10320`, at 0x00010320 (disc)
 * Callee   : `sub_10D60`, at 0x00010D60 (disc)
 * Callee   : `sub_12160`, at 0x00012160 (disc)
 * Callee   : `sub_827F38`, at 0x00827F38 (disc)
 * Global   : `g_10690580`, at 0x10690580 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088B248 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_80100.cpp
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

/* Strict aliasing moves the LR store ahead of a saved register at +12. */
typedef unsigned int Word;
typedef struct {
    Word base, size, front, back;
    unsigned char reverse;
} Arena;
extern Arena *g_10690580;

static inline void *allocate(Arena *a, Word size, Word alignment)
{
    if (a->reverse) {
        a->reverse = 1;
        Word pos = (a->base + a->size - a->back - size) & -alignment;
        a->back = a->size - (pos - a->base);
        return (void *)pos;
    }
    Word start = (a->front + alignment - 1) & -alignment;
    a->front = start + size;
    return (void *)(a->base + start);
}
typedef struct { Word key, size; } Request;
extern "C" void sub_827F38(void *, int, Word);
extern "C" void *sub_10320(void);
extern "C" void *sub_10D60(void *, int, Word, void *, int, Word);
extern "C" int sub_12160(void *, int);

extern "C" char *sub_80100(Request *p)
{
    Word size = p->size;
    Word padded = (size + 1023) & ~1023;
    char *data = (char *)allocate(g_10690580, padded, 16);
    sub_827F38(data, 0, padded);
    void *result = sub_10D60(sub_10320(), 0, p->key, data, 0, size);
    if (sub_12160(result, 0)) data[0] = 0;
    return data;
}
