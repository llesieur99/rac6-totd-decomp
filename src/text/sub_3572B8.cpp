/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a switch: it calls seven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_3572B8`
 * Address  : 0x003572B8
 * Extent   : 0x003572B8 .. 0x00357418 (352 bytes, 88 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_24F4F8`, at 0x0024F4F8 (disc)
 * Callee   : `sub_250308`, at 0x00250308 (disc)
 * Callee   : `sub_250D58`, at 0x00250D58 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_2D1490`, at 0x002D1490 (disc)
 * Callee   : `sub_309A78`, at 0x00309A78 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A17B8, 0x008A17BC, 0x008A17C0, 0x008A17C4,
 *            0x008A17C8, 0x008A17CC (disc),
 *            the slots of the six TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 352 bytes at
 *            0x003572B8 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_3572B8.cpp
 *     disc: match: 352 bytes at 0x3572B8, and its TOC entries at 0x8A17B8,
 *       0x8A17BC, 0x8A17C0, 0x8A17C4, 0x8A17C8, 0x8A17CC
 *
 * What the code does
 * ------------------
 * It calls `sub_309A78` and `sub_24F4F8` and `sub_252E28` and
 * `sub_24F0E8` and `sub_2D1490` and writes one field. It switches on
 * `r6`: three values have a case each; for the others it moves its
 * variable on. It calls `sub_250308` and `sub_250D58` and writes one
 * field.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24F0E8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_24F4F8` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_250308` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  `sub_250D58` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_252E28` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).
 *
 * The TOC
 * -------
 * The function reads six entries of the TOC, the first time with
 * `lfs f13,0x1898(r2)`; they follow each other, but the code first reads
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
 * entries are compared too: an entry that holds a constant is the
 * constant itself, so the literal of the source is checked bit for bit.
 *
 * The frame
 * ---------
 * The local `l2` is in the frame of 304 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The arguments of `sub_309A78`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The result of `sub_24F0E8`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The object returned.  `sub_24F0E8` returns
 *   `struct sub_3572B8_handle`, a class of one word with a destructor of
 *   its own.  The caller hands over the address of a slot of its frame as
 *   a hidden first argument, and the compiler gives the slot of such a
 *   class the first place of the frame, as the disc has it; a plain
 *   structure's comes after the locals, in C and in C++.  The destructor
 *   is written empty, for the callers show nothing it does.  A copy
 *   constructor instead gives the same bytes; which the class has, and
 *   its name, are not known (docs/COMPILER.md, a small object returned in
 *   memory).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_3572B8_l2`, `struct sub_3572B8_s0`,
 *   `struct sub_3572B8_s1` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The `switch`.  The values each case holds are the code's.  The order
 *   of the cases is one that gives the disc's layout of the blocks; the
 *   values are plain numbers here, and the names the authors had for them
 *   are not known.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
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
 * * The name.  `sub_3572B8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_3572B8_handle {
    unsigned int f_0;
    ~sub_3572B8_handle() {}
};

struct sub_3572B8_l2 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
} __attribute__((aligned(16)));

struct sub_3572B8_s0;
struct sub_3572B8_s1;
struct sub_3572B8_s0 {
    char pad_0[0x34];
    float f_34;
};
struct sub_3572B8_s1 {
    char pad_0[0x14];
    struct sub_3572B8_s0 *f_14;
    char pad_18[0x78];
    float f_90;
};

extern "C" {
extern struct sub_3572B8_handle sub_24F0E8(void *);
extern void sub_24F4F8(unsigned int, int);
extern void sub_250308(void *, unsigned int, int);
extern void sub_250D58(void *, float, int, int, int, float);
extern void sub_252E28(void *, int);
extern int sub_2D1490(void);
extern void sub_309A78(void *);
}

extern "C" void sub_3572B8(struct sub_3572B8_s1 *p0)
{
    struct sub_3572B8_l2 l2;
    float x0;
    struct sub_3572B8_s0 *v0 = p0->f_14;
    v0->f_34 = (v0->f_34 + 0.5f);
    sub_309A78(p0);
    sub_24F4F8((unsigned int)p0->f_14, 0);
    sub_252E28(&l2, 0x37);
    l2.f_0 = (unsigned int)p0->f_14;
    l2.f_64 = 1;
    sub_24F0E8(&l2);
    sub_252E28(&l2, 1);
    l2.f_0 = (unsigned int)p0->f_14;
    l2.f_64 = 1;
    sub_24F0E8(&l2);
    int r6 = sub_2D1490();
    switch (r6) {
    case 3:
        x0 = 3.0f;
        break;
    case 11:
        x0 = 10.0f;
        break;
    case 16:
        x0 = 40.0f;
        break;
    default:
        x0 = 1.0f;
        break;
    }
    char *q0 = (char *)p0 + 0x60;
    sub_250308(q0, (unsigned int)p0->f_14, 1);
    sub_250D58(q0, x0, 0x8000, 1, 8, 0.0f);
    p0->f_90 = 0.0f;
}
