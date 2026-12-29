/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_30FB00` calls `sub_30F7A8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_30F7A8`
 * Address  : 0x0030F7A8
 * Extent   : 0x0030F7A8 .. 0x0030F888 (224 bytes, 56 instructions)
 * Symbol   : `sub_30FB00`
 * Address  : 0x0030FB00
 * Extent   : 0x0030FB00 .. 0x0030FBC8 (200 bytes, 50 instructions)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_24F4F8`, at 0x0024F4F8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_253048`, at 0x00253048 (disc)
 * Callee   : `sub_309A78`, at 0x00309A78 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A057C (disc), the first of the TOC entries the file
 *            reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 424 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008A057C.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_30F7A8.cpp
 *     disc: match: 224 bytes at 0x30F7A8, and its TOC entries at 0x8A057C
 *     disc: match: 200 bytes at 0x30FB00, and its TOC entries at 0x8A057C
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
 * * `sub_30F7A8`.  It writes two fields. It switches on `p1`: two values
 *   have a case each.
 * * `sub_30FB00`.  It writes -1 into the 32-bit field at 0x8C of the
 *   object its first argument points to; it writes 0 into the 32-bit
 *   field at 0x94 of the object its first argument points to; it writes 0
 *   into the byte at 0x98 of the object its first argument points to. It
 *   calls `sub_30F7A8` and passes it two arguments: its first argument
 *   and 1. It then calls `sub_309A78` and passes it its first argument.
 *   It then calls `sub_24F4F8` and passes it two arguments: the 32-bit
 *   field at 0x14 of its first argument and 0. It then calls `sub_252E28`
 *   and passes it two arguments: the address of a local of its frame and
 *   0x83. It writes the 32-bit field at 0x14 of its first argument into a
 *   local of its frame; it writes 1 into a local of its frame; it writes
 *   1 into a local of its frame. It then calls `sub_24F0E8` and passes it
 *   two arguments: the address of a local of its frame and the address of
 *   a local of its frame. It copies a local of its frame to the 32-bit
 *   field at 0x5C of the object its first argument points to; it writes
 *   the float constant 0.6 into the float field at 0xD0 of the object
 *   pointed to by the pointer at 0x14 of its first argument.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A057C on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (both its functions differ).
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
 *   file without it fails (both its functions differ).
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

struct sub_30F7A8_s0;
struct sub_30FB00_s0;
struct sub_30FB00_s1;
extern "C" {
void sub_30F7A8(struct sub_30F7A8_s0 *p0, unsigned int p1);
void sub_30FB00(struct sub_30FB00_s1 *p0);
}

struct sub_30F7A8_l0 {
    unsigned int f_0;
    char pad_4[12];
};
struct sub_30F7A8_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f[1];
};

struct sub_30F7A8_s0 {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x48];
    unsigned int f_60;
    char pad_64[0x28];
    unsigned int f_8c;
    unsigned int f_90;
};

extern "C" {
extern void sub_24F0E8(struct sub_30F7A8_l0 *, void *);
extern void sub_252E28(void *, int);
extern void sub_253048(void *, int);
}

extern "C" void sub_30F7A8(struct sub_30F7A8_s0 *p0, unsigned int p1)
{
    struct sub_30F7A8_l0 l0;
    struct sub_30F7A8_l1 l1;
    p0->f_8c = p1;
    p0->f_90 = 0;
    switch (p1) {
    case 2:
        sub_252E28(&l1, 0x11);
        l1.f_7e = 1;
        l1.f_0 = p0->f_14;
        l1.f_64 = 1;
        sub_24F0E8(&l0, &l1);
        p0->f_60 = l0.f_0;
        if (p1 == 3) {
            char *q0 = (char *)p0 + 0x60;
            sub_253048(q0, 0);
        }
        break;
    case 3: {
        char *q0 = (char *)p0 + 0x60;
        sub_253048(q0, 0);
        break;
    }
    }
}

struct sub_30FB00_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f[1];
};

struct sub_30FB00_s0 {
    char pad_0[0xD0];
    float f_d0;
};
struct sub_30FB00_s1 {
    char pad_0[0x14];
    struct sub_30FB00_s0 *f_14;
    char pad_18[0x44];
    unsigned int f_5c;
    char pad_60[0x2C];
    unsigned int f_8c;
    char pad_90[0x4];
    unsigned int f_94;
    unsigned char f_98;
};

extern "C" {
extern void sub_24F0E8(struct sub_30F7A8_l0 *, void *);
extern void sub_24F4F8(unsigned int, int);
extern void sub_252E28(void *, int);
extern void sub_309A78(void *);
}

extern "C" void sub_30FB00(struct sub_30FB00_s1 *p0)
{
    struct sub_30F7A8_l0 l0;
    struct sub_30FB00_l1 l1;
    p0->f_98 = 0;
    p0->f_8c = -1;
    p0->f_94 = 0;
    sub_30F7A8((struct sub_30F7A8_s0 *)p0, 1);
    sub_309A78(p0);
    sub_24F4F8((unsigned int)p0->f_14, 0);
    sub_252E28(&l1, 0x83);
    l1.f_7e = 1;
    l1.f_0 = (unsigned int)p0->f_14;
    l1.f_64 = 1;
    sub_24F0E8(&l0, &l1);
    struct sub_30FB00_s0 *v0 = p0->f_14;
    p0->f_5c = l0.f_0;
    v0->f_d0 = 0.6f;
}
