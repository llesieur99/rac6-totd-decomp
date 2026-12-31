/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Functions of one source file: routines and the functions that call
 * them.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_6599F0`
 * Address  : 0x006599F0
 * Extent   : 0x006599F0 .. 0x00659BE8 (504 bytes, 126 instructions)
 * Symbol   : `sub_659BE8`
 * Address  : 0x00659BE8
 * Extent   : 0x00659BE8 .. 0x00659C18 (48 bytes, 12 instructions)
 * Symbol   : `sub_659C18`
 * Address  : 0x00659C18
 * Extent   : 0x00659C18 .. 0x00659C48 (48 bytes, 12 instructions)
 * Symbol   : `sub_659C48`
 * Address  : 0x00659C48
 * Extent   : 0x00659C48 .. 0x00659C78 (48 bytes, 12 instructions)
 * Symbol   : `sub_659C78`
 * Address  : 0x00659C78
 * Extent   : 0x00659C78 .. 0x00659CA8 (48 bytes, 12 instructions)
 * Callee   : `sub_6595D8`, at 0x006595D8 (disc)
 * Callee   : `sub_6590C8`, at 0x006590C8 (disc)
 * Callee   : `sub_6590E8`, at 0x006590E8 (disc)
 * Callee   : `sub_659010`, at 0x00659010 (disc)
 * Callee   : `sub_6591E8`, at 0x006591E8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 696 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_6599F0`.  Tests a mask and optionally collects matching eight-byte records.
 * * `sub_659BE8`.  Calls `sub_6599F0(3, p0, p1)`.
 * * `sub_659C18`.  Calls `sub_6599F0(2, p0, p1)`.
 * * `sub_659C48`.  Calls `sub_6599F0(1, p0, p1)`.
 * * `sub_659C78`.  Calls `sub_6599F0(0, p0, p1)`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 5 functions differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (5 of its 5 functions differ).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The extent.  The last 4 bytes of `sub_6599F0` are a `nop` the
 *   compiler writes after its last return, inside the function's
 *   section.
 * * The file.  It holds the functions that show they share it; the
 *   game's file held others too, whose calls to these do not show it.
 * * The names.  Each `sub_` name is an alias: it says the place on the
 *   US disc where the function lies.
 *
 * Reopening condition
 * -------------------
 * The source matches the European disc. The gate has to be run on the
 * US disc before the bodies are proven there.
 */

struct sub_6599F0_iter {
    char data[0x10];
};

struct sub_6599F0_obj {
    char pad_0[0x50];
    unsigned int f_50;
    unsigned int f_54;
    unsigned int f_58;
};

struct sub_6599F0_node {
    char pad_0[0x18];
    struct sub_6599F0_obj *f_18;
};

struct Entry { unsigned long long value; };

struct sub_6599F0_info {
    char pad_0[0x48];
    Entry f_48;
};

struct sub_6599F0_out {
    int count;
    unsigned int pad_4;
    Entry items[];
};

extern "C" {
extern void sub_6595D8(struct sub_6599F0_iter *);
extern bool sub_6590C8(struct sub_6599F0_iter *);
extern struct sub_6599F0_node *sub_6590E8(struct sub_6599F0_iter *);
extern struct sub_6599F0_info *sub_659010(struct sub_6599F0_node *);
extern void sub_6591E8(struct sub_6599F0_iter *);
bool sub_6599F0(int p0, unsigned int p1, struct sub_6599F0_out *p2);
unsigned char sub_659BE8(unsigned int p0, struct sub_6599F0_out *p1);
unsigned char sub_659C18(unsigned int p0, struct sub_6599F0_out *p1);
unsigned char sub_659C48(unsigned int p0, struct sub_6599F0_out *p1);
unsigned char sub_659C78(unsigned int p0, struct sub_6599F0_out *p1);
}

extern "C" bool sub_6599F0(int p0, unsigned int p1, struct sub_6599F0_out *p2)
{
    bool found = false;
    if (p2 != 0) {
        p2->count = 0;
    }
    struct sub_6599F0_iter iter;
    sub_6595D8(&iter);
    for (; sub_6590C8(&iter); sub_6591E8(&iter)) {
        struct sub_6599F0_node *node = sub_6590E8(&iter);
        struct sub_6599F0_obj *obj = node->f_18;
        if (!obj) continue;
        struct sub_6599F0_info *info = sub_659010(node);
        bool match = false;
        switch (p0) {
        case 0:
            if ((p1 & obj->f_50)) match = true;
            break;
        case 1:
            if ((p1 & obj->f_54)) match = true;
            break;
        case 2:
            if ((p1 & obj->f_58)) match = true;
            break;
        case 3:
            if (!(p1 & obj->f_58)) match = true;
            break;
        }
        if (!match) continue;
        found = true;
        if (p2) {
            p2->items[p2->count] = info->f_48;
            p2->count++;
        } else {
            return true;
        }
    }
    return found;
}

extern "C" unsigned char sub_659BE8(unsigned int p0, struct sub_6599F0_out *p1)
{
    return sub_6599F0(3, p0, p1);
}

extern "C" unsigned char sub_659C18(unsigned int p0, struct sub_6599F0_out *p1)
{
    return sub_6599F0(2, p0, p1);
}

extern "C" unsigned char sub_659C48(unsigned int p0, struct sub_6599F0_out *p1)
{
    return sub_6599F0(1, p0, p1);
}

extern "C" unsigned char sub_659C78(unsigned int p0, struct sub_6599F0_out *p1)
{
    return sub_6599F0(0, p0, p1);
}
