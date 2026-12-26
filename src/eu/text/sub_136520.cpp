/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_136520`
 * Address  : 0x00136520 (disc)
 * Extent   : 0x00136520 .. 0x00136620 (256 bytes, 64 instructions)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_10027BD0`, at 0x10027BD0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008920EC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */
extern "C" {
#include "actor.h"
}

struct sub_136520_msg {
    char pad_0[0x10];
    HandleRef ref;
};

struct sub_136520_s0 {
    char pad_0[0x10];
    char *f_10;
    char pad_14[0x50];
    unsigned int f_64;
};

extern "C" {
struct sub_136520_msg *sub_12960(char *, int);
bool sub_13C10(Unit *, int);
void sub_136520(struct sub_136520_s0 *p0);
}

void sub_136520(struct sub_136520_s0 *p0)
{
    struct sub_136520_msg *r0 = sub_12960(p0->f_10 + 8, 0x6A);
    if (r0 != 0 && p0->f_64 == 0) {
        Entry *e = lookup(r0->ref);
        if (e != 0 && e->unit != 0 && sub_13C10(e->unit, 0xB9))
            p0->f_64 = 1;
    }
}
