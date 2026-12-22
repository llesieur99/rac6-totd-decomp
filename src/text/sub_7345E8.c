/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls eight functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007345E8
 * Extent   : 0x007345E8 .. 0x007346DC (244 bytes, 61 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668698`, at 0x00668698 (disc)
 * Callee   : `sub_669090`, at 0x00669090 (disc)
 * Callee   : `sub_66A058`, at 0x0066A058 (disc)
 * Callee   : `sub_66A160`, at 0x0066A160 (disc)
 * Callee   : `sub_66B078`, at 0x0066B078 (disc)
 * Callee   : `sub_66B738`, at 0x0066B738 (disc)
 * Callee   : `sub_7477B8`, at 0x007477B8 (disc)
 * Callee   : `sub_7479E8`, at 0x007479E8 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC08C (disc), the TOC entry it reads
 * Strings  : 0x1002AEB0 (disc), the file's string literals
 * File TOC : 0x00856E70 (disc), the file's own TOC (-mminimal-toc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 244 bytes at
 *            0x007345E8 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC08C, the linked strings are the
 *            disc's bytes at 0x1002AEB0 and the linked file's TOC is the
 *            disc's bytes at 0x00856E70.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7345E8.c
 *     disc: match: 244 bytes at 0x7345E8, and its TOC entries at 0x8AC08C,
 *       and its strings at 0x1002AEB0,
 *       and its file's TOC at 0x856E70
 *
 * What the code does
 * ------------------
 * It calls `sub_7477B8` and `sub_66B738` and `sub_66A058` and
 * `sub_66A160` and `sub_669090` and `sub_66B078` and `sub_668698` and
 * `sub_7479E8` and returns `r5`. It returns an `unsigned long long`.
 *
 * The extent
 * ----------
 * A frame and eight calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3DD0(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, a global's address on four
 * bytes and a float on eight, and in the TOC one entry for the file, the
 * address 0x8000 past their start (`.tc32`).  The code reads one entry
 * there, through the pointer, from -0x8000 on: they are the first of the
 * file's.  The link places the TOC entry at the slot and the file's TOC
 * at 0x856E70, the `File TOC` line, and the gate compares the bytes of
 * both with the disc's: the pointer is the disc's, and the entries hold
 * what the disc's hold.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 176 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_668698`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_669090`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_66A058`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_66A160`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_66B078`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_66B738`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The level.  Only `-O1` gives these bytes: the same source at `-O2`
 *   fails (docs/COMPILER.md, the optimisation level is a property of the
 *   file).
 * * The TOC.  `-mminimal-toc` is the file's: the code reads its entries
 *   through a pointer to the file's own TOC, which only that option
 *   writes, and the same source without it fails (docs/COMPILER.md, the
 *   minimal TOC).  The entries it reads are the first of the file's TOC,
 *   where a file that holds this function alone lays them; what the other
 *   functions of the game's file read is not reproduced here.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_7345E8_s0`, `struct sub_7345E8_s1`,
 *   `struct sub_7345E8_s2`, `struct sub_7345E8_s3`,
 *   `struct sub_7345E8_s4`, `struct sub_7345E8_s5`,
 *   `struct sub_7345E8_s6` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_7345E8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_7345E8_s0;
struct sub_7345E8_s1;
struct sub_7345E8_s2;
struct sub_7345E8_s3;
struct sub_7345E8_s4;
struct sub_7345E8_s5;
struct sub_7345E8_s6;
struct sub_7345E8_s0 {
    unsigned int f_0;
};
struct sub_7345E8_s1 {
    unsigned int f_0;
};
struct sub_7345E8_s2 {
    unsigned int f_0;
};
struct sub_7345E8_s3 {
    unsigned int f_0;
};
struct sub_7345E8_s4 {
    unsigned int f_0;
};
struct sub_7345E8_s5 {
    unsigned int f_0;
};
struct sub_7345E8_s6 {
    struct sub_7345E8_s5 *f_0;
};

extern void sub_668698(unsigned int, int);
extern void sub_669090(unsigned int, int, int);
extern void sub_66A058(unsigned int, int);
extern void sub_66A160(unsigned int, int);
extern unsigned long long sub_66B078(unsigned int, int);
extern void sub_66B738(unsigned int, char *);
extern void sub_7477B8(char *, unsigned int, char *, int);
extern void sub_7479E8(char *);

unsigned long long sub_7345E8(struct sub_7345E8_s6 *p0)
{
    unsigned int l0;
    sub_7477B8(&l0, p0->f_0, p0, 1);
    sub_66B738(((struct sub_7345E8_s0 *)p0->f_0)->f_0, "tostring");
    sub_66A058(((struct sub_7345E8_s1 *)p0->f_0)->f_0, -0x2711);
    sub_66A160(((struct sub_7345E8_s2 *)p0->f_0)->f_0, -2);
    sub_669090(((struct sub_7345E8_s3 *)p0->f_0)->f_0, 1, -1);
    unsigned long long r5 =
        sub_66B078(((struct sub_7345E8_s4 *)p0->f_0)->f_0, -1);
    sub_668698((p0->f_0)->f_0, -2);
    sub_7479E8(&l0);
    return r5;
}
