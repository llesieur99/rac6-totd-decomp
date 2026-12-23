/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with four tests: it calls 18 functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00813998
 * Extent   : 0x00813998 .. 0x00813C00 (616 bytes, 154 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668680`, at 0x00668680 (disc)
 * Callee   : `sub_668770`, at 0x00668770 (disc)
 * Callee   : `sub_668A68`, at 0x00668A68 (disc)
 * Callee   : `sub_668BF8`, at 0x00668BF8 (disc)
 * Callee   : `sub_668E50`, at 0x00668E50 (disc)
 * Callee   : `sub_6698E0`, at 0x006698E0 (disc)
 * Callee   : `sub_669F58`, at 0x00669F58 (disc)
 * Callee   : `sub_66A160`, at 0x0066A160 (disc)
 * Callee   : `sub_66AB40`, at 0x0066AB40 (disc)
 * Callee   : `sub_66B738`, at 0x0066B738 (disc)
 * Callee   : `sub_66BC70`, at 0x0066BC70 (disc)
 * Callee   : `sub_66C298`, at 0x0066C298 (disc)
 * Callee   : `sub_66CBF8`, at 0x0066CBF8 (disc)
 * Callee   : `sub_66CD70`, at 0x0066CD70 (disc)
 * Callee   : `sub_66D728`, at 0x0066D728 (disc)
 * Callee   : `sub_8144E0`, at 0x008144E0 (disc)
 * Callee   : `sub_8150C8`, at 0x008150C8 (disc)
 * Callee   : `sub_81E958`, at 0x0081E958 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008ACE48, 0x008ACEBC, 0x008ACED4, 0x008ACEE4,
 *            0x008ACEF4, 0x008ACEFC (disc),
 *            the slots of the six TOC entries it reads
 * Function : `sub_813DB0`, at 0x00813DB0 (disc), its descriptor at 0x008870A0
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 616 bytes at
 *            0x00813998 are reproduced, the linked TOC entries hold what
 *            the disc's hold at their slots and the linked strings are
 *            the disc's bytes at the addresses the entries hold.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_813998.c
 *     disc: match: 616 bytes at 0x813998, and its TOC entries at 0x8ACE48,
 *       0x8ACEBC, 0x8ACED4, 0x8ACEE4, 0x8ACEF4, 0x8ACEFC, and its strings at
 *       0x1001A3A8, 0x10048870, 0x10048958, 0x10048978, 0x10048998
 *
 * What the code does
 * ------------------
 * It calls `sub_66AB40`. It tests `r0 <= 0`: when it holds, it calls
 * `sub_66B738` and `sub_669F58` and `sub_66C298` and `sub_668BF8` and
 * `sub_66A160` and `sub_668770` and tests again; otherwise it calls
 * `sub_66D728` and `sub_668A68` and `sub_66BC70` and `sub_6698E0` and
 * `sub_8150C8` and `sub_668680` and `sub_668BF8` and `sub_669F58` and
 * `sub_66A160` and `sub_668770`, writes two fields and tests again. It
 * calls `sub_668E50`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and 18 calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads six entries of the TOC, the first time with
 * `lwz r30,-0x3014(r2)`; they do not follow each other.  The compiler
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
 * entry that holds the address of a function holds its descriptor's - in
 * C, the function's name - and the link places the name at the descriptor
 * the disc has for it, the `Function` line; the gate checks that this
 * descriptor's first word is the function's code and its second a TOC
 * base; an entry that holds the address of a string is relocated to the
 * literal of the source; the gate gives each literal (what a label of
 * `.rodata` opens) a section of its own too, the link places it at the
 * address the disc's entry at the slot holds, and the gate compares its
 * bytes with the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The arguments of `sub_668BF8`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_66BC70`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The result of `sub_6698E0`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The result of `sub_66CBF8`, which the code ignores.  The routine
 *   returns a value: another caller reads `r3` after it calls it
 *   (docs/COMPILER.md, an ignored result); the type of the value is not
 *   known.
 * * The result of `sub_66CD70`, which the code ignores.  The routine
 *   returns a value: another caller reads `r3` after it calls it
 *   (docs/COMPILER.md, an ignored result); the type of the value is not
 *   known.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_813998_s0`, `struct sub_813998_s1`,
 *   `struct sub_813998_s2` stand for what a pointer points to: only the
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
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The name.  `sub_813998` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_813998_s0;
struct sub_813998_s1;
struct sub_813998_s2;
struct sub_813998_s0 {
    unsigned int f_0;
};
struct sub_813998_s1 {
    char *f_0;
};
struct sub_813998_s2 {
    unsigned int f_0;
};

extern void sub_813DB0(void);
extern int sub_668680(int);
extern void sub_668770(int, int);
extern char *sub_668A68(int, int);
extern void sub_668BF8(int, char *, int);
extern void sub_668E50(int, char *, int);
extern int sub_6698E0(int, int);
extern void sub_669F58(int, int);
extern void sub_66A160(int, int);
extern int sub_66AB40(int, int);
extern void sub_66B738(int, char *);
extern void sub_66BC70(int, char *);
extern char *sub_66C298(int, int, char *);
extern int sub_66CBF8(int, char *, ...);
extern int sub_66CD70(int, int, char *);
extern char *sub_66D728(int, int, int);
extern char *sub_8144E0(void);
extern char *sub_8150C8(char *, char *);
extern char *sub_81E958(int);

int sub_813998(int p0)
{
    int r0 = sub_66AB40(p0, 1);
    if (r0 <= 0) {
        sub_66B738(p0, "_input");
        sub_669F58(p0, -0x2712);
        struct sub_813998_s1 *r17 = sub_66C298(p0, 1, "FILE*");
        if (r17 == 0) {
            sub_66CD70(p0, 1, "bad file");
        }
        if (r17->f_0 == 0) {
            sub_66CBF8(p0, "attempt to use a closed file");
        }
        sub_668BF8(p0, "FILE*", 5);
        sub_669F58(p0, -0x2710);
        sub_66A160(p0, 1);
        sub_668770(p0, 0);
    } else {
        char *r1 = sub_66D728(p0, 1, 0);
        struct sub_813998_s2 *r2 = sub_668A68(p0, 4);
        r2->f_0 = 0;
        sub_66BC70(p0, "FILE*");
        sub_6698E0(p0, -2);
        char *r5 = sub_8150C8(r1, "r");
        r2->f_0 = r5;
        if (r5 == 0) {
            struct sub_813998_s0 *r12 = sub_8144E0();
            char *r13 = sub_81E958((int)r12->f_0);
            sub_66CD70(p0, 1, r13);
        }
        int r6 = sub_668680(p0);
        sub_668BF8(p0, "FILE*", 5);
        sub_669F58(p0, -0x2710);
        sub_66A160(p0, (int)r6);
        sub_668770(p0, 1);
    }
    sub_668E50(p0, sub_813DB0, 3);
    return 1;
}
