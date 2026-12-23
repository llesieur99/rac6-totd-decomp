/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls seven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x008122C8
 * Extent   : 0x008122C8 .. 0x008123C8 (256 bytes, 64 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_66AB40`, at 0x0066AB40 (disc)
 * Callee   : `sub_66B078`, at 0x0066B078 (disc)
 * Callee   : `sub_66B738`, at 0x0066B738 (disc)
 * Callee   : `sub_66C1E8`, at 0x0066C1E8 (disc)
 * Callee   : `sub_66CD70`, at 0x0066CD70 (disc)
 * Callee   : `sub_66DCB0`, at 0x0066DCB0 (disc)
 * Callee   : `sub_81D678`, at 0x0081D678 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008ACE58, 0x008ACE88, 0x008ACE8C, 0x008ACE90,
 *            0x008ACE94 (disc),
 *            the slots of the five TOC entries it reads
 * Global   : `g_008416B4`, at 0x008416B4 (disc)
 * Global   : `g_1004882C`, at 0x1004882C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 256 bytes at
 *            0x008122C8 are reproduced, the linked TOC entries hold what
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_8122C8.c
 *     disc: match: 256 bytes at 0x8122C8, and its TOC entries at 0x8ACE58,
 *       0x8ACE88, 0x8ACE8C, 0x8ACE90, 0x8ACE94, and its strings at 0x10048740,
 *       0x10048928, 0x10048930
 *
 * What the code does
 * ------------------
 * It calls `sub_66B078` and `sub_66DCB0` and `sub_66C1E8`. It tests
 * `r0 == 0`: when it holds, it calls `sub_66AB40` and tests again. It
 * tests `r2 == -1`: when it holds, it calls `sub_66CD70`. It calls
 * `sub_81D678` and `sub_66B738`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads five entries of the TOC, the first time with
 * `lwz r5,-0x2FD4(r2)`; they do not follow each other.  The compiler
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
 * which the link places at its disc address; an entry that holds the
 * address of a string is relocated to the literal of the source; the gate
 * gives each literal (what a label of `.rodata` opens) a section of its
 * own too, the link places it at the address the disc's entry at the slot
 * holds, and the gate compares its bytes with the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The table.  `g_1004882C` is in the read-only data, and the code adds
 *   a variable to its address.  Its length and the meanings of its
 *   elements remain unknown (docs/ABI.md, what a TOC entry holds).
 * * The arguments of `sub_81D678`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r9` is its own.
 * * The result of `sub_66CD70`, which the code ignores.  The routine
 *   returns a value: another caller reads `r3` after it calls it
 *   (docs/COMPILER.md, an ignored result); the type of the value is not
 *   known.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The arrays.  The code adds a sign-extended index to a base and keeps
 *   a displacement in the access: the element of an array member, which
 *   GCC adds to its base in 64 bits, where a pointer plus an integer is
 *   summed on 32 bits and extended again (`clrldi`).
 *   `struct sub_8122C8_a0` stands for what holds the array: GCC keeps the
 *   part of a member's offset that is a multiple of 16 with the index and
 *   the rest in the displacement, so the offsets are chosen to give the
 *   disc's split (docs/COMPILER.md, an element of an array member); the
 *   array's length, and the layout around it, are not known, and `[1]` is
 *   written.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The globals.  Their types are not known: each is reached as bytes,
 *   and no structure is invented for any.  `g_` and the address on the
 *   disc make their aliases.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The name.  `sub_8122C8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_8122C8_a0 {
    unsigned int a[1];
};

extern char g_008416B4[];
extern struct sub_8122C8_a0 g_1004882C;
extern int sub_66AB40(int, int);
extern char *sub_66B078(int, int);
extern void sub_66B738(int, char *);
extern int sub_66C1E8(char *, char *);
extern int sub_66CD70(int, int, char *);
extern char *sub_66DCB0(int, int, char *, int);
extern char *sub_81D678(int, char *);

int sub_8122C8(int p0)
{
    char *r0 = sub_66B078(p0, 1);
    char *r1 = sub_66DCB0(p0, 2, "all", 0);
    int r2 = sub_66C1E8(r1, g_008416B4);
    if (r0 == 0) {
        int r6 = sub_66AB40(p0, 1);
        if (r6 > 0) {
            sub_66CD70(p0, 1, "string expected");
        }
    }
    if (r2 == -1) {
        sub_66CD70(p0, 2, "invalid option");
    }
    char *r3 = sub_81D678((int)g_1004882C.a[r2], r0);
    sub_66B738(p0, r3);
    return 1;
}
