/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_62E800`
 * Address  : 0x0062E800
 * Extent   : 0x0062E800 .. 0x0062E8D8 (216 bytes, 54 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5C06D8`, at 0x005C06D8 (disc)
 * Callee   : `sub_5C07C0`, at 0x005C07C0 (disc)
 * Callee   : `sub_698DB8`, at 0x00698DB8 (disc)
 * Callee   : `sub_814828`, at 0x00814828 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A9524, 0x008A9540, 0x008A9544, 0x008A9548 (disc),
 *            the slots of the four TOC entries it reads
 * Global   : `g_101AEF28`, at 0x101AEF28 (disc)
 * Global   : `g_101AF0D8`, at 0x101AF0D8 (disc)
 * Global   : `g_10722498`, at 0x10722498 (disc)
 * Function : `sub_62E028`, at 0x0062E028 (disc), its descriptor at 0x0087BD98
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 216 bytes at
 *            0x0062E800 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_62E800.cpp
 *     disc: match: 216 bytes at 0x62E800, and its TOC entries at 0x8A9524,
 *       0x8A9540, 0x8A9544, 0x8A9548
 *
 * What the code does
 * ------------------
 * It tests `v1 == 0`: when it holds, it calls `sub_5C06D8` and
 * `sub_814828` and writes one field. It calls `sub_5C07C0` and
 * `sub_698DB8` and writes four fields.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC ------- The function reads four entries of the TOC, the first
 * time with `lwz r29,-0x6938(r2)`; they do not follow each other.  The
 * compiler writes a file's entries in the order of their first use, so
 * other functions of the game's file read the entries between them first.
 * The base is the module descriptor's for this function - one of the
 * disc's three - and the gate checks it; each slot is the base plus a
 * displacement of the code, the `Slots` line.  The gate compiles the file
 * to the compiler's assembly, gives each entry (`.tc32`) a section of its
 * own, and links each at the slot of the `Slots` line that holds its
 * value on the disc, one slot each; the SDK's linker computes the
 * displacements from the base, which it takes 0x8000 past the start of
 * the output's `.got`.  The bytes of the entries are compared too: an
 * entry that holds the address of a global is relocated to the global,
 * which the link places at its disc address; an entry that holds the
 * address of a function holds its descriptor's - the function's name -
 * and the link places the name at the descriptor the disc has for it, the
 * `Function` line; the gate checks that this descriptor's first word is
 * the function's code and its second a TOC base.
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
 * * The arguments of `sub_5C06D8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r5`, `r9` is its own.
 * * The arguments of `sub_5C07C0`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_814828`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_62E800_s0`, `struct sub_62E800_s1`,
 *   `struct sub_62E800_s2` stand for what a pointer points to: only the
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
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The object handed over.  `g_101AF0D8` is declared as one object,
 *   whose address the code hands over: declared as an array of bytes, it
 *   gives other bytes in C++ (docs/COMPILER.md, an object's address
 *   handed over).
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_62E800` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_62E800_s0;
struct sub_62E800_s1;
struct sub_62E800_s2;
struct sub_62E800_s0 {
    char pad_0[0x8];
    unsigned int f_8;
};
struct sub_62E800_s1 {
    unsigned char f_0;
};
struct sub_62E800_s2 {
    char pad_0[0x4];
    unsigned int f_4;
    char pad_8[0xCC];
    unsigned int f_d4;
    unsigned int f_d8;
    unsigned int f_dc;
    unsigned int f_e0;
};

extern "C" {
extern void sub_62E028(void);
extern struct sub_62E800_s1 g_101AEF28[];
extern char g_101AF0D8;
extern struct sub_62E800_s2 g_10722498[];
extern void sub_5C06D8(void *);
extern char *sub_5C07C0(void *, void *, int);
extern unsigned int sub_698DB8(void *, int);
extern void sub_814828(void *);
}

extern "C" void sub_62E800(int p0)
{
    unsigned int v0 = g_10722498->f_4;
    unsigned char v1 = g_101AEF28->f_0;
    unsigned int v2 = *(const unsigned int *)(((p0 << 2) + v0));
    if (v1 == 0) {
        sub_5C06D8(&g_101AF0D8);
        g_101AEF28->f_0 = 1;
        sub_814828((void *)sub_62E028);
    }
    struct sub_62E800_s0 *r0 =
        (struct sub_62E800_s0 *)(sub_5C07C0(&g_101AF0D8, (void *)v2, 0));
    unsigned int v3 = r0->f_8;
    g_10722498->f_d4 = v3;
    unsigned int r1 = sub_698DB8((void *)v3, -1);
    g_10722498->f_d8 = r1;
    g_10722498->f_dc = 0;
    g_10722498->f_e0 = 1;
}
