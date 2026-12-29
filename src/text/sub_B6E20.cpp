/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of eight calls and two branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_B6E20`
 * Address  : 0x000B6E20
 * Extent   : 0x000B6E20 .. 0x000B6FA8 (392 bytes, 98 instructions)
 * Callee   : `sub_10B70`, at 0x00010B70 (disc)
 * Callee   : `sub_11280`, at 0x00011280 (disc)
 * Callee   : `sub_11D40`, at 0x00011D40 (disc)
 * Callee   : `sub_11F20`, at 0x00011F20 (disc)
 * Callee   : `sub_12EB0`, at 0x00012EB0 (disc)
 * Callee   : `sub_12FF0`, at 0x00012FF0 (disc)
 * Callee   : `sub_13080`, at 0x00013080 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088FAF4, 0x00890088, 0x0089008C, 0x00890090 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_B6E20.cpp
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

struct Error { int index, array; const char *type; };
struct Element { unsigned word[13]; };
struct Object {
    char pad[0x1177C];
    struct Element items[23];
};

extern "C" void sub_10B70(int, int);
extern "C" void sub_11280(int, const char *, struct Error *);
extern "C" void sub_11D40(int, const char *);
extern "C" struct Element *sub_11F20(int, int, int);
extern "C" struct Object *sub_12EB0(int, int);
extern "C" int sub_12FF0(int, int, int, struct Error *);
extern "C" float sub_13080(int, int, float);

extern "C" int sub_B6E20(int state)
{
    struct Error err;
    sub_11D40(state, ".self");
    sub_10B70(state, 1);
    struct Object *self = sub_12EB0(state, -1);
    if (!sub_12FF0(state, 2, 0, &err))
        sub_11280(state, "#vinvalid type in array indexing.", &err);
    int index = (int)sub_13080(state, 2, 0.0f);
    if ((unsigned)index >= 23)
        sub_11280(state, "array indexing out of range.", 0);
    self->items[index] = *sub_11F20(state, 3, 0);
    return 0;
}
