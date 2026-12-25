/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_553C0`
 * Address  : 0x000553C0 (disc)
 * Extent   : 0x000553C0 .. 0x00055488 (200 bytes, 50 instructions)
 * Callee   : `sub_10A80`, at 0x00010A80 (disc)
 * Callee   : `sub_11E00`, at 0x00011E00 (disc)
 * Callee   : `sub_50BB0`, at 0x00050BB0 (disc)
 * Callee   : `sub_53460`, at 0x00053460 (disc)
 * Callee   : `sub_4D7B0`, at 0x0004D7B0 (disc)
 * Callee   : `sub_4E1F0`, at 0x0004E1F0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A144 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 *
 * Takes hold of the unit the handle at 0x744 names and enters state 1.
 * Names are provisional.
 */
#include "node.h"

struct Self {
    char pad_0[0x73e];
    unsigned char holding;
    char pad_73f[5];
    unsigned key;
};

extern "C" {
extern void sub_10A80(Self *);
extern void sub_11E00(Node *, int);
extern void sub_50BB0(Self *, int) LOCAL;
extern void sub_53460(Self *, int) LOCAL;
extern void sub_4D7B0(Self *) LOCAL;
extern void sub_4E1F0(Self *) LOCAL;
}

extern "C"
void sub_553C0(Self *self)
{
    sub_10A80(self);
    sub_11E00(lookup(self->key), 0);
    self->holding = 1;
    sub_50BB0(self, 0);
    sub_53460(self, 1);
    sub_4D7B0(self);
    sub_4E1F0(self);
}
