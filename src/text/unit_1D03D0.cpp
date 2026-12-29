/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: one calls the other as a routine of
 * its own file, and the compiler makes the call so only when it has both.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1D03D0`
 * Address  : 0x001D03D0 (disc)
 * Extent   : 0x001D03D0 .. 0x001D0420 (80 bytes, 20 instructions)
 * Symbol   : `sub_1D0500`
 * Address  : 0x001D0500 (disc)
 * Extent   : 0x001D0500 .. 0x001D0688 (392 bytes, 98 instructions)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_116D0`, at 0x000116D0 (disc)
 * Callee   : `sub_61D78`, at 0x00061D78 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions -ffunction-sections -fno-strict-aliasing -fno-rtti
 *
 * `sub_1D0500` was matched on the European disc, BCES00052 v01.00, and has
 * the disc's address here.  `sub_1D03D0` matched the disc in a file of its
 * own; the two were matched together on the European disc, and the gate
 * has not been run on this file on the US disc.
 * The types of `sub_1D03D0` are those its caller shows: a pointer is handed
 * to it, and its result is tested as a byte.
 * The names, the types and the layouts are inferences.
 */

struct Link { char pad[0x79]; unsigned char flags; };
struct Model { char pad[0x68]; unsigned int count; };
struct Entry {
    char pad_0[0x50]; unsigned short key; char pad_52[2]; Model *model;
    char pad_58[0x10]; unsigned flags; char pad_6c[0x14]; Link *first; char pad_84[4]; Link *second;
    char pad_8c[0x8c]; unsigned long long parts;
};
struct Slot { unsigned int f_0; char pad_4[0x50]; unsigned int f_54; char pad_58[8]; };
struct Actor {
    char pad_0[0x14]; Entry *moby;
    char pad_18[0x94 - 0x18]; unsigned flags;
    char pad_98[0x120 - 0x98]; float f_120;
    char pad_124[0x14]; bool f_138; unsigned char f_139;
    char pad_13a[0x180 - 0x13a]; Slot slots[4]; int f_300, f_304;
};

extern "C" bool sub_1D03D0(Actor *self)
{
    int i;
    for (i = 0; i < 4; i++) {
        bool busy = self->slots[i].f_54 != 0 && self->slots[i].f_0 != 0;
        if (busy) {
            return false;
        }
    }
    return true;
}

extern "C" {
extern void sub_61D78(Actor *);
extern void sub_10350(Link *, Link *);
extern void sub_116D0(Entry *, unsigned int, unsigned int);
}

static inline void release(Entry *entry)
{
    if (entry->key != 0xFFFF) {
        Link *first = entry->first;
        Link *second = entry->second;
        sub_10350(first, second);
        if (first)
            first->flags &= ~0x08;
        if (second)
            second->flags &= ~0x08;
    }
}

extern "C" void sub_1D0500(Actor *self);
void sub_1D0500(Actor *self)
{
    sub_61D78(self);
    self->f_304 = 1;
    self->f_300 = 0;
    self->f_138 = 1;
    self->f_139 = 9;
    self->f_120 = 0.0f;
    self->moby->parts &= ~(((1ULL << self->moby->model->count) - 1) << 1);
    self->moby->parts &= ~1ULL;
    release(self->moby);
    sub_116D0(self->moby, 0, self->moby->model->count - 1);
    self->flags |= 4;
    if (sub_1D03D0(self))
        self->moby->flags |= 2;
}
