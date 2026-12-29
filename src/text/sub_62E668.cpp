/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_62E668`
 * Address  : 0x0062E668
 * Extent   : 0x0062E668 .. 0x0062E720 (184 bytes, 46 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_769FCC`, at 0x00769FCC (disc)
 * Callee   : `sub_783388`, at 0x00783388 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A9524, 0x008A9528, 0x008A9530, 0x008A9534 (disc),
 *            the slots of the four TOC entries it reads
 * Global   : `g_10722498`, at 0x10722498 (disc)
 * Global   : `g_10731E40`, at 0x10731E40 (disc)
 * Global   : `g_10731E54`, at 0x10731E54 (disc)
 * Global   : `g_10731E58`, at 0x10731E58 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 184 bytes at
 *            0x0062E668 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_62E668.cpp
 *     disc: match: 184 bytes at 0x62E668, and its TOC entries at 0x8A9524,
 *       0x8A9528, 0x8A9530, 0x8A9534
 *
 * What the code does
 * ------------------
 * It calls `sub_769FCC` and passes it two arguments: the 32-bit field at
 * 0xD0 of the global `g_10722498` and the address of its first argument.
 * It writes the 32-bit field at 0x0 of an object into a local of its
 * frame. It then calls `sub_783388` and passes it three arguments: the
 * result of the first call; the 32-bit field at 0x0 of the global
 * `g_10731E40`; and the address of a local of its frame. It writes 0 into
 * a local of its frame; it writes 0 into a local of its frame. It then
 * calls `sub_783388` and passes it three arguments: the result of the
 * first call; the 32-bit field at 0x0 of the global `g_10731E54`; and the
 * address of a local of its frame. It then calls `sub_783388` and passes
 * it three arguments: the result of the first call; the 32-bit field at
 * 0x0 of the global `g_10731E58`; and the address of a local of its
 * frame.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lwz r28,-0x6938(r2)`; they do not follow each other.  The compiler
 * writes a file's entries in the order of their first use, so other
 * functions of the game's file read the entries between them first.  The
 * base is the module descriptor's for this function - one of the disc's
 * three - and the gate checks it; each slot is the base plus a
 * displacement of the code, the `Slots` line.  The gate compiles the file
 * to the compiler's assembly, gives each entry (`.tc32`) a section of its
 * own, and links each at the slot of the `Slots` line that holds its
 * value on the disc, one slot each; the SDK's linker computes the
 * displacements from the base, which it takes 0x8000 past the start of
 * the output's `.got`.  The bytes of the entries are compared too: an
 * entry that holds the address of a global is relocated to the global,
 * which the link places at its disc address.
 *
 * The frame
 * ---------
 * The code takes the address of its first argument: the compiler stores
 * it in its home, the doubleword of the caller's parameter area at 48
 * bytes plus eight for each argument before it, above the stack pointer
 * the function finds, and hands over that address.  The locals `l0`, `l1`
 * and `l2` are in the frame of 160 bytes, above the 112 bytes it starts
 * with - the link area and the parameter area of the calls it makes - and
 * below the registers it saves; the size of the frame is the compiler's,
 * from the locals' sizes.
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
 * * The arguments of `sub_783388`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7`, `r8`, `r9`, `r10` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_62E668_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_62E668` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_62E668_s0;
struct sub_62E668_s0 {
    char pad_0[0x4];
    unsigned int f_4;
    char pad_8[0xC8];
    unsigned int f_d0;
};

extern "C" {
extern struct sub_62E668_s0 g_10722498[];
extern unsigned int g_10731E40;
extern unsigned int g_10731E54;
extern unsigned int g_10731E58;
extern char *sub_769FCC(unsigned int, unsigned int *);
extern void sub_783388(void *, unsigned int, unsigned int *);
}

extern "C" void sub_62E668(unsigned int p0, int p1)
{
    unsigned int l0;
    unsigned int l1;
    unsigned int l2;
    char *r0 = sub_769FCC(g_10722498->f_d0, &p0);
    l0 = *(const unsigned int *)(((p1 << 2) + g_10722498->f_4));
    sub_783388(r0, g_10731E40, &l0);
    l2 = 0;
    l1 = 0;
    sub_783388(r0, g_10731E54, &l2);
    sub_783388(r0, g_10731E58, &l1);
}
