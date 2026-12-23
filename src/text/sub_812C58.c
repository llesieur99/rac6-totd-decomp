/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls eight functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00812C58
 * Extent   : 0x00812C58 .. 0x00812D48 (240 bytes, 60 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668770`, at 0x00668770 (disc)
 * Callee   : `sub_668BF8`, at 0x00668BF8 (disc)
 * Callee   : `sub_668E50`, at 0x00668E50 (disc)
 * Callee   : `sub_669F58`, at 0x00669F58 (disc)
 * Callee   : `sub_66A160`, at 0x0066A160 (disc)
 * Callee   : `sub_66C298`, at 0x0066C298 (disc)
 * Callee   : `sub_66CBF8`, at 0x0066CBF8 (disc)
 * Callee   : `sub_66CD70`, at 0x0066CD70 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008ACE48, 0x008ACED4, 0x008ACEE4, 0x008ACEF4 (disc),
 *            the slots of the four TOC entries it reads
 * Function : `sub_813DB0`, at 0x00813DB0 (disc), its descriptor at 0x008870A0
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 240 bytes at
 *            0x00812C58 are reproduced, the linked TOC entries hold what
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_812C58.c
 *     disc: match: 240 bytes at 0x812C58, and its TOC entries at 0x8ACE48,
 *       0x8ACED4, 0x8ACEE4, 0x8ACEF4, and its strings at 0x10048870,
 *       0x10048978, 0x10048998
 *
 * What the code does
 * ------------------
 * It calls `sub_66C298`. It tests `r0 == 0`: when it holds, it calls
 * `sub_66CD70`. It tests `r0->f_0 == 0`: when it holds, it calls
 * `sub_66CBF8`. It calls `sub_668BF8` and `sub_669F58` and `sub_66A160`
 * and `sub_668770` and `sub_668E50`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and eight calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lwz r29,-0x3014(r2)`; they do not follow each other.  The compiler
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
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_812C58_s0` stands for what a pointer points to: only the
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_812C58` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_812C58_s0;
struct sub_812C58_s0 {
    char *f_0;
};

extern void sub_813DB0(void);
extern void sub_668770(int, int);
extern void sub_668BF8(int, char *, int);
extern void sub_668E50(int, char *, int);
extern void sub_669F58(int, int);
extern void sub_66A160(int, int);
extern char *sub_66C298(int, int, char *);
extern void sub_66CBF8(int, char *, ...);
extern void sub_66CD70(int, int, char *);

int sub_812C58(int p0)
{
    struct sub_812C58_s0 *r0 = sub_66C298(p0, 1, "FILE*");
    if (r0 == 0) {
        sub_66CD70(p0, 1, "bad file");
    }
    if (r0->f_0 == 0) {
        sub_66CBF8(p0, "attempt to use a closed file");
    }
    sub_668BF8(p0, "FILE*", 5);
    sub_669F58(p0, -0x2710);
    sub_66A160(p0, 1);
    sub_668770(p0, 0);
    sub_668E50(p0, sub_813DB0, 3);
    return 1;
}
