/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Functions of one source file: a routine and the functions that call
 * it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_2EC3C0`
 * Address  : 0x002EC3C0
 * Extent   : 0x002EC3C0 .. 0x002EC420 (96 bytes, 24 instructions)
 * Symbol   : `sub_2EC550`
 * Address  : 0x002EC550
 * Extent   : 0x002EC550 .. 0x002EC57C (44 bytes, 11 instructions)
 * Symbol   : `sub_2EC798`
 * Address  : 0x002EC798
 * Extent   : 0x002EC798 .. 0x002EC7F0 (88 bytes, 22 instructions)
 * Callee   : `sub_2513F8`, at 0x002513F8 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x0089F980 (disc)
 * Global   : `g_101E90B0`, at 0x101E90B0 (disc)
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
 * of the European disc, 228 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_2EC3C0`.  Sets or clears one bit of a 64-bit mask.
 * * `sub_2EC550`.  Appends a 64-bit value to a global list.
 * * `sub_2EC798`.  Appends, clears a field and calls both updates.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 3 functions differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (3 of its 3 functions differ).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The list.  `g_101E90B0` is read as a count and 72 elements of 8
 *   bytes from 0x8: `sub_2EC580` passes each of them to `sub_510C20`,
 *   which writes a 64-bit identifier. So the element is written as a
 *   structure of that one field.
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

struct Entry_2EC520 {
    unsigned long long v;
};
struct Bit_2EC390 {
    unsigned char f_0;
};
struct Info_2EC390 {
    char pad_0[0x6C];
    struct Bit_2EC390 *f_6c;
};
struct Actor_2EC390 {
    char pad_0[0x48];
    struct Entry_2EC520 f_48;
    char pad_50[0x4];
    struct Info_2EC390 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct Obj_2EC390 {
    char pad_0[0x14];
    struct Actor_2EC390 *f_14;
    char pad_18[0x8];
    unsigned int f_20;
};
struct List_2EC520 {
    int count;
    struct Entry_2EC520 items[72];
    void push(const Entry_2EC520 &e) { items[count++] = e; }
};

extern "C" {
extern struct List_2EC520 g_101E90B0;
void sub_2513F8(struct Obj_2EC390 *);
void sub_2EC3C0(struct Obj_2EC390 *);
void sub_2EC550(struct Obj_2EC390 *);
void sub_2EC798(struct Obj_2EC390 *);
}

extern "C" void sub_2EC3C0(struct Obj_2EC390 *p0)
{
    if (p0->f_20 != 0) {
        struct Actor_2EC390 *v0 = p0->f_14;
        v0->f_118 = (v0->f_118 | ((unsigned long long)1 << v0->f_54->f_6c->f_0));
    } else {
        struct Actor_2EC390 *v3 = p0->f_14;
        v3->f_118 = (v3->f_118 & (~((unsigned long long)1 << v3->f_54->f_6c->f_0)));
    }
}

extern "C" void sub_2EC550(struct Obj_2EC390 *p0)
{
    g_101E90B0.push(p0->f_14->f_48);
}

extern "C" void sub_2EC798(struct Obj_2EC390 *p0)
{
    sub_2EC550(p0);
    p0->f_20 = 0;
    sub_2EC3C0(p0);
    sub_2513F8(p0);
}
