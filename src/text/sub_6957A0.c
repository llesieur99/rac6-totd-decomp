/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006957A0
 * Extent   : 0x006957A0 .. 0x006958C8 (296 bytes, 74 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5AA3C0`, at 0x005AA3C0 (disc)
 * Callee   : `sub_5C3D18`, at 0x005C3D18 (disc)
 * Callee   : `sub_5C3DA8`, at 0x005C3DA8 (disc)
 * Callee   : `sub_695F18`, at 0x00695F18 (disc)
 * Callee   : `sub_83978C`, at 0x0083978C (disc)
 * Callee   : `sub_839D2C`, at 0x00839D2C (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008AA480, 0x008AA484, 0x008AA488, 0x008AA48C (disc),
 *            the slots of the four TOC entries it reads
 * Function : `sub_6953C8`, at 0x006953C8 (disc), its descriptor at 0x0087EC40
 * Function : `sub_695A00`, at 0x00695A00 (disc), its descriptor at 0x0087EC60
 * Function : `sub_695BF8`, at 0x00695BF8 (disc), its descriptor at 0x0087EC68
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 296 bytes at
 *            0x006957A0 are reproduced, the linked TOC entries hold what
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6957A0.c
 *     disc: match: 296 bytes at 0x6957A0, and its TOC entries at 0x8AA480,
 *       0x8AA484, 0x8AA488, 0x8AA48C, and its strings at 0x10027918
 *
 * What the code does
 * ------------------
 * It calls `sub_5C3DA8` and `sub_695F18` and `sub_839D2C` and writes two
 * fields. It tests `v2 != -1`: when it holds, it tests again. It calls
 * `sub_5C3D18` and `sub_83978C` and writes one field.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_83978C` is not a function of the game but the import
 * stub of a system library's function: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_839D2C` is
 * not a function of the game but the import stub of a system library's
 * function: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lwz r6,-0x59D0(r2)`; they follow each other, but the code first reads
 * them in another order than the disc lays them.  The compiler writes a
 * file's entries in the order of their first use, so another function of
 * the game's file reads one of them first, or the compiler's order of
 * their first use is not the code's.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * each slot is the base plus a displacement of the code, the `Slots`
 * line.  The gate compiles the file to the compiler's assembly, gives
 * each entry (`.tc32`) a section of its own, and links each at the slot
 * of the `Slots` line that holds its value on the disc, one slot each;
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a function
 * holds its descriptor's - in C, the function's name - and the link
 * places the name at the descriptor the disc has for it, the `Function`
 * line; the gate checks that this descriptor's first word is the
 * function's code and its second a TOC base; an entry that holds the
 * address of a string is relocated to the literal of the source; the gate
 * gives each literal (what a label of `.rodata` opens) a section of its
 * own too, the link places it at the address the disc's entry at the slot
 * holds, and the gate compares its bytes with the disc's there.
 *
 * The frame
 * ---------
 * The locals `l0` and `l1` are in the frame of 224 bytes, above the 112
 * bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The arguments of `sub_695F18`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6957A0_s0`, `struct sub_6957A0_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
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
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_6957A0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6957A0_s0;
struct sub_6957A0_s1;
struct sub_6957A0_s0 {
    char pad_0[0x4C];
    unsigned int f_4c;
    char pad_50[0x9C];
    unsigned int f_ec;
    unsigned int f_f0;
};
struct sub_6957A0_s1 {
    struct sub_6957A0_s0 *f_0;
    char pad_4[0xC];
    unsigned int f_10;
    unsigned int f_14;
};

extern void sub_6953C8(void);
extern void sub_695A00(void);
extern void sub_695BF8(void);
extern int sub_5AA3C0(int, char *, char *, ...);
extern void sub_5C3D18(void);
extern void sub_5C3DA8(void);
extern void sub_695F18(char *, char *, char *);
extern void sub_83978C(int);
extern int sub_839D2C(int,
                      char *,
                      char *,
                      char *,
                      char *,
                      char *,
                      unsigned int,
                      char *);

void sub_6957A0(int n_p0)
{
    struct sub_6957A0_s1 *p0 = (struct sub_6957A0_s1 *)n_p0;
    char l0[16];
    char l1[48];
    sub_5C3DA8();
    struct sub_6957A0_s0 *v0 = p0->f_0;
    p0->f_14 = -1;
    p0->f_10 = 1;
    sub_695F18(v0, l0, l1);
    unsigned int v1 = v0->f_4c;
    int r2 = sub_839D2C(0, l0, l1, sub_695A00, sub_6953C8, sub_695BF8, v1, p0);
    unsigned int v2 = p0->f_14;
    if (v2 != -1) {
        if (r2 == 0) {
            v0->f_f0 = 1;
            unsigned int v3 = p0->f_14;
            char *q0 = (char *)v0 + 0x7D;
            char *q1 = (char *)v0 + 0x9D;
            v0->f_ec = v3;
            if (v3 != -1) {
                int r3 = sub_5AA3C0(2, q1, "%s%d", q0, v3);
            }
        }
    }
    p0->f_10 = 0;
    sub_5C3D18();
    sub_83978C(0);
}
