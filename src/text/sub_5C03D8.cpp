/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_5C03D8`
 * Address  : 0x005C03D8
 * Extent   : 0x005C03D8 .. 0x005C0478 (160 bytes, 40 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5C0568`, at 0x005C0568 (disc)
 * Callee   : `sub_5C0578`, at 0x005C0578 (disc)
 * Callee   : `sub_5C06D8`, at 0x005C06D8 (disc)
 * Callee   : `sub_814828`, at 0x00814828 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A83A4 (disc), the first of the three TOC entries it reads
 * Global   : `g_101AEF28`, at 0x101AEF28 (disc)
 * Global   : `g_101AF0D8`, at 0x101AF0D8 (disc)
 * Function : `sub_5BFE80`, at 0x005BFE80 (disc), its descriptor at 0x00879460
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 160 bytes at
 *            0x005C03D8 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A83A4.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_5C03D8.cpp
 *     disc: match: 160 bytes at 0x5C03D8, and its TOC entries at 0x8A83A4
 *
 * What the code does
 * ------------------
 * It tests `*(const unsigned char *)g_101AEF28 == 0`: when it holds, it
 * calls `sub_5C06D8` and `sub_814828` and writes one field. It calls
 * `sub_5C0568` and `sub_5C0578`. It returns a `char *`.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC ------- The function reads three entries of the TOC, which
 * follow each other in the order the code first reads them, the first
 * time with `lwz r31,-0x7AB8(r2)`.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  The compiler writes three
 * four-byte entries (`.tc32`) for the file, the link lays them from the
 * slot, and the SDK's linker computes the displacements from the base,
 * which it takes 0x8000 past the start of the output's `.got`.  The bytes
 * of the entries are compared too: an entry that holds the address of a
 * global is relocated to the global, which the link places at its disc
 * address; an entry that holds the address of a function holds its
 * descriptor's - the function's name - and the link places the name at
 * the descriptor the disc has for it, the `Function` line; the gate
 * checks that this descriptor's first word is the function's code and its
 * second a TOC base.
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
 * * The arguments of `sub_5C0568`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_814828`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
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
 * * The object handed over.  `g_101AF0D8` is declared as one object,
 *   whose address the code hands over: declared as an array of bytes, it
 *   gives other bytes in C++ (docs/COMPILER.md, an object's address
 *   handed over).
 * * The function whose address the code takes.  Its type is not known:
 *   `void (void)` is written, and the address of a function is the same
 *   whatever its type.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_5C03D8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern "C" {
extern void sub_5BFE80(void);
extern char g_101AEF28[];
extern char g_101AF0D8;
extern void sub_5C0568(void *, unsigned int);
extern char *sub_5C0578(void *, unsigned int);
extern void sub_5C06D8(void *);
extern void sub_814828(void *);
}

extern "C" char *sub_5C03D8(char *p0)
{
    if (*(const unsigned char *)g_101AEF28 == 0) {
        sub_5C06D8(&g_101AF0D8);
        *(unsigned char *)g_101AEF28 = 1;
        sub_814828((void *)sub_5BFE80);
    }
    char *v0 = *(char *const *)p0;
    sub_5C0568(&g_101AF0D8, *(const unsigned int *)(v0 + 0x18));
    char *r1 = sub_5C0578(&g_101AF0D8, *(const unsigned int *)p0);
    return r1;
}
