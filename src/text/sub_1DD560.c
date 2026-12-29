/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a loop and one test: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x001DD560
 * Extent   : 0x001DD560 .. 0x001DD678 (280 bytes, 70 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_10910`, at 0x00010910 (disc)
 * Callee   : `sub_13910`, at 0x00013910 (disc)
 * Callee   : `sub_BB9D8`, at 0x000BB9D8 (disc)
 * Callee   : `sub_BBB78`, at 0x000BBB78 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00895354, 0x00895364, 0x00895368 (disc),
 *            the slots of the three TOC entries it reads
 * Global   : `g_10675410`, at 0x10675410 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 280 bytes at
 *            0x001DD560 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1DD560.c
 *     disc: match: 280 bytes at 0x1DD560, and its TOC entries at 0x895354,
 *       0x895364, 0x895368
 *
 * What the code does
 * ------------------
 * It calls `sub_13910`. It tests `m_p0->f_3c == -1`: when it holds, it
 * writes one field; otherwise it calls `sub_BB9D8` and `sub_BBB78` and
 * `sub_10910`, writes four fields and loops.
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
 * The function reads three entries of the TOC, the first time with
 * `lfs f31,0x542C(r2)`; they do not follow each other.  The compiler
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
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The language.  The file is in C, though the game's own files are C++
 *   where this function lies: the same statements in C++ give other
 *   bytes, and no C++ form that gives the disc's is known
 *   (docs/COMPILER.md, the language of the game's files).
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_1DD560_s0`, `struct sub_1DD560_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The loop.  Its form - `for` when it counts down the count register,
 *   `while` when its test comes first, `do` ... `while` when the first
 *   round runs at once - and the width and signedness of its test are the
 *   code's, and give the disc's layout of the blocks.  Its variables are
 *   the values a round hands to the next, named by their order (`x`); the
 *   authors may have walked the same values another way - an index rather
 *   than a pointer, a count kept apart - that gives the same bytes.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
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
 * * The name.  `sub_1DD560` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1DD560_s0;
struct sub_1DD560_s1;
struct sub_1DD560_s0 {
    unsigned long long f_0;
    unsigned long long f_8;
};
struct sub_1DD560_s1 {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x4];
    unsigned char f_1c;
    char pad_1d[0x7];
    float f_24;
    float f_28;
    float f_2c;
    char pad_30[0x4];
    float f_34;
    float f_38;
    unsigned int f_3c;
    float f_40;
};

extern struct sub_1DD560_s0 g_10675410[];
extern void sub_10910(char *, int, int);
extern void sub_13910(char *);
extern void sub_BB9D8(char *, float, int, int, int, float);
extern void sub_BBB78(char *, unsigned int, int);

void sub_1DD560(struct sub_1DD560_s1 *p0)
{
    struct sub_1DD560_s1 *m_p0 = p0;
    sub_13910(m_p0);
    if (m_p0->f_3c == -1) {
        m_p0->f_1c = 0;
    } else {
        char *q0 = (char *)m_p0 + 0x48;
        sub_BB9D8(q0, 1.0f, 4, 1, 0xA, 0.0f);
        sub_BBB78(q0, m_p0->f_14, 1);
        char *q1 = (char *)m_p0 + 0x80;
        m_p0->f_38 = m_p0->f_34;
        m_p0->f_24 = 0.0f;
        m_p0->f_40 = 0.0f;
        m_p0->f_2c = m_p0->f_28;
        sub_10910(q1, 0x10, 0);
        int x3 = 0;
        int i0;
        for (i0 = 0; i0 < 0x20; i0++) {
            unsigned long long t1 = g_10675410->f_0;
            *(unsigned long long *)((x3 + (char *)m_p0) + 0x2A8) =
                g_10675410->f_8;
            *(unsigned long long *)((x3 + (char *)m_p0) + 0x2A0) = t1;
            x3 += 0x10;
        }
    }
}
