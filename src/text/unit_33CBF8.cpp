/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_33D0A0` calls `sub_33CBF8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_33CBF8`
 * Address  : 0x0033CBF8
 * Extent   : 0x0033CBF8 .. 0x0033CC08 (16 bytes, 4 instructions)
 * Symbol   : `sub_33D0A0`
 * Address  : 0x0033D0A0
 * Extent   : 0x0033D0A0 .. 0x0033D180 (224 bytes, 56 instructions)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_309A78`, at 0x00309A78 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A1120 (disc), the first of the TOC entries the file
 *            reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 240 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008A1120.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_33CBF8.cpp
 *     disc: match: 16 bytes at 0x33CBF8, and its TOC entries at 0x8A1120
 *     disc: match: 224 bytes at 0x33D0A0, and its TOC entries at 0x8A1120
 *
 * The file
 * --------
 * The call has no `nop` after it, and a call last in a function is a
 * jump: the compiler knew that the callee binds locally, which it does
 * for a function defined in the same file, and then never leaves the
 * linker a TOC to restore.  So the functions are written in one file, in
 * the order of their addresses, each routine declared before the first
 * function that calls it; `-ffunction-sections` puts each in a section of
 * its own, which the gate links at its address.  With the routine
 * declared apart, in a file of its own, the call is followed by a `nop`,
 * and the function is longer.
 *
 * What the code does
 * ------------------
 * * `sub_33CBF8`.  It writes its second argument into the 32-bit field at
 *   0xFC of the object its first argument points to; it writes 0 into the
 *   32-bit field at 0x100 of the object its first argument points to.
 * * `sub_33D0A0`.  It writes six fields, at offsets from 0xFC to 0x11C of
 *   the object its first argument points to. It calls `sub_33CBF8` and
 *   passes it two arguments: its first argument and 0. It then calls
 *   `sub_309A78` and passes it its first argument. It then calls
 *   `sub_252E28` and passes it two arguments: the address of a local of
 *   its frame and 0x79. It writes the 32-bit field at 0x14 of its first
 *   argument into a local of its frame; it writes 1 into a local of its
 *   frame. It then calls `sub_24F0E8` and passes it two arguments: the
 *   address of a local of its frame and the address of a local of its
 *   frame. It writes the float constant 0.1 into the float field at 0xD0
 *   of the object pointed to by the pointer at 0x14 of its first
 *   argument; it copies the 16-byte field at 0x30 of the object pointed
 *   to by the pointer at 0x14 of its first argument to the 16-byte field
 *   at 0xE0 of the object its first argument points to; it writes the
 *   float constant 10.499999 into the float field at 0x114 of the object
 *   its first argument points to; it writes 4 into the byte at 0x120 of
 *   the object its first argument points to.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A1120 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (one of its two functions differs).
 * * The language.  The file is C++, as the game's own files are where
 *   these functions lie: classes and their destructors are found all
 *   around them, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime; it is not measured on the code.
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (one of its two functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_33D0A0_s0;
struct sub_33D0A0_s1;
struct sub_33D0A0_s2;
extern "C" {
void sub_33CBF8(char *object, unsigned int value);
void sub_33D0A0(struct sub_33D0A0_s2 *p0);
}

extern "C" void sub_33CBF8(char *object, unsigned int value)
{
    *(unsigned int *)((char *)object + 0xFC) = value;
    *(unsigned int *)((char *)object + 0x100) = 0;
}

struct sub_33D0A0_ivec4 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
    unsigned int w;
} __attribute__((aligned(16)));

struct sub_33D0A0_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
};

struct sub_33D0A0_s0 {
    char pad_0[0xD0];
    float f_d0;
};
struct sub_33D0A0_s1 {
    char pad_0[0x30];
    struct sub_33D0A0_ivec4 f_30;
};
struct sub_33D0A0_s2 {
    char pad_0[0x14];
    struct sub_33D0A0_s1 *f_14;
    char pad_18[0xC8];
    struct sub_33D0A0_ivec4 f_e0;
    char pad_f0[0xC];
    unsigned int f_fc;
    char pad_100[0x4];
    unsigned int f_104;
    char pad_108[0x4];
    unsigned int f_10c;
    unsigned int f_110;
    float f_114;
    unsigned int f_118;
    float f_11c;
    unsigned char f_120;
};

extern "C" {
extern void sub_24F0E8(void *, void *);
extern void sub_252E28(void *, int);
extern void sub_309A78(void *);
}

extern "C" void sub_33D0A0(struct sub_33D0A0_s2 *p0)
{
    char l0[16];
    struct sub_33D0A0_l1 l1;
    p0->f_fc = -1;
    p0->f_104 = 0;
    p0->f_10c = 0;
    p0->f_110 = 0;
    p0->f_118 = 0;
    p0->f_11c = 0.5f;
    sub_33CBF8((char *)p0, 0);
    sub_309A78(p0);
    sub_252E28(&l1, 0x79);
    l1.f_0 = (unsigned int)p0->f_14;
    l1.f_64 = 1;
    sub_24F0E8(l0, &l1);
    struct sub_33D0A0_s0 *v0 = (struct sub_33D0A0_s0 *)p0->f_14;
    v0->f_d0 = 0.1f;
    p0->f_114 = 10.499999f;
    p0->f_120 = 4;
    struct sub_33D0A0_s1 *v1 = p0->f_14;
    p0->f_e0 = v1->f_30;
}
