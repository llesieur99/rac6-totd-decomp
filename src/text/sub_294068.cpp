/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of nine calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_294068`
 * Address  : 0x00294068
 * Extent   : 0x00294068 .. 0x00294178 (272 bytes, 68 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F2B8`, at 0x0024F2B8 (disc)
 * Callee   : `sub_250718`, at 0x00250718 (disc)
 * Callee   : `sub_2511B8`, at 0x002511B8 (disc)
 * Callee   : `sub_2515A8`, at 0x002515A8 (disc)
 * Callee   : `sub_252088`, at 0x00252088 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008995F0, 0x0089960C (disc),
 *            the slots of the two TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 272 bytes at
 *            0x00294068 are reproduced, the linked TOC entries hold what
 *            the disc's hold at their slots and the linked strings are
 *            the disc's bytes at the addresses the entries hold.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_294068.cpp
 *     disc: match: 272 bytes at 0x294068, and its TOC entries at 0x8995F0,
 *       0x89960C, and its strings at 0x1001BDB8, 0x1001BE18
 *
 * What the code does
 * ------------------
 * It calls `sub_24F2B8` and passes it the pointer at 0x4 of its first
 * argument, advanced by 0x8. It then calls `sub_2511B8` and passes it
 * four arguments: 1; the address of a local of its frame; the string
 * `"func_%08d"`; and its first argument. It then calls `sub_2511B8` and
 * passes it four arguments: 1; the address of a local of its frame; the
 * string `"thread_%08d"`; and its first argument. It then calls
 * `sub_250718` and passes it two arguments: the 32-bit field at 0x4 of
 * the object pointed to by the pointer at 0x4 of its first argument and
 * the address of a local of its frame. It then calls `sub_252088` and
 * passes it the 32-bit field at 0x4 of the object pointed to by the
 * pointer at 0x4 of its first argument. It then calls `sub_2515A8` and
 * passes it two arguments: the 32-bit field at 0x4 of the object pointed
 * to by the pointer at 0x4 of its first argument and -0x2711. It then
 * calls `sub_250718` and passes it two arguments: the 32-bit field at 0x4
 * of the object pointed to by the pointer at 0x4 of its first argument
 * and the address of a local of its frame. It then calls `sub_252088` and
 * passes it the 32-bit field at 0x4 of the object pointed to by the
 * pointer at 0x4 of its first argument. It then calls `sub_2515A8` and
 * passes it two arguments: the 32-bit field at 0x4 of the object pointed
 * to by the pointer at 0x4 of its first argument and -0x2711. It writes 0
 * into the byte at 0x189 of the object its first argument points to; it
 * writes 0 into the byte at 0x18A of the object its first argument points
 * to; it writes 0 into the byte at 0x18B of the object its first argument
 * points to.
 *
 * The extent
 * ----------
 * A frame and nine calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  `sub_24F2B8` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_250718` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).  `sub_2511B8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_2515A8` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_252088` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lwz r5,-0x6914(r2)`; they do not follow each other.  The compiler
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
 * entry that holds the address of a string is relocated to the literal of
 * the source; the gate gives each literal (what a label of `.rodata`
 * opens) a section of its own too, the link places it at the address the
 * disc's entry at the slot holds, and the gate compares its bytes with
 * the disc's there.
 *
 * The frame
 * ---------
 * The locals `l0` and `l1` are in the frame of 432 bytes, above the 112
 * bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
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
 * * The arguments of `sub_24F2B8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7` is its own.
 * * The result of `sub_2511B8`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_294068_s0`, `struct sub_294068_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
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
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_294068` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_294068_s0;
struct sub_294068_s1;
struct sub_294068_s0 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_294068_s1 {
    char pad_0[0x4];
    struct sub_294068_s0 *f_4;
    char pad_8[0x181];
    unsigned char f_189;
    unsigned char f_18a;
    unsigned char f_18b;
};

extern "C" {
extern void sub_24F2B8(void *);
extern void sub_250718(unsigned int, void *);
extern int sub_2511B8(int, void *, const char *, ...);
extern void sub_2515A8(unsigned int, int);
extern void sub_252088(unsigned int);
}

extern "C" void sub_294068(struct sub_294068_s1 *p0)
{
    char l0[128];
    char l1[128];
    char *v0 = (char *)p0->f_4;
    char *q0 = v0 + 0x8;
    sub_24F2B8(q0);
    struct sub_294068_s0 *v1 = p0->f_4;
    unsigned int v2 = v1->f_4;
    sub_2511B8(1, l0, "func_%08d", p0);
    sub_2511B8(1, l1, "thread_%08d", p0);
    sub_250718(v2, l0);
    sub_252088(v2);
    sub_2515A8(v2, -0x2711);
    sub_250718(v2, l1);
    sub_252088(v2);
    sub_2515A8(v2, -0x2711);
    p0->f_18a = 0;
    p0->f_18b = 0;
    p0->f_189 = 0;
}
