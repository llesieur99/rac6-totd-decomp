/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_446980`
 * Address  : 0x00446980
 * Extent   : 0x00446980 .. 0x00446A64 (228 bytes, 57 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_2F6EE8`, at 0x002F6EE8 (disc)
 * Callee   : `sub_4460A8`, at 0x004460A8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A56E8 (disc), the first of the two TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 228 bytes at
 *            0x00446980 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A56E8.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_446980.cpp
 *     disc: match: 228 bytes at 0x446980, and its TOC entries at 0x8A56E8
 *
 * What the code does
 * ------------------
 * It calls `sub_4460A8` and `sub_2F6EE8` and a function through a
 * pointer.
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
 * (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r0,0x57C8(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds a constant is the
 * constant itself, so the literal of the source is checked bit for bit.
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
 *   `struct sub_446980_s0`, `struct sub_446980_s1`,
 *   `struct sub_446980_s2`, `struct sub_446980_s3`,
 *   `struct sub_446980_vec4` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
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
 * * The name.  `sub_446980` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_446980_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_446980_vec4 sub_446980_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_446980_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_446980_s0;
struct sub_446980_s1;
struct sub_446980_s2;
struct sub_446980_s3;
struct sub_446980_s0 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_446980_s1 {
    char pad_0[0x18];
    char *f_18;
};
struct sub_446980_s2 {
    char pad_0[0x54];
    struct sub_446980_s0 *f_54;
    char pad_58[0x18];
    struct sub_446980_vec4 f_70;
};
struct sub_446980_s3 {
    struct sub_446980_s1 *f_0;
    char pad_4[0x10];
    struct sub_446980_s2 *f_14;
};

extern "C" {
extern void sub_2F6EE8(void *,
                       struct sub_446980_vec4,
                       float,
                       struct sub_446980_vec4,
                       int,
                       unsigned int,
                       int,
                       int,
                       int,
                       float,
                       int);
extern void sub_4460A8(void *);
}

extern "C" void sub_446980(struct sub_446980_s3 *p0)
{
    sub_4460A8(p0);
    sub_2F6EE8(p0->f_14,
               sub_446980_vec4(0.0f, 15.0f, 0.0f, 0.0f),
               15.0f,
               (p0->f_14)->f_70,
               0,
               ((p0->f_14)->f_54)->f_68,
               -1,
               0,
               0,
               -1.0f,
               0);
    ((void (*)(void *))(p0->f_0)->f_18)(p0);
}
