/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_493FF8`
 * Address  : 0x00493FF8
 * Extent   : 0x00493FF8 .. 0x004940A4 (172 bytes, 43 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_48F4C0`, at 0x0048F4C0 (disc)
 * Callee   : `sub_491CE0`, at 0x00491CE0 (disc)
 * Callee   : `sub_491E58`, at 0x00491E58 (disc)
 * Callee   : `sub_492148`, at 0x00492148 (disc)
 * Callee   : `sub_494F00`, at 0x00494F00 (disc)
 * Callee   : `sub_494F48`, at 0x00494F48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 172 bytes at
 *            0x00493FF8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_493FF8.cpp
 *     disc: match: 172 bytes at 0x493FF8
 *
 * What the code does
 * ------------------
 * It calls `sub_494F00` and `sub_48F4C0` and `sub_494F48` and
 * `sub_492148` and `sub_491CE0` and `sub_491E58` and returns `r3`. It
 * returns a `char *`.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The language.  The file is C++, as the game's own files are where
 *   this function lies: classes and their destructors are found all
 *   around it, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_493FF8_s0`, `struct sub_493FF8_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_493FF8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_493FF8_s0;
struct sub_493FF8_s1;
struct sub_493FF8_s0 {
    char pad_0[0x48];
    unsigned int f_48;
};
struct sub_493FF8_s1 {
    char pad_0[0x94];
    unsigned int f_94;
};

extern "C" {
extern char *sub_48F4C0(void *);
extern void sub_491CE0(void *, float);
extern void sub_491E58(void *, float);
extern char *sub_492148(unsigned int, void *);
extern char *sub_494F00(unsigned int, int);
extern char *sub_494F48(unsigned int, void *);
}

extern "C" char *sub_493FF8(struct sub_493FF8_s1 *p0,
                            int p1,
                            int p2,
                            float f0,
                            float f1)
{
    unsigned int v0 = p0->f_94;
    char *r0 = sub_494F00(v0, p1);
    char *r1 = sub_48F4C0(r0);
    struct sub_493FF8_s0 *r2 = (struct sub_493FF8_s0 *)(sub_494F48(v0, r1));
    unsigned int v1 = r2->f_48;
    char *r3 = sub_492148(v1, (void *)p2);
    sub_491CE0(r3, f0);
    sub_491E58(r3, f1);
    return r3;
}
