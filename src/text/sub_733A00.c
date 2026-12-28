/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with four tests: it calls seven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00733A00
 * Extent   : 0x00733A00 .. 0x00733B04 (260 bytes, 65 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_728EF4`, at 0x00728EF4 (disc)
 * Callee   : `sub_733D0C`, at 0x00733D0C (disc)
 * Callee   : `sub_734414`, at 0x00734414 (disc)
 * Callee   : `sub_734504`, at 0x00734504 (disc)
 * Callee   : `sub_734A48`, at 0x00734A48 (disc)
 * Callee   : `sub_810478`, at 0x00810478 (disc)
 * Callee   : `sub_810580`, at 0x00810580 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC088 (disc), the TOC entry it reads
 * File TOC : 0x00856E38 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x00856E5C, 0x00856E6C (disc),
 *            the two entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 260 bytes at
 *            0x00733A00 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC088, the linked strings are the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_733A00.c
 *     disc: match: 260 bytes at 0x733A00, and its TOC entries at 0x8AC088,
 *       and its file's TOC entries at 0x856E5C, 0x856E6C,
 *       and its strings at 0x10037E48, 0x10037EC8
 *
 * What the code does
 * ------------------
 * It calls `sub_734A48` and `sub_733D0C` and `sub_728EF4` and
 * `sub_734414` and writes four fields. It tests `r3 == 0`: when it holds,
 * it calls `sub_734504` and tests again. It calls `sub_734414`. It tests
 * `r6 == 0`: when it holds, it calls `sub_734504`, tests again and moves
 * its variable on; otherwise it moves its variable on. It calls
 * `sub_810478`.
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
 * The function reads one entry of the TOC, with `lwz r30,-0x3DD4(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads two entries there, through the pointer, from -0x8000 on; the
 * other functions of the game's file read the ones before.  The gate lays
 * each entry the compiler writes, in the compiler's assembly, at the slot
 * of the `File slots` line that holds its value on the disc, one slot
 * each, and the assembler computes the displacements.  The bytes of the
 * entries are compared too: the pointer is the disc's, and an entry that
 * holds the address of a string is relocated to the literal of the
 * source, which the link places at the address the disc's entry holds,
 * and the gate compares its bytes with the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_734414`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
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
 *   `struct sub_733A00_s0`, `struct sub_733A00_s1` stand for what a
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_733A00` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_733A00_s0;
struct sub_733A00_s1;
struct sub_733A00_s0 {
    char pad_0[0x4];
    unsigned int f_4;
    unsigned int f_8;
    unsigned int f_c;
};
struct sub_733A00_s1 {
    char pad_0[0xC];
    unsigned int f_c;
};

extern void sub_728EF4(char *, int, int);
extern void sub_733D0C(char *, int);
extern char *sub_734414(char *);
extern char *sub_734504(char *);
extern void sub_734A48(char *, int);
extern void sub_810478(int);
extern void sub_810580(char *, char *, int);

void sub_733A00(struct sub_733A00_s1 *p0, int p1)
{
    int x0;
    sub_734A48(p0, p1);
    p0->f_c = 0;
    char *q0 = (char *)p0 + 0x10;
    sub_733D0C(q0, 4);
    char *q1 = (char *)p0 + 0x24;
    sub_728EF4(q1, 0, 0);
    struct sub_733A00_s0 *q2 = (struct sub_733A00_s0 *)((char *)p0 + 0x40);
    q2->f_4 = 0;
    q2->f_8 = 0;
    q2->f_c = 0;
    char *r3 = sub_734414(p0);
    if (r3 == 0) {
        char *r4 = sub_734504(p0);
        if (r4 == 0) {
            sub_810580("IsFunction( ) || IsNil( )",
                "x:/rcf/code/devel/sdk/anark/Framework/AKLuaFunction.cpp",
                0x4A);
        }
    }
    char *r6 = sub_734414(p0);
    if (r6 == 0) {
        char *r7 = sub_734504(p0);
        x0 = 0;
        if (r7 != 0) {
            x0 = 1;
        }
    } else {
        x0 = 1;
    }
    sub_810478(x0);
}
