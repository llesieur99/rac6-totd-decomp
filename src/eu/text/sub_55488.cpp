/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_55488`
 * Address  : 0x00055488 (disc)
 * Extent   : 0x00055488 .. 0x000555D0 (328 bytes, 82 instructions)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_11B40`, at 0x00011B40 (disc)
 * Callee   : `sub_112E0`, at 0x000112E0 (disc)
 * Callee   : `sub_50BB0`, at 0x00050BB0 (disc)
 * Callee   : `sub_53460`, at 0x00053460 (disc)
 * Callee   : `sub_1E8BE0`, at 0x001E8BE0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A144 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 *
 * Lets go of the unit the handle at 0x744 names, enters state 0, and tells
 * the unit at 0x360 about the object's moby.  Names are provisional.
 */
#include "node.h"

struct Self {
    char pad_0[0x14];
    void *moby;
    char pad_18[0x348];
    unsigned target;
    char pad_364[0x370];
    unsigned f_6d4;
    char pad_6d8[4];
    unsigned f_6dc;
    char pad_6e0[0x5e];
    unsigned char holding;
    char pad_73f[5];
    unsigned key;
};

extern "C" {
extern void sub_103E0(unsigned *, int);
extern void sub_11B40(Self *);
extern void sub_112E0(Node *, int);
extern void sub_50BB0(Self *, int) LOCAL;
extern void sub_53460(Self *, int) LOCAL;
extern void sub_1E8BE0(Node *, void *);
}

extern "C"
void sub_55488(Self *self)
{
    sub_103E0(&self->f_6dc, 0);
    sub_103E0(&self->f_6d4, 0);
    sub_11B40(self);
    sub_112E0(lookup(self->key), 0);
    self->holding = 0;
    sub_50BB0(self, 0);
    sub_53460(self, 0);
    Node *node = lookup(self->target);
    if (node)
        sub_1E8BE0(node, self->moby);
}
