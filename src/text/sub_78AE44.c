/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with five tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0078AE44
 * Extent   : 0x0078AE44 .. 0x0078B000 (444 bytes, 111 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_62BAB0`, at 0x0062BAB0 (disc)
 * Callee   : `sub_762C24`, at 0x00762C24 (disc)
 * Callee   : `sub_769D18`, at 0x00769D18 (disc)
 * Callee   : `sub_769DF8`, at 0x00769DF8 (disc)
 * Callee   : `sub_7971A8`, at 0x007971A8 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC178 (disc), the TOC entry it reads
 * Global   : `g_10850620`, at 0x10850620 (disc)
 * Function : `sub_78C6B8`, at 0x0078C6B8 (disc), its descriptor at 0x00884EE8
 * File TOC : 0x00858FF0 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x00859038, 0x0085903C, 0x0085905C, 0x00859060 (disc),
 *            the four entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 444 bytes at
 *            0x0078AE44 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC178, the linked strings are the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_78AE44.c
 *     disc: match: 444 bytes at 0x78AE44, and its TOC entries at 0x8AC178,
 *       and its file's TOC entries at 0x859038, 0x85903C, 0x85905C, 0x859060,
 *       and its strings at 0x1003D310, 0x1003D350
 *
 * What the code does
 * ------------------
 * It calls `sub_769D18` and `sub_769DF8` and `sub_7971A8` and
 * `sub_762C24`. It tests `v0 != 0`: when it holds, it calls `sub_62BAB0`
 * and writes one field. It tests `v1 != 0`: when it holds, it calls
 * `sub_62BAB0` and writes one field. It tests `v2 != 0`: when it holds,
 * it calls `sub_62BAB0` and writes one field. It tests `v3 != 0`: when it
 * holds, it calls `sub_62BAB0` and writes one field. It tests `v4 != 0`:
 * when it holds, it calls `sub_62BAB0` and writes one field.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3CE4(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads four entries there, through the pointer, from -0x8000 on; the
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
 *   `struct sub_78AE44_s0` stands for what a pointer points to: only the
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
 * * The name.  `sub_78AE44` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_78AE44_s0;
struct sub_78AE44_s0 {
    unsigned int f_0;
    char *f_4;
    char *f_8;
    char *f_c;
    char *f_10;
    char *f_14;
};

extern void sub_78C6B8(void);
extern char g_10850620[];
extern void sub_62BAB0(char *, char *, int, char *);
extern void sub_762C24(int, char *, unsigned int);
extern void sub_769D18(unsigned int, int, char *, char *, char *);
extern int sub_769DF8(unsigned int);
extern void sub_7971A8(int, unsigned int);

void sub_78AE44(struct sub_78AE44_s0 *p0)
{
    sub_769D18(p0->f_0, 1, sub_78C6B8, p0, -1);
    sub_769D18(p0->f_0, 2, sub_78C6B8, p0, -1);
    sub_769D18(p0->f_0, 6, sub_78C6B8, p0, -1);
    sub_769D18(p0->f_0, 7, sub_78C6B8, p0, -1);
    int r4 = sub_769DF8(p0->f_0);
    sub_7971A8(r4, p0->f_14);
    int r6 = sub_769DF8(p0->f_0);
    sub_762C24(r6, g_10850620, p0->f_4);
    char *v0 = p0->f_8;
    if (v0 != 0) {
        sub_62BAB0(v0,
            "x:/rcf/code/devel/sdk/anark/Kernel/AKAnimationTrackContext.cpp",
            0x97, "~CAnimationTrackContext");
        p0->f_8 = 0;
    }
    char *v1 = p0->f_c;
    if (v1 != 0) {
        sub_62BAB0(v1,
            "x:/rcf/code/devel/sdk/anark/Kernel/AKAnimationTrackContext.cpp",
            0x98, "~CAnimationTrackContext");
        p0->f_c = 0;
    }
    char *v2 = p0->f_10;
    if (v2 != 0) {
        sub_62BAB0(v2,
            "x:/rcf/code/devel/sdk/anark/Kernel/AKAnimationTrackContext.cpp",
            0x99, "~CAnimationTrackContext");
        p0->f_10 = 0;
    }
    char *v3 = p0->f_14;
    if (v3 != 0) {
        sub_62BAB0(v3,
            "x:/rcf/code/devel/sdk/anark/Kernel/AKAnimationTrackContext.cpp",
            0x9A, "~CAnimationTrackContext");
        p0->f_14 = 0;
    }
    char *v4 = p0->f_4;
    if (v4 != 0) {
        sub_62BAB0(v4,
            "x:/rcf/code/devel/sdk/anark/Kernel/AKAnimationTrackContext.cpp",
            0x9B, "~CAnimationTrackContext");
        p0->f_4 = 0;
    }
}
