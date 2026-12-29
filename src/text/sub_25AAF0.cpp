/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of eight calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_25AAF0`
 * Address  : 0x0025AAF0
 * Extent   : 0x0025AAF0 .. 0x0025AC20 (304 bytes, 76 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_24F998`, at 0x0024F998 (disc)
 * Callee   : `sub_24FBE8`, at 0x0024FBE8 (disc)
 * Callee   : `sub_250B18`, at 0x00250B18 (disc)
 * Callee   : `sub_251688`, at 0x00251688 (disc)
 * Callee   : `sub_252388`, at 0x00252388 (disc)
 * Callee   : `sub_252858`, at 0x00252858 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008982B0, 0x008982B4, 0x008982B8, 0x008982BC,
 *            0x008982C4, 0x008982CC, 0x008982D4, 0x008982D8,
 *            0x008982E4 (disc),
 *            the slots of the nine TOC entries it reads
 * Global   : `g_10060D38`, at 0x10060D38 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 304 bytes at
 *            0x0025AAF0 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_25AAF0.cpp
 *     disc: match: 304 bytes at 0x25AAF0, and its TOC entries at 0x8982B0,
 *       0x8982B4, 0x8982B8, 0x8982BC, 0x8982C4, 0x8982CC, 0x8982D4, 0x8982D8,
 *       0x8982E4
 *
 * What the code does
 * ------------------
 * It calls `sub_252E28` and passes it two arguments: the address of a
 * local of its frame and 0x71. It writes 9 into a local of its frame. It
 * then calls `sub_24F0E8` and passes it two arguments: the address of a
 * local of its frame and the address of a local of its frame. It writes
 * the float constant 0.0 into the float field at 0x110 of the object its
 * first argument points to; it writes a value computed from its first
 * floating point argument into the float field at 0x114 of the object its
 * first argument points to. It then calls `sub_252388` and passes it two
 * arguments: the address 0x6C bytes into its first argument and the float
 * field at 0x0 of the global `g_10060D38`. It then calls `sub_24FBE8` and
 * passes it three arguments: the address 0x6C bytes into its first
 * argument; the float constant 0.0; and the float constant 0.5. It writes
 * the float constant 200.0 into the float field at 0x0 of the member 0x70
 * bytes into its first argument; it writes the float constant 135.0 into
 * the float field at 0x4 of the member 0x70 bytes into its first
 * argument; it writes the float constant 800.0 into the float field at
 * 0x8 of the member 0x70 bytes into its first argument; it writes the
 * float constant 185.0 into the float field at 0xC of the member 0x70
 * bytes into its first argument. It then calls `sub_252858` and passes it
 * two arguments: the address 0x6C bytes into its first argument and 1. It
 * then calls `sub_251688` and passes it two arguments: the address 0x6C
 * bytes into its first argument and 1. It then calls `sub_250B18` and
 * passes it two arguments: the address 0x6C bytes into its first argument
 * and its second argument. It then calls `sub_24F998` and passes it its
 * first argument.
 *
 * The extent
 * ----------
 * A frame and eight calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  `sub_24F0E8` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_24F998` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).  `sub_24FBE8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_250B18` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_251688` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  `sub_252388` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_252858` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).  `sub_252E28` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads nine entries of the TOC, the first time with
 * `lfs f30,-0x7C54(r2)`; they do not follow each other.  The compiler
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
 * The frame
 * ---------
 * The locals `l0` and `l1` are in the frame of 320 bytes, above the 112
 * bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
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
 * * The arguments of `sub_24F0E8`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The arguments of `sub_252858`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_25AAF0_l1` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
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
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_25AAF0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_25AAF0_l1 {
    char pad_0[8];
    unsigned int f_8;
    char pad_c[116];
};

extern "C" {
extern char g_10060D38[];
extern void sub_24F0E8(void *, void *);
extern void sub_24F998(void *);
extern void sub_24FBE8(void *, float, float);
extern void sub_250B18(void *, void *);
extern void sub_251688(void *, int);
extern void sub_252388(void *, float);
extern void sub_252858(void *, int);
extern void sub_252E28(void *, int);
}

extern "C" void sub_25AAF0(char *p0, int p1, float f0)
{
    char l0[16];
    struct sub_25AAF0_l1 l1;
    sub_252E28(&l1, 0x71);
    l1.f_8 = 9;
    sub_24F0E8(l0, &l1);
    char *q0 = p0 + 0x6C;
    *(float *)(p0 + 0x110) = 0.0f;
    *(float *)(p0 + 0x114) = ((f0 + 0.15f) + 1.0f);
    sub_252388(q0, *(const float *)g_10060D38);
    sub_24FBE8(q0, 0.0f, 0.5f);
    char *q1 = p0 + 0x70;
    *(float *)q1 = 200.0f;
    *(float *)(q1 + 0x4) = 135.0f;
    *(float *)(q1 + 0x8) = 800.0f;
    *(float *)(q1 + 0xC) = 185.0f;
    sub_252858(q0, 1);
    sub_251688(q0, 1);
    sub_250B18(q0, (void *)p1);
    sub_24F998(p0);
}
