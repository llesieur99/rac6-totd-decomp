/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006C79C0
 * Extent   : 0x006C79C0 .. 0x006C7A78 (184 bytes, 46 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_695F18`, at 0x00695F18 (disc)
 * Callee   : `sub_83978C`, at 0x0083978C (disc)
 * Callee   : `sub_839D0C`, at 0x00839D0C (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008AA8B4, 0x008AA8B8, 0x008AA8C0 (disc),
 *            the slots of the three TOC entries it reads
 * Function : `sub_6C7770`, at 0x006C7770 (disc), its descriptor at 0x0087FCA0
 * Function : `sub_6C7A78`, at 0x006C7A78 (disc), its descriptor at 0x0087FCD0
 * Function : `sub_6C7BC0`, at 0x006C7BC0 (disc), its descriptor at 0x0087FCD8
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 184 bytes at
 *            0x006C79C0 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6C79C0.c
 *     disc: match: 184 bytes at 0x6C79C0, and its TOC entries at 0x8AA8B4,
 *       0x8AA8B8, 0x8AA8C0
 *
 * What the code does
 * ------------------
 * It writes 1 into the 32-bit field at 0x10 of the object its first
 * argument points to; it writes -1 into the 32-bit field at 0x14 of the
 * object its first argument points to. It calls `sub_695F18` and passes
 * it three arguments: the 32-bit field at 0x0 of its first argument; the
 * address of a local of its frame; and the address of a local of its
 * frame. It then calls `sub_839D0C` and passes it nine arguments: 0; 0;
 * the address of a local of its frame; the address of a local of its
 * frame; the address of the function `sub_6C7770`; the address of the
 * function `sub_6C7A78`; the address of the function `sub_6C7BC0`; the
 * 32-bit field at 0x4C of the object pointed to by the pointer at 0x0 of
 * its first argument; and its first argument. It writes 0 into the 32-bit
 * field at 0x10 of the object its first argument points to. It then calls
 * `sub_83978C` and passes it 0.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  `sub_83978C` is not a function
 * of the game but the import stub of a system library's function: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).  `sub_839D0C` is not a function of the game but the
 * import stub of a system library's function: the call goes through it,
 * and the link step writes the TOC restore after the call, as the disc
 * has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lwz r9,-0x55A4(r2)`; they do not follow each other.  The compiler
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
 * entry that holds the address of a function holds its descriptor's - in
 * C, the function's name - and the link places the name at the descriptor
 * the disc has for it, the `Function` line; the gate checks that this
 * descriptor's first word is the function's code and its second a TOC
 * base.
 *
 * The frame
 * ---------
 * The locals `l0` and `l1` are in the frame of 240 bytes, above the 112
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
 * * The arguments of `sub_695F18`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r9` is its own.
 * * The result of `sub_839D0C`, which the code ignores.  The routine
 *   returns a value: another caller reads `r3` after it calls it
 *   (docs/COMPILER.md, an ignored result); the type of the value is not
 *   known.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6C79C0_s0`, `struct sub_6C79C0_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The functions whose address the code takes.  Their types are not
 *   known: `void (void)` is written, and the address of a function is the
 *   same whatever its type.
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
 * * The name.  `sub_6C79C0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6C79C0_s0;
struct sub_6C79C0_s1;
struct sub_6C79C0_s0 {
    char pad_0[0x4C];
    unsigned int f_4c;
};
struct sub_6C79C0_s1 {
    struct sub_6C79C0_s0 *f_0;
    char pad_4[0xC];
    union {
        float f;
        unsigned int u;
    } f_10;
    unsigned int f_14;
};

extern void sub_6C7770(void);
extern void sub_6C7A78(void);
extern void sub_6C7BC0(void);
extern void sub_695F18(char *, char *, char *);
extern void sub_83978C(int);
extern int sub_839D0C(int,
                      int,
                      char *,
                      char *,
                      char *,
                      char *,
                      char *,
                      unsigned int,
                      char *);

void sub_6C79C0(int n_p0)
{
    struct sub_6C79C0_s1 *p0 = (struct sub_6C79C0_s1 *)n_p0;
    char l0[16];
    char l1[48];
    struct sub_6C79C0_s0 *v0 = p0->f_0;
    p0->f_14 = -1;
    p0->f_10.u = 1;
    sub_695F18(v0, l0, l1);
    sub_839D0C(0, 0, l0, l1, sub_6C7770, sub_6C7A78, sub_6C7BC0, v0->f_4c, p0);
    p0->f_10.f = 0.0f;
    sub_83978C(0);
}
