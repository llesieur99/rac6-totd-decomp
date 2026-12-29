/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_6904F8`
 * Address  : 0x006904F8
 * Extent   : 0x006904F8 .. 0x00690670 (376 bytes, 94 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_690E28`, at 0x00690E28 (disc)
 * Callee   : `sub_691670`, at 0x00691670 (disc)
 * Callee   : `sub_69B5D8`, at 0x0069B5D8 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008AA360, 0x008AA364, 0x008AA368 (disc),
 *            the slots of the three TOC entries it reads
 * Global   : `g_10727040`, at 0x10727040 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 376 bytes at
 *            0x006904F8 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6904F8.cpp
 *     disc: match: 376 bytes at 0x6904F8, and its TOC entries at 0x8AA360,
 *       0x8AA364, 0x8AA368
 *
 * What the code does
 * ------------------
 * It calls a function through a pointer and `sub_69B5D8` and `sub_691670`
 * and `sub_690E28`.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lwz r4,-0x5AF8(r2)`; they follow each other, but the code first reads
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
 * The frame
 * ---------
 * The local `l0` is in the frame of 208 bytes, above the 112 bytes it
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
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6904F8_s0`, `struct sub_6904F8_s1`,
 *   `struct sub_6904F8_s2`, `struct sub_6904F8_s3`,
 *   `struct sub_6904F8_vec4` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The globals.  Their types are not known: each is reached as bytes,
 *   and no structure is invented for any.  `g_` and the address on the
 *   disc make their aliases.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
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
 * * The name.  `sub_6904F8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6904F8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_6904F8_vec4 sub_6904F8_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_6904F8_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_6904F8_s0;
struct sub_6904F8_s1;
struct sub_6904F8_s2;
struct sub_6904F8_s3;
struct sub_6904F8_s0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_6904F8_s1 {
    char pad_0[0xC];
    char *f_c;
};
struct sub_6904F8_s2 {
    char pad_0[0x10];
    char *f_10;
};
struct sub_6904F8_s3 {
    struct sub_6904F8_s2 *f_0;
};

extern "C" {
extern char g_10727040[];
extern char g_10731DA0[];
extern void sub_690E28(void *, void *);
extern void sub_691670(void *, int, struct sub_6904F8_vec4 *);
extern struct sub_6904F8_vec4 sub_69B5D8(void *, void *, float);
}

extern "C" void sub_6904F8(struct sub_6904F8_s3 *p0, int p1, int p2)
{
    struct sub_6904F8_vec4 l0;
    struct sub_6904F8_s1 *v0 = (struct sub_6904F8_s1 *)p0->f_0;
    char *v1 = v0->f_c;
    ((void (*)(void *))v1)(p0);
    struct sub_6904F8_vec4 r1 = sub_69B5D8(g_10731DA0, (void *)p2, 1.0f);
    struct sub_6904F8_s0 *q0 = (struct sub_6904F8_s0 *)((char *)p0 + 0x50);
    l0 =
        sub_6904F8_vec4((q0->f_0 + r1.x),
                        (q0->f_4 + r1.y),
                        (q0->f_8 + r1.z),
                        (q0->f_c + r1.w));
    sub_691670(p0, (int)p1, &l0);
    struct sub_6904F8_s2 *v2 = p0->f_0;
    char *v3 = v2->f_10;
    ((void (*)(void *))v3)(p0);
    sub_690E28(g_10727040, p0);
}
