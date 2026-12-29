/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of four calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_369268`
 * Address  : 0x00369268
 * Extent   : 0x00369268 .. 0x00369348 (224 bytes, 56 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_252748`, at 0x00252748 (disc)
 * Callee   : `sub_360098`, at 0x00360098 (disc)
 * Callee   : `sub_365B88`, at 0x00365B88 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A1BF4 (disc), the first of the two TOC entries it reads
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * Global   : `g_101CB190`, at 0x101CB190 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 224 bytes at
 *            0x00369268 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A1BF4.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_369268.cpp
 *     disc: match: 224 bytes at 0x369268, and its TOC entries at 0x8A1BF4
 *
 * What the code does
 * ------------------
 * It calls `sub_252748` and passes it three arguments: the address 0x20
 * bytes into its first argument; the float field at 0x1088 of the member
 * 0x10000 bytes into the global `g_101B9EE8`; and 0. It then calls
 * `sub_365B88` and passes it its first argument. It then calls the
 * function whose pointer is the 32-bit field at 0x54 of the object
 * pointed to by the pointer at 0x0 of its first argument, and passes it
 * two arguments: its first argument and the address of the global
 * `g_101CB190`. It writes 0 into the byte at 0x62E of the object its
 * first argument points to. It then calls `sub_360098` and passes it
 * twelve arguments: the address 0x640 bytes into its first argument; 1;
 * the float field at 0x12C8 of the member 0x10000 bytes into the global
 * `g_101B9EE8`; the float field at 0x12E8 of the member 0x10000 bytes
 * into the global `g_101B9EE8`; the float field at 0x12D4 of the member
 * 0x10000 bytes into the global `g_101B9EE8`; the float field at 0x12D8
 * of the member 0x10000 bytes into the global `g_101B9EE8`; the float
 * field at 0x12DC of the member 0x10000 bytes into the global
 * `g_101B9EE8`; the float field at 0x12BC of the member 0x10000 bytes
 * into the global `g_101B9EE8`; the float field at 0x12E0 of the member
 * 0x10000 bytes into the global `g_101B9EE8`; the float field at 0x12E4
 * of the member 0x10000 bytes into the global `g_101B9EE8`; 0xFF8000FF;
 * and -1.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  A call through a pointer owes
 * nothing to the link step: the pointer is the address of the function's
 * descriptor, `bctrl` jumps to the address in its first word with its
 * second in `r2`, the callee's TOC, and the caller's TOC waits in its
 * save slot at `0x28(r1)`, where the compiler stores it before the call
 * and loads it back after (docs/ABI.md).  `sub_252748` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r12,0x1CD4(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address.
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
 *   `struct sub_369268_s0`, `struct sub_369268_s1`,
 *   `struct sub_369268_s2` stand for what a pointer points to: only the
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
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_369268` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_369268_s0;
struct sub_369268_s1;
struct sub_369268_s2;
struct sub_369268_s0 {
    char pad_0[0x11088];
    float f_11088;
    char pad_1108c[0x230];
    float f_112bc;
    char pad_112c0[0x8];
    float f_112c8;
    char pad_112cc[0x8];
    float f_112d4;
    float f_112d8;
    float f_112dc;
    float f_112e0;
    float f_112e4;
    float f_112e8;
};
struct sub_369268_s1 {
    char pad_0[0x54];
    char *f_54;
};
struct sub_369268_s2 {
    struct sub_369268_s1 *f_0;
    char pad_4[0x62A];
    unsigned char f_62e;
};

extern "C" {
extern struct sub_369268_s0 g_101B9EE8[];
extern char g_101CB190[];
extern void sub_252748(void *, float, int);
extern void sub_360098(void *,
                       int,
                       float,
                       float,
                       float,
                       float,
                       float,
                       float,
                       float,
                       float,
                       unsigned int,
                       int);
extern void sub_365B88(void *);
}

extern "C" void sub_369268(struct sub_369268_s2 *p0)
{
    char *q0 = (char *)p0 + 0x20;
    sub_252748(q0, g_101B9EE8->f_11088, 0);
    sub_365B88(p0);
    struct sub_369268_s1 *v0 = p0->f_0;
    char *v1 = v0->f_54;
    ((void (*)(void *, void *))v1)(p0, g_101CB190);
    p0->f_62e = 0;
    char *q1 = (char *)p0 + 0x640;
    sub_360098(q1,
               1,
               g_101B9EE8->f_112c8,
               g_101B9EE8->f_112e8,
               g_101B9EE8->f_112d4,
               g_101B9EE8->f_112d8,
               g_101B9EE8->f_112dc,
               g_101B9EE8->f_112bc,
               g_101B9EE8->f_112e0,
               g_101B9EE8->f_112e4,
               0xFF8000FF,
               -1);
}
