/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of eight calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0025A868
 * Extent   : 0x0025A868 .. 0x0025A964 (252 bytes, 63 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F998`, at 0x0024F998 (disc)
 * Callee   : `sub_24FBE8`, at 0x0024FBE8 (disc)
 * Callee   : `sub_24FC08`, at 0x0024FC08 (disc)
 * Callee   : `sub_250F08`, at 0x00250F08 (disc)
 * Callee   : `sub_251D48`, at 0x00251D48 (disc)
 * Callee   : `sub_252388`, at 0x00252388 (disc)
 * Callee   : `sub_2525E8`, at 0x002525E8 (disc)
 * Callee   : `sub_252858`, at 0x00252858 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008982B0, 0x008982B4, 0x008982B8, 0x008982BC,
 *            0x008982C0, 0x008982C4, 0x008982C8, 0x008982CC (disc),
 *            the slots of the eight TOC entries it reads
 * Global   : `g_10060CEC`, at 0x10060CEC (disc)
 * Global   : `g_10060D3C`, at 0x10060D3C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 252 bytes at
 *            0x0025A868 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_25A868.c
 *     disc: match: 252 bytes at 0x25A868, and its TOC entries at 0x8982B0,
 *       0x8982B4, 0x8982B8, 0x8982BC, 0x8982C0, 0x8982C4, 0x8982C8, 0x8982CC
 *
 * What the code does
 * ------------------
 * It writes the float constant 200.0 into the float field at 0x0 of the
 * member 0x70 bytes into its first argument; it writes the float constant
 * 135.0 into the float field at 0x4 of the member 0x70 bytes into its
 * first argument; it writes the float constant 800.0 into the float field
 * at 0x8 of the member 0x70 bytes into its first argument; it writes the
 * float constant 185.0 into the float field at 0xC of the member 0x70
 * bytes into its first argument. It calls `sub_252858` and passes it two
 * arguments: the address 0x6C bytes into its first argument and 1. It
 * then calls `sub_2525E8` and passes it three arguments: the address 0x6C
 * bytes into its first argument; the 32-bit field at 0x0 of the global
 * `g_10060CEC`; and 0. It then calls `sub_24FBE8` and passes it three
 * arguments: the address 0x6C bytes into its first argument; the float
 * constant 0.0; and the float constant 0.5. It then calls `sub_24FC08`
 * and passes it two arguments: the address 0x6C bytes into its first
 * argument and 1. It then calls `sub_252388` and passes it two arguments:
 * the address 0x6C bytes into its first argument and the float field at
 * 0x0 of the global `g_10060D3C`. It then calls `sub_251D48` and passes
 * it two arguments: the address 0x6C bytes into its first argument and 1.
 * It then calls `sub_24F998` and passes it the address 0x6C bytes into
 * its first argument. It then calls `sub_250F08` and passes it two
 * arguments: its first argument and the address 0x6C bytes into its first
 * argument. It writes the float constant 0.0 into the float field at
 * 0x110 of the object its first argument points to.
 *
 * The extent
 * ----------
 * A frame and eight calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  `sub_24F998` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_24FBE8` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).  `sub_24FC08` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_250F08` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_251D48` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  `sub_252388` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_2525E8` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).  `sub_252858` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads eight entries of the TOC, the first time with
 * `lfs f11,-0x7C70(r2)`; they follow each other, but the code first reads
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
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds a constant is the constant itself, so the literal
 * of the source is checked bit for bit.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The arguments of `sub_2525E8`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The arguments of `sub_252858`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The globals.  Their types are not known: each is reached as bytes,
 *   and no structure is invented for any.  `g_` and the address on the
 *   disc make their aliases.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_25A868` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char g_10060CEC[];
extern char g_10060D3C[];
extern void sub_24F998(char *);
extern void sub_24FBE8(char *, float, float);
extern void sub_24FC08(char *, int);
extern void sub_250F08(char *, char *);
extern void sub_251D48(char *, int);
extern void sub_252388(char *, float);
extern void sub_2525E8(char *, unsigned int, int);
extern void sub_252858(char *, int);

void sub_25A868(char *p0)
{
    char *q0 = p0 + 0x70;
    char *q1 = p0 + 0x6C;
    *(float *)q0 = 200.0f;
    *(float *)(q0 + 0x4) = 135.0f;
    *(float *)(q0 + 0x8) = 800.0f;
    *(float *)(q0 + 0xC) = 185.0f;
    sub_252858(q1, 1);
    sub_2525E8(q1, *(const unsigned int *)g_10060CEC, 0);
    sub_24FBE8(q1, 0.0f, 0.5f);
    sub_24FC08(q1, 1);
    sub_252388(q1, *(const float *)g_10060D3C);
    sub_251D48(q1, 1);
    sub_24F998(q1);
    sub_250F08(p0, q1);
    *(float *)(p0 + 0x110) = 0.0f;
}
