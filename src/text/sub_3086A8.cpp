/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a loop and three tests: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_3086A8`
 * Address  : 0x003086A8
 * Extent   : 0x003086A8 .. 0x00308800 (344 bytes, 86 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_252AB8`, at 0x00252AB8 (disc)
 * Callee   : `sub_2FFD50`, at 0x002FFD50 (disc)
 * Callee   : `sub_307A38`, at 0x00307A38 (disc)
 * Callee   : `sub_463190`, at 0x00463190 (disc)
 * Callee   : `sub_4930C0`, at 0x004930C0 (disc)
 * Callee   : `sub_4944D8`, at 0x004944D8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A0318, 0x008A031C, 0x008A0320, 0x008A0324,
 *            0x008A0328 (disc),
 *            the slots of the five TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 344 bytes at
 *            0x003086A8 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_3086A8.cpp
 *     disc: match: 344 bytes at 0x3086A8, and its TOC entries at 0x8A0318,
 *       0x8A031C, 0x8A0320, 0x8A0324, 0x8A0328
 *
 * What the code does
 * ------------------
 * It calls `sub_307A38` and `sub_252AB8`. It runs rounds, the first one
 * at once, while `again0` holds after the round: each round, it calls
 * `sub_463190`, tests again and moves its variable on. It tests
 * `p0->f_ac != 7`: when it holds, it calls `sub_2FFD50`; otherwise it
 * calls `sub_2FFD50`. It calls `sub_4930C0` and writes one field. It
 * tests `r3 != -1`: when it holds, it calls `sub_4944D8`.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_252AB8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads five entries of the TOC, the first time with
 * `lfs f1,0x400(r2)`; they follow each other, but the code first reads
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
 * entries are compared too: an entry that holds a constant is the
 * constant itself, so the literal of the source is checked bit for bit.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The arguments of `sub_252AB8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_4930C0`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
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
 *   `struct sub_3086A8_s0`, `struct sub_3086A8_s1`,
 *   `struct sub_3086A8_s2`, `struct sub_3086A8_s3`,
 *   `struct sub_3086A8_s4`, `struct sub_3086A8_v0`,
 *   `struct sub_3086A8_vec4` stand for what a pointer points to: only the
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
 * * The loop.  Its form - `for` when it counts down the count register,
 *   `while` when its test comes first, `do` ... `while` when the first
 *   round runs at once - and the width and signedness of its test are the
 *   code's, and give the disc's layout of the blocks.  Its variables are
 *   the values a round hands to the next, named by their order (`x`); the
 *   authors may have walked the same values another way - an index rather
 *   than a pointer, a count kept apart - that gives the same bytes.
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
 * * The name.  `sub_3086A8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_3086A8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_3086A8_vec4 sub_3086A8_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_3086A8_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_3086A8_v0 {
    char pad_0[0x60];
    struct sub_3086A8_vec4 f_60;
};

struct sub_3086A8_s0;
struct sub_3086A8_s1;
struct sub_3086A8_s2;
struct sub_3086A8_s3;
struct sub_3086A8_s4;
struct sub_3086A8_s0 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_3086A8_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_3086A8_s2 {
    char pad_0[0x50];
    unsigned short f_50;
};
struct sub_3086A8_s3 {
    char pad_0[0x54];
    struct sub_3086A8_s1 *f_54;
};
struct sub_3086A8_s4 {
    char pad_0[0x14];
    struct sub_3086A8_s3 *f_14;
    char pad_18[0x48];
    struct sub_3086A8_vec4 f_60;
    char pad_70[0x3C];
    unsigned int f_ac;
};

extern "C" {
extern int sub_252AB8(unsigned short);
extern void sub_2FFD50(void *, float, float);
extern void sub_307A38(void *);
extern char *sub_463190(int);
extern int sub_4930C0(unsigned int, int, int);
extern void sub_4944D8(void *, void *, float, float);
}

extern "C" void sub_3086A8(struct sub_3086A8_s4 *p0)
{
    sub_307A38(p0);
    struct sub_3086A8_s2 *v0 = (struct sub_3086A8_s2 *)p0->f_14;
    int r1 = sub_252AB8(v0->f_50);
    int x25 = 0;
    bool again0;
    do {
        struct sub_3086A8_s0 *r6 =
            (struct sub_3086A8_s0 *)(sub_463190((int)x25));
        if (r6->f_4 == r1) {
            p0->f_ac = x25;
            break;
        }
        again0 = x25 != 0x1F;
        x25++;
    } while (again0);
    if (p0->f_ac != 7) {
        sub_2FFD50(p0, 6.0f, 64.0f);
    } else {
        sub_2FFD50(p0, 4.0f, 64.0f);
    }
    p0->f_60 = sub_3086A8_vec4(0.0f, 1.0f, 0.0f, 0.0f);
    int r3 = sub_4930C0((unsigned int)p0->f_14, 1, 0);
    if (r3 != -1) {
        struct sub_3086A8_s3 *v1 = p0->f_14;
        struct sub_3086A8_s1 *v2 = v1->f_54;
        sub_4944D8(v1, (void *)((r3 << 5) + v2->f_40), 0.0f, 1.0f);
    }
}
