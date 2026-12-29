/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls a function through a pointer.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5F4C58`
 * Address  : 0x005F4C58
 * Extent   : 0x005F4C58 .. 0x005F4D20 (200 bytes, 50 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A8D70 (disc), the TOC entry it reads
 * Global   : `g_106F6004`, at 0x106F6004 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 200 bytes at
 *            0x005F4C58 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A8D70.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with its TOC entry
 * at the slot and the TOC base at the disc's; the code is compared with
 * the disc's bytes, and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5F4C58.cpp
 *     disc: match: 200 bytes at 0x5F4C58, and its TOC entries at 0x8A8D70
 *
 * What the code does
 * ------------------
 * It calls a function through a pointer.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  A call through a pointer owes
 * nothing to the link step: the pointer is the address of the function's
 * descriptor, `bctrl` jumps to the address in its first word with its
 * second in `r2`, the callee's TOC, and the caller's TOC waits in its
 * save slot at `0x28(r1)`, where the compiler stores it before the call
 * and loads it back after (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r29,-0x70EC(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a global is
 * relocated to the global, which the link places at its disc address.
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_5F4C58_s0`, `struct sub_5F4C58_s1`,
 *   `struct sub_5F4C58_s2`, `struct sub_5F4C58_s3`,
 *   `struct sub_5F4C58_s4`, `struct sub_5F4C58_s5`,
 *   `struct sub_5F4C58_s6`, `struct sub_5F4C58_s7`,
 *   `struct sub_5F4C58_s8` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_5F4C58` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_5F4C58_s0;
struct sub_5F4C58_s1;
struct sub_5F4C58_s2;
struct sub_5F4C58_s3;
struct sub_5F4C58_s4;
struct sub_5F4C58_s5;
struct sub_5F4C58_s6;
struct sub_5F4C58_s7;
struct sub_5F4C58_s8;
struct sub_5F4C58_s0 {
    struct sub_5F4C58_s1 *f_0;
    struct sub_5F4C58_s3 *f_4;
    struct sub_5F4C58_s4 *f_8;
    struct sub_5F4C58_s2 *f_c;
};
struct sub_5F4C58_s1 {
    struct sub_5F4C58_s5 *f_0;
};
struct sub_5F4C58_s2 {
    struct sub_5F4C58_s6 *f_0;
};
struct sub_5F4C58_s3 {
    struct sub_5F4C58_s7 *f_0;
};
struct sub_5F4C58_s4 {
    struct sub_5F4C58_s8 *f_0;
};
struct sub_5F4C58_s5 {
    char pad_0[0x10];
    char *f_10;
};
struct sub_5F4C58_s6 {
    char pad_0[0x10];
    char *f_10;
};
struct sub_5F4C58_s7 {
    char pad_0[0x10];
    char *f_10;
};
struct sub_5F4C58_s8 {
    char pad_0[0x10];
    char *f_10;
};

extern "C" {
extern struct sub_5F4C58_s0 g_106F6004[];
}

extern "C" void sub_5F4C58(void)
{
    struct sub_5F4C58_s1 *v0 = g_106F6004->f_0;
    struct sub_5F4C58_s5 *v1 = v0->f_0;
    char *v2 = v1->f_10;
    ((void (*)(void *))v2)(v0);
    struct sub_5F4C58_s3 *v3 = g_106F6004->f_4;
    struct sub_5F4C58_s7 *v4 = v3->f_0;
    char *v5 = v4->f_10;
    ((void (*)(void *))v5)(v3);
    struct sub_5F4C58_s4 *v6 = g_106F6004->f_8;
    struct sub_5F4C58_s8 *v7 = v6->f_0;
    char *v8 = v7->f_10;
    ((void (*)(void *))v8)(v6);
    struct sub_5F4C58_s2 *v9 = g_106F6004->f_c;
    struct sub_5F4C58_s6 *v10 = v9->f_0;
    char *v11 = v10->f_10;
    ((void (*)(void *))v11)(v9);
}
