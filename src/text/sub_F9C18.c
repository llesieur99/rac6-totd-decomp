/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x000F9C18
 * Extent   : 0x000F9C18 .. 0x000F9D20 (264 bytes, 66 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * Callee   : `sub_D0F80`, at 0x000D0F80 (disc)
 * Callee   : `sub_E4C38`, at 0x000E4C38 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00890F10, 0x00890F18, 0x00890F1C, 0x00890F20,
 *            0x00890F24, 0x00890F28 (disc),
 *            the slots of the six TOC entries it reads
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 264 bytes at
 *            0x000F9C18 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_F9C18.c
 *     disc: match: 264 bytes at 0xF9C18, and its TOC entries at 0x890F10,
 *       0x890F18, 0x890F1C, 0x890F20, 0x890F24, 0x890F28
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It calls `sub_E4C38` and `sub_D0F80`. It tests
 * `v2 != 0 && v2->f_40 != 0`: when it holds, it calls `sub_13C10` and
 * tests again. It calls `sub_14000`.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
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
 * `lwz r11,0xFE0(r2)`; they do not follow each other.  The compiler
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
 * * The constant.  `g_10027BC0` is in the read-only data, and 258 entries
 *   of the TOC hold its address: several files name it, so it is declared
 *   `extern`, and the code reads it at run time.  Its extent and its
 *   meaning remain unknown (docs/ABI.md, what a TOC entry holds).
 * * The constant.  `g_10027BE0` is in the read-only data, and 258 entries
 *   of the TOC hold its address: several files name it, so it is declared
 *   `extern`, and the code reads it at run time.  Its extent and its
 *   meaning remain unknown (docs/ABI.md, what a TOC entry holds).
 * * The arguments of `sub_13C10`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r7`, `r9`, `r10` is its own.
 * * The arguments of `sub_E4C38`.  The code hands it one, more than the
 *   none its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r3` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The routine in line.  `sub_F9C18_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_F9C18_table` and `struct sub_F9C18_item`, and the fields
 *   the code does not reach are not known.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_F9C18_s0`, `struct sub_F9C18_s1`, `struct sub_F9C18_s2`,
 *   `struct sub_F9C18_s3`, `struct sub_F9C18_s4`, `struct sub_F9C18_s5`
 *   stand for what a pointer points to: only the fields the code reaches
 *   are written, at their offsets, named by them, with padding between
 *   them; the rest of the layout is unknown.  The code reaches the fields
 *   through the structure because the compiler then keeps each field's
 *   offset in the load or store that uses it, as the disc does; a byte
 *   pointer plus an offset makes it compute the address apart when the
 *   code reaches the same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_F9C18` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_F9C18_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_F9C18_table {
    struct sub_F9C18_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_F9C18_s0;
struct sub_F9C18_s1;
struct sub_F9C18_s2;
struct sub_F9C18_s3;
struct sub_F9C18_s4;
struct sub_F9C18_s5;
struct sub_F9C18_s0 {
    unsigned long long f_0;
};
struct sub_F9C18_s1 {
    unsigned long long f_0;
};
struct sub_F9C18_s2 {
    char pad_0[0xE0];
    unsigned long long f_e0;
};
struct sub_F9C18_s3 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_F9C18_s4 {
    char pad_0[0x550];
    struct sub_F9C18_s2 *f_550;
};
struct sub_F9C18_s5 {
    char pad_0[0x10];
    struct sub_F9C18_s4 *f_10;
    char pad_14[0x5C];
    float f_70;
};

extern struct sub_F9C18_s0 g_10027BC0[];
extern struct sub_F9C18_s1 g_10027BE0[];
extern struct sub_F9C18_table g_1064FC80[];
extern char g_10731DA0[];
extern unsigned char sub_13C10(char *, int);
extern void sub_14000(char *, char *, float);
extern void sub_D0F80(char *);
extern void sub_E4C38(char *);

static inline char *sub_F9C18_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_F9C18_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

void sub_F9C18(struct sub_F9C18_s5 *p0)
{
    sub_E4C38(p0);
    char *q0 = (char *)p0 + 0x20;
    sub_D0F80(q0);
    struct sub_F9C18_s4 *v0 = p0->f_10;
    struct sub_F9C18_s2 *v1 = v0->f_550;
    struct sub_F9C18_s3 *v2 =
        sub_F9C18_find(((v1->f_e0 & g_10027BE0->f_0) >> g_10027BC0->f_0));
    if (v2 != 0 && v2->f_40 != 0) {
        unsigned char r2 = sub_13C10(v2->f_40, 0x318);
        if (r2 != 0) {
            p0->f_70 = 0.5f;
        }
    }
    char *q1 = (char *)p0 + 0x70;
    sub_14000(g_10731DA0, q1, 1.0f);
}
