/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a loop and one test: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00782A2C
 * Extent   : 0x00782A2C .. 0x00782AFC (208 bytes, 52 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_62BAB0`, at 0x0062BAB0 (disc)
 * Callee   : `sub_77B1AC`, at 0x0077B1AC (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC168 (disc), the TOC entry it reads
 * File TOC : 0x00858AF0 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x00858AF0, 0x00858AF4 (disc),
 *            the two entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 208 bytes at
 *            0x00782A2C are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC168, the linked strings are the
 *            disc's bytes at the addresses the entries hold and the
 *            linked entries of the file's TOC hold what the disc's hold
 *            at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_782A2C.c
 *     disc: match: 208 bytes at 0x782A2C, and its TOC entries at 0x8AC168,
 *       and its file's TOC entries at 0x858AF0, 0x858AF4,
 *       and its strings at 0x1003CCB8, 0x1003CCD8
 *
 * What the code does
 * ------------------
 * It runs rounds, the first one at once, while `x27 != 0` holds after the
 * round: each round, it tests again and moves its variables on. It calls
 * `sub_77B1AC`.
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
 * The function reads one entry of the TOC, with `lwz r30,-0x3CF4(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads two entries there, through the pointer, from -0x8000 on; the
 * strings other functions of the game's file read lie between its own.
 * The gate lays each entry the compiler writes, in the compiler's
 * assembly, at the slot of the `File slots` line that holds its value on
 * the disc, one slot each, and the assembler computes the displacements.
 * The bytes of the entries are compared too: the pointer is the disc's,
 * and an entry that holds the address of a string is relocated to the
 * literal of the source, which the link places at the address the disc's
 * entry holds, and the gate compares its bytes with the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The TOC.  `-mminimal-toc` is the file's: the code reads its entries
 *   through a pointer to the file's own TOC, which only that option
 *   writes, and the same source without it fails (docs/COMPILER.md, the
 *   minimal TOC).  The gate lays the entries it reads at their slots;
 *   what the other functions of the game's file read is not reproduced
 *   here.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_782A2C_s0`, `struct sub_782A2C_s1` stand for what a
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
 * * The name.  `sub_782A2C` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_782A2C_s0;
struct sub_782A2C_s1;
struct sub_782A2C_s0 {
    char *f_0;
};
struct sub_782A2C_s1 {
    struct sub_782A2C_s0 *f_0;
};

extern void sub_62BAB0(unsigned int, char *, int, char *);
extern void sub_77B1AC(char *);

void sub_782A2C(char *p0)
{
    unsigned int x27 = 2;
    char *x28 = (p0 + 0x10);
    do {
        struct sub_782A2C_s1 *v0 = *(struct sub_782A2C_s1 *const *)x28;
        if (v0 != 0) {
            struct sub_782A2C_s0 *v1 = v0->f_0;
            char *v2 = v1->f_0;
            ((void (*)(char *))v2)(v0);
            sub_62BAB0(*(const unsigned int *)x28,
                       "x:/rcf/code/devel/sdk/anark/Kernel/AKElement.cpp",
                       0x63,
                       "~CElement");
            *(unsigned int *)x28 = 0;
        }
        x27 -= 1;
        x28 += 4;
    } while (x27 != 0);
    char *q0 = p0 + 0x18;
    sub_77B1AC(q0);
}
