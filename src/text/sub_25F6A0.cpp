/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 15 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_25F6A0`
 * Address  : 0x0025F6A0
 * Extent   : 0x0025F6A0 .. 0x0025F884 (484 bytes, 121 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F998`, at 0x0024F998 (disc)
 * Callee   : `sub_24FBE8`, at 0x0024FBE8 (disc)
 * Callee   : `sub_250F08`, at 0x00250F08 (disc)
 * Callee   : `sub_251D48`, at 0x00251D48 (disc)
 * Callee   : `sub_252388`, at 0x00252388 (disc)
 * Callee   : `sub_2525E8`, at 0x002525E8 (disc)
 * Callee   : `sub_252858`, at 0x00252858 (disc)
 * Callee   : `sub_273190`, at 0x00273190 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00898454, 0x0089845C, 0x00898460, 0x00898464,
 *            0x00898470 (disc),
 *            the slots of the five TOC entries it reads
 * Global   : `g_10060CEC`, at 0x10060CEC (disc)
 * Global   : `g_10060D3C`, at 0x10060D3C (disc)
 * Global   : `g_10060D60`, at 0x10060D60 (disc)
 * Global   : `g_10060D64`, at 0x10060D64 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 484 bytes at
 *            0x0025F6A0 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_25F6A0.cpp
 *     disc: match: 484 bytes at 0x25F6A0, and its TOC entries at 0x898454,
 *       0x89845C, 0x898460, 0x898464, 0x898470
 *
 * What the code does
 * ------------------
 * It writes 0 into the 32-bit field at 0x0 of the member 0x70 bytes into
 * its first argument; it writes 0 into the 32-bit field at 0x4 of the
 * member 0x70 bytes into its first argument; it writes 0 into the 32-bit
 * field at 0x8 of the member 0x70 bytes into its first argument; it
 * writes 0 into the 32-bit field at 0xC of the member 0x70 bytes into its
 * first argument. It calls `sub_252858` and passes it two arguments: the
 * address 0x6C bytes into its first argument and 1. It writes five
 * fields, at offsets from 0x0 to 0x68 of two objects. It then calls
 * `sub_252858` and passes it two arguments: the address 0x6C bytes into
 * its first argument and 1. It then calls `sub_273190` and passes it the
 * address 0x6C bytes into its first argument. It then calls `sub_24F998`
 * and passes it the address 0x6C bytes into its first argument. It then
 * calls `sub_250F08` and passes it two arguments: its first argument and
 * the address 0x6C bytes into its first argument. It writes 0 into the
 * 32-bit field at 0x0 of the member 0x14E4 bytes into its first argument;
 * it writes 0 into the 32-bit field at 0x4 of the member 0x14E4 bytes
 * into its first argument; it writes 0 into the 32-bit field at 0x8 of
 * the member 0x14E4 bytes into its first argument; it writes 0 into the
 * 32-bit field at 0xC of the member 0x14E4 bytes into its first argument.
 * It then calls `sub_252858` and passes it two arguments: the address
 * 0x14E0 bytes into its first argument and 1. It then calls `sub_24F998`
 * and passes it the address 0x14E0 bytes into its first argument. It then
 * calls `sub_250F08` and passes it two arguments: the address 0x6C bytes
 * into its first argument and the address 0x14E0 bytes into its first
 * argument. It writes a value computed from the float field at 0x0 of the
 * global `g_10060D60` into the float field at 0x0 of the member 0x13F0
 * bytes into its first argument; it writes a value computed from the
 * float field at 0x0 of the global `g_10060D64` into the float field at
 * 0x4 of the member 0x13F0 bytes into its first argument; it copies the
 * float field at 0x0 of the global `g_10060D60` to the float field at 0x8
 * of the member 0x13F0 bytes into its first argument; it copies the float
 * field at 0x0 of the global `g_10060D64` to the float field at 0xC of
 * the member 0x13F0 bytes into its first argument. It then calls
 * `sub_252858` and passes it two arguments: the address 0x13EC bytes into
 * its first argument and 1. It then calls `sub_2525E8` and passes it
 * three arguments: the address 0x13EC bytes into its first argument; the
 * 32-bit field at 0x0 of the global `g_10060CEC`; and 0. It then calls
 * `sub_24FBE8` and passes it three arguments: the address 0x13EC bytes
 * into its first argument; the float constant 0.5; and the float constant
 * 0.5. It then calls `sub_252388` and passes it two arguments: the
 * address 0x13EC bytes into its first argument and the float field at 0x0
 * of the global `g_10060D3C`. It then calls `sub_251D48` and passes it
 * two arguments: the address 0x13EC bytes into its first argument and 1.
 * It then calls `sub_24F998` and passes it the address 0x13EC bytes into
 * its first argument. It then calls `sub_250F08` and passes it two
 * arguments: the address 0x6C bytes into its first argument and the
 * address 0x13EC bytes into its first argument. It writes 0 into the byte
 * at 0x14DD of the object its first argument points to; it writes -1 into
 * the 32-bit field at 0x15A0 of the object its first argument points to;
 * it writes 0 into the byte at 0x15A7 of the object its first argument
 * points to.
 *
 * The extent
 * ----------
 * A frame and 15 calls.  The start is in the module descriptor; the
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
 * import stubs).  `sub_250F08` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_251D48` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_252388` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  `sub_2525E8` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_252858` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).
 *
 * The TOC
 * -------
 * The function reads five entries of the TOC, the first time with
 * `lwz r11,-0x7AC0(r2)`; they do not follow each other.  The compiler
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
 * which the link places at its disc address; an entry that holds a
 * constant is the constant itself, so the literal of the source is
 * checked bit for bit.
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
 * * The arguments of `sub_2525E8`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The arguments of `sub_252858`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r8`, `r9`, `r10` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_25F6A0_s0`, `struct sub_25F6A0_s1`,
 *   `struct sub_25F6A0_s2`, `struct sub_25F6A0_s3`,
 *   `struct sub_25F6A0_s4`, `struct sub_25F6A0_s5`,
 *   `struct sub_25F6A0_s6`, `struct sub_25F6A0_s7`,
 *   `struct sub_25F6A0_s8`, `struct sub_25F6A0_s9` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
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
 * * The name.  `sub_25F6A0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_25F6A0_s0;
