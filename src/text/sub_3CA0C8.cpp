/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_3CA0C8`
 * Address  : 0x003CA0C8
 * Extent   : 0x003CA0C8 .. 0x003CA188 (192 bytes, 48 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F8D8`, at 0x0024F8D8 (disc)
 * Callee   : `sub_4F4490`, at 0x004F4490 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A3A54, 0x008A3A64, 0x008A3A68 (disc),
 *            the slots of the three TOC entries it reads
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Function : `sub_3CA188`, at 0x003CA188 (disc), its descriptor at 0x008724A0
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 192 bytes at
 *            0x003CA0C8 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_3CA0C8.cpp
 *     disc: match: 192 bytes at 0x3CA0C8, and its TOC entries at 0x8A3A54,
 *       0x8A3A64, 0x8A3A68
 *
 * What the code does
 * ------------------
 * It calls `sub_24F8D8`. It tests `p0->f_124 >= p0->f_128`: when it
 * holds, it calls a function through a pointer; otherwise it calls
 * `sub_4F4490`.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).  `sub_24F8D8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * Its last 4 bytes are a `nop` the assembler writes, and the disc has it
 * before the next function: the compiler aligns on eight bytes a label
 * only a branch reaches (`.p2align 3`), the function's section takes that
 * alignment, and its size is rounded to it.
 *
 * The TOC ------- The function reads three entries of the TOC, the first
 * time with `lwz r3,0x3B44(r2)`; they do not follow each other.  The
 * compiler writes a file's entries in the order of their first use, so
 * other functions of the game's file read the entries between them first.
 * The base is the module descriptor's for this function - one of the
 * disc's three - and the gate checks it; each slot is the base plus a
 * displacement of the code, the `Slots` line.  The gate compiles the file
 * to the compiler's assembly, gives each entry (`.tc32`) a section of its
 * own, and links each at the slot of the `Slots` line that holds its
 * value on the disc, one slot each; the SDK's linker computes the
 * displacements from the base, which it takes 0x8000 past the start of
 * the output's `.got`.  The bytes of the entries are compared too: an
 * entry that holds the address of a global is relocated to the global,
 * which the link places at its disc address; an entry that holds a
 * constant is the constant itself, so the literal of the source is
 * checked bit for bit; an entry that holds the address of a function
 * holds its descriptor's - the function's name - and the link places the
 * name at the descriptor the disc has for it, the `Function` line; the
 * gate checks that this descriptor's first word is the function's code
 * and its second a TOC base.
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
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_3CA0C8_s0`, `struct sub_3CA0C8_s1`,
 *   `struct sub_3CA0C8_s2` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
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
 * * The name.  `sub_3CA0C8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_3CA0C8_s0;
struct sub_3CA0C8_s1;
struct sub_3CA0C8_s2;
struct sub_3CA0C8_s0 {
    char pad_0[0xC];
    char *f_c;
};
struct sub_3CA0C8_s1 {
    char pad_0[0x3C];
    float f_3c;
    char pad_40[0x14];
    unsigned int f_54;
};
struct sub_3CA0C8_s2 {
    struct sub_3CA0C8_s0 *f_0;
    char pad_4[0x4];
    struct sub_3CA0C8_s1 *f_8;
    char pad_c[0x118];
    float f_124;
    float f_128;
};

extern "C" {
extern void sub_3CA188(void);
extern char g_10731DA0[];
extern void sub_24F8D8(void *, void *, float);
extern void sub_4F4490(int, void *, unsigned int, void *, float, int, void *);
}

extern "C" void sub_3CA0C8(struct sub_3CA0C8_s2 *p0)
{
    char *q0 = (char *)p0 + 0x124;
    sub_24F8D8(g_10731DA0, q0, 1.0f);
    if (p0->f_124 >= p0->f_128) {
        struct sub_3CA0C8_s0 *v0 = p0->f_0;
        char *v1 = v0->f_c;
        ((void (*)(void *))v1)(p0);
    } else {
        struct sub_3CA0C8_s1 *v2 = p0->f_8;
        char *q1 = (char *)v2 + 0x30;
        sub_4F4490(0x62, (void *)sub_3CA188, v2->f_54, q1, v2->f_3c, 0, q1);
    }
}
