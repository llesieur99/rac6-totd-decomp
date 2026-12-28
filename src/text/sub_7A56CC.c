/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls nine functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007A56CC
 * Extent   : 0x007A56CC .. 0x007A57C0 (244 bytes, 61 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5A6678`, at 0x005A6678 (disc)
 * Callee   : `sub_720A68`, at 0x00720A68 (disc)
 * Callee   : `sub_734B04`, at 0x00734B04 (disc)
 * Callee   : `sub_735174`, at 0x00735174 (disc)
 * Callee   : `sub_769C80`, at 0x00769C80 (disc)
 * Callee   : `sub_769CAC`, at 0x00769CAC (disc)
 * Callee   : `sub_79A4D8`, at 0x0079A4D8 (disc)
 * Callee   : `sub_810478`, at 0x00810478 (disc)
 * Callee   : `sub_810580`, at 0x00810580 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC19C (disc), the TOC entry it reads
 * Global   : `g_1013F3E8`, at 0x1013F3E8 (disc)
 * File TOC : 0x00859264 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x00859268, 0x0085926C, 0x00859270 (disc),
 *            the three entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 244 bytes at
 *            0x007A56CC are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC19C, the linked strings are the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7A56CC.c
 *     disc: match: 244 bytes at 0x7A56CC, and its TOC entries at 0x8AC19C,
 *       and its file's TOC entries at 0x859268, 0x85926C, 0x859270,
 *       and its strings at 0x10037FB0, 0x1003D6F8
 *
 * What the code does
 * ------------------
 * It writes one field. It tests `p0->f_8 == 0`: when it holds, it calls
 * `sub_810580`. It calls `sub_810478` and `sub_720A68` and `sub_769C80`.
 * It tests `r3 != 0 && p0->f_30 != 0`: when it holds, it calls
 * `sub_734B04` and `sub_79A4D8` and tests again. It calls `sub_735174`
 * and `sub_5A6678`.
 *
 * The extent
 * ----------
 * A frame and nine calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3CC0(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads three entries there, through the pointer, from -0x8000 on; the
 * other functions of the game's file read the ones before.  The gate lays
 * each entry the compiler writes, in the compiler's assembly, at the slot
 * of the `File slots` line that holds its value on the disc, one slot
 * each, and the assembler computes the displacements.  The bytes of the
 * entries are compared too: the pointer is the disc's, and an entry that
 * holds the address of a global is relocated to the global, which the
 * link places at its disc address; an entry that holds the address of a
 * string is relocated to the literal of the source, which the link places
 * at the address the disc's entry holds, and the gate compares its bytes
 * with the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_810478`.  The code hands it one, more than the
 *   none its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r3` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The level.  Only `-O1` gives these bytes: the same source at `-O2`
 *   fails (docs/COMPILER.md, the optimisation level is a property of the
 *   file).
 * * The TOC.  `-mminimal-toc` is the file's: the code reads its entries
 *   through a pointer to the file's own TOC, which only that option
 *   writes, and the same source without it fails (docs/COMPILER.md, the
 *   minimal TOC).  The gate lays the entries it reads at their slots;
 *   what the other functions of the game's file read is not reproduced
 *   here.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_7A56CC_s0` stands for what a pointer points to: only the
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
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_7A56CC` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_7A56CC_s0;
struct sub_7A56CC_s0 {
    unsigned int f_0;
    char pad_4[0x4];
    unsigned int f_8;
    char pad_c[0x24];
    unsigned char f_30;
};

extern char g_1013F3E8[];
extern void sub_5A6678(char *);
extern int sub_720A68(unsigned int);
extern int sub_734B04(char *);
extern void sub_735174(char *);
extern char *sub_769C80(int, char *);
extern void sub_769CAC(int, char *);
extern char *sub_79A4D8(int);
extern void sub_810478(int);
extern void sub_810580(char *, char *, int);

void sub_7A56CC(struct sub_7A56CC_s0 *p0)
{
    p0->f_0 = g_1013F3E8;
    if (p0->f_8 == 0) {
        sub_810580("m_LuaContext",
            "x:/rcf/code/devel/sdk/anark/Framework/AKLuaObjectEvent.cpp",
            0x67);
    }
    sub_810478((int)p0->f_8);
    int r2 = sub_720A68(p0->f_8);
    char *q0 = (char *)p0 + 0xC;
    char *r3 = sub_769C80(r2, q0);
    if (r3 != 0 && p0->f_30 != 0) {
        int r4 = sub_734B04(p0);
        char *r5 = sub_79A4D8(r4);
        if (r5 == 0) {
            int r6 = sub_720A68(p0->f_8);
            sub_769CAC(r6, q0);
        }
    }
    sub_735174(p0);
    sub_5A6678(p0);
}