struct sub_25F6A0_s1;
struct sub_25F6A0_s2;
struct sub_25F6A0_s3;
struct sub_25F6A0_s4;
struct sub_25F6A0_s5;
struct sub_25F6A0_s6;
struct sub_25F6A0_s7;
struct sub_25F6A0_s8;
struct sub_25F6A0_s9;
struct sub_25F6A0_s0 {
    char pad_0[0x68];
    unsigned char f_68;
};
struct sub_25F6A0_s1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_25F6A0_s2 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_25F6A0_s3 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_25F6A0_s4 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_25F6A0_s5 {
    unsigned int f_0;
};
struct sub_25F6A0_s6 {
    float f_0;
};
struct sub_25F6A0_s7 {
    float f_0;
};
struct sub_25F6A0_s8 {
    float f_0;
};
struct sub_25F6A0_s9 {
    char pad_0[0x14DD];
    unsigned char f_14dd;
    char pad_14de[0xC2];
    unsigned int f_15a0;
    char pad_15a4[0x3];
    unsigned char f_15a7;
};

extern "C" {
extern struct sub_25F6A0_s5 g_10060CEC[];
extern struct sub_25F6A0_s6 g_10060D3C[];
extern struct sub_25F6A0_s7 g_10060D60[];
extern struct sub_25F6A0_s8 g_10060D64[];
extern void sub_24F998(void *);
extern void sub_24FBE8(void *, float, float);
extern void sub_250F08(void *, void *);
extern void sub_251D48(void *, int);
extern void sub_252388(void *, float);
extern void sub_2525E8(void *, unsigned int, int);
extern void sub_252858(void *, int);
extern void sub_273190(void *);
}

extern "C" void sub_25F6A0(struct sub_25F6A0_s9 *p0)
{
    struct sub_25F6A0_s1 *q0 = (struct sub_25F6A0_s1 *)((char *)p0 + 0x70);
    struct sub_25F6A0_s0 *q1 = (struct sub_25F6A0_s0 *)(0x6C + (char *)p0);
    q0->f_0 = 0.0f;
    q0->f_4 = 0.0f;
    q0->f_8 = 0.0f;
    q0->f_c = 0.0f;
    sub_252858(q1, 1);
    struct sub_25F6A0_s2 *q2 = (struct sub_25F6A0_s2 *)((char *)p0 + 0x80);
    q2->f_0 = 0.0f;
    q2->f_4 = 0.0f;
    q2->f_8 = 0.0f;
    q2->f_c = 0.0f;
    q1->f_68 = 0;
    sub_252858(q1, 1);
    sub_273190(q1);
    sub_24F998(q1);
    sub_250F08(p0, q1);
    struct sub_25F6A0_s4 *q3 = (struct sub_25F6A0_s4 *)((char *)p0 + 0x14E4);
    q3->f_0 = 0.0f;
    q3->f_4 = 0.0f;
    q3->f_8 = 0.0f;
    q3->f_c = 0.0f;
    sub_252858(((char *)p0 + 0x14E0), 1);
    sub_24F998(((char *)p0 + 0x14E0));
    sub_250F08(q1, ((char *)p0 + 0x14E0));
    float t1 = g_10060D60->f_0;
    float t0 = g_10060D64->f_0;
    struct sub_25F6A0_s3 *q5 = (struct sub_25F6A0_s3 *)((char *)p0 + 0x13F0);
    char *q6 = (char *)p0 + 0x13EC;
    q5->f_0 = -g_10060D60->f_0;
    q5->f_4 = -t0;
    q5->f_8 = t1;
    q5->f_c = t0;
    sub_252858(q6, 1);
    sub_2525E8(q6, g_10060CEC->f_0, 0);
    sub_24FBE8(q6, 0.5f, 0.5f);
    sub_252388(q6, g_10060D3C->f_0);
    sub_251D48(q6, 1);
    sub_24F998(q6);
    sub_250F08(q1, q6);
    p0->f_14dd = 0;
    p0->f_15a0 = -1;
    p0->f_15a7 = 0;
}
