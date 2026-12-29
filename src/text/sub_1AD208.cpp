/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1AD208`
 * Address  : 0x001AD208
 * Extent   : 0x001AD208 .. 0x001AD3E8 (480 bytes, 120 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11690`, at 0x00011690 (disc)
 * Callee   : `sub_11960`, at 0x00011960 (disc)
 * Callee   : `sub_B9DF8`, at 0x000B9DF8 (disc)
 * Callee   : `sub_BBAE8`, at 0x000BBAE8 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00894438, 0x0089443C, 0x00894440, 0x00894444 (disc),
 *            the slots of the four TOC entries it reads
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 480 bytes at
 *            0x001AD208 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1AD208.cpp
 *     disc: match: 480 bytes at 0x1AD208, and its TOC entries at 0x894438,
 *       0x89443C, 0x894440, 0x894444
 *
 * What the code does
 * ------------------
 * It tests `p0->f_821 == 0 && f0 > 18.0f`: when it holds, it calls
 * `sub_BBAE8` and `sub_11690` and `sub_B9DF8` and `sub_11960`, writes one
 * field and tests again.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lfs f0,0x4500(r2)`; they follow each other, but the code first reads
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
 * The locals `l1` and `l2` are in the frame of 272 bytes, above the 112
 * bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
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
 * * The arguments of `sub_11690`.  The code hands it four, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_B9DF8`.  The code hands it four, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_BBAE8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r5`, `r6`, `r9` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_1AD208_l1`, `struct sub_1AD208_l2`,
 *   `struct sub_1AD208_s0`, `struct sub_1AD208_s1`,
 *   `struct sub_1AD208_s2`, `struct sub_1AD208_s3`,
 *   `struct sub_1AD208_s4`, `struct sub_1AD208_s5`,
 *   `struct sub_1AD208_vec4` stand for what a pointer points to: only the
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
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_1AD208` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1AD208_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_1AD208_vec4 sub_1AD208_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_1AD208_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_1AD208_l1 {
    char pad_0[16];
    unsigned int f_10;
    unsigned int f_14;
    char pad_18[16];
};
struct sub_1AD208_l2 {
    unsigned long long f_0;
    char pad_8[16];
    float f_18;
    unsigned int f_1c;
    char pad_20[4];
    unsigned int f_24;
    char pad_28[16];
};

struct sub_1AD208_s0;
struct sub_1AD208_s1;
struct sub_1AD208_s2;
struct sub_1AD208_s3;
struct sub_1AD208_s4;
struct sub_1AD208_s5;
struct sub_1AD208_s0 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};
struct sub_1AD208_s1 {
    char pad_0[0x660];
    float f_660;
};
struct sub_1AD208_s2 {
    char pad_0[0x20];
    struct sub_1AD208_vec4 f_20;
};
struct sub_1AD208_s3 {
    char pad_0[0x48];
    unsigned long long f_48;
};
struct sub_1AD208_s4 {
    char pad_0[0x90];
    unsigned int f_90;
};
struct sub_1AD208_s5 {
    char pad_0[0x14];
    struct sub_1AD208_s4 *f_14;
    char pad_18[0x1C8];
    float f_1e0;
    char pad_1e4[0x63D];
    unsigned char f_821;
};

extern "C" {
extern struct sub_1AD208_s1 g_101B9EE8[];
extern void sub_11690(void *, int, int, int);
extern void sub_11960(void *);
extern void sub_B9DF8(struct sub_1AD208_vec4 *,
                      float,
                      void *,
                      struct sub_1AD208_l2 *);
extern void sub_BBAE8(struct sub_1AD208_l2 *);
}

extern "C" void sub_1AD208(struct sub_1AD208_s5 *p0, float f0)
{
    struct sub_1AD208_l1 l1;
    struct sub_1AD208_l2 l2;
    if (p0->f_821 == 0 && f0 > 18.0f) {
        struct sub_1AD208_s2 *v0 = (struct sub_1AD208_s2 *)p0->f_14;
        p0->f_821 = 1;
        float v1 = g_101B9EE8->f_660;
        struct sub_1AD208_vec4 s0 = v0->f_20;
        struct sub_1AD208_s0 *q0 = (struct sub_1AD208_s0 *)((char *)v0 + 0x30);
        struct sub_1AD208_vec4 l0 =
            sub_1AD208_vec4(((s0.x + s0.x) + q0->f_0),
                            ((s0.y + s0.y) + q0->f_4),
                            ((s0.z + s0.z) + q0->f_8),
                            ((s0.w + s0.w) + q0->f_c));
        sub_BBAE8(&l2);
        struct sub_1AD208_s3 *v2 = (struct sub_1AD208_s3 *)p0->f_14;
        l2.f_18 = v1;
        l2.f_1c = 1;
        l2.f_0 = v2->f_48;
        if (p0->f_1e0 > 0.0f) {
            l2.f_24 = (l2.f_24 | 2);
        } else {
            l2.f_24 = (l2.f_24 | 0xA);
        }
        sub_11690(&l1, 0, 0, 0);
        l1.f_14 = ((struct sub_1AD208_s4 *)p0->f_14)->f_90;
        l1.f_10 = (unsigned int)((struct sub_1AD208_s4 *)p0->f_14);
        sub_B9DF8(&l0, 1.0f, &l1, &l2);
        sub_11960(&l1);
    }
}
