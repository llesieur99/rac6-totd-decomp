/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_14CF30`
 * Address  : 0x0014CF30 (disc)
 * Extent   : 0x0014CF30 .. 0x0014CFC0 (144 bytes, 36 instructions)
 * Callee   : `sub_12C60`, at 0x00012C60 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_14CF30.cpp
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

struct Obj {
    char pad_0[0x14];
    void *moby;
    char pad_18[0x43C - 0x18];
    int f_43c;
};
struct Self {
    char pad_0[0x14];
    int kind;
    char pad_18[8];
    struct Obj *obj;
    char pad_24[0x4A - 0x24];
    unsigned short pending;
};
extern "C" unsigned char sub_12C60(void *);

extern "C" void sub_14CF30(struct Self *self)
{
    if (self->kind == 5) {
        bool ready = self->pending || sub_12C60(self->obj->moby);
        if (ready) {
            self->pending = 0;
            self->obj->f_43c = 1;
        }
    }
}
