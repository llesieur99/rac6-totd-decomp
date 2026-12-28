/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0073EFD0
 * Extent   : 0x0073EFD0 .. 0x0073F084 (180 bytes, 45 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_720A7C`, at 0x00720A7C (disc)
 * Callee   : `sub_734AAC`, at 0x00734AAC (disc)
 * Callee   : `sub_76F474`, at 0x0076F474 (disc)
 * Callee   : `sub_810478`, at 0x00810478 (disc)
 * Callee   : `sub_810580`, at 0x00810580 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC0A0 (disc), the TOC entry it reads
 * File TOC : 0x00856FAC (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x00856FB4, 0x00856FB8 (disc),
 *            the two entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 180 bytes at
 *            0x0073EFD0 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC0A0, the linked strings are the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_73EFD0.c
 *     disc: match: 180 bytes at 0x73EFD0, and its TOC entries at 0x8AC0A0,
 *       and its file's TOC entries at 0x856FB4, 0x856FB8,
 *       and its strings at 0x10037FB0, 0x10038228
 *
 * What the code does
 * ------------------
 * It tests `p0->f_8 == 0`: when it holds, it calls `sub_810580`. It calls
 * `sub_810478` and `sub_734AAC` and `sub_76F474`. It tests `r3 != -1`:
 * when it holds, it calls `sub_720A7C` and returns `r4`; otherwise it
 * returns `0`. It returns an `unsigned long long`.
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
 * The function reads one entry of the TOC, with `lwz r30,-0x3DBC(r2)`:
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
 * The frame
 * ---------
 * The locals `l0` and `l1` are in the frame of 144 bytes, above the 112
 * bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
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
 *   `struct sub_73EFD0_s0` stands for what a pointer points to: only the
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
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_73EFD0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_73EFD0_s0;
struct sub_73EFD0_s0 {
    char pad_0[0x8];
    char *f_8;
};

extern unsigned long long sub_720A7C(char *, unsigned int *);
extern int sub_734AAC(char *);
extern unsigned int sub_76F474(int, char *, unsigned int *);
extern void sub_810478(int);
extern void sub_810580(char *, char *, int);

unsigned long long sub_73EFD0(struct sub_73EFD0_s0 *p0)
{
    unsigned int l0;
    unsigned int l1;
    if (p0->f_8 == 0) {
        sub_810580("m_LuaContext",
                   "x:/rcf/code/devel/sdk/anark/Framework/AKLuaObjectNode.cpp",
                   0x84);
    }
    sub_810478((int)p0->f_8);
    int r2 = sub_734AAC(p0);
    l0 = 0;
    char *q0 = (char *)p0 + 0xC;
    unsigned int r3 = sub_76F474(r2, q0, &l0);
    l1 = r3;
    if (r3 != -1) {
        unsigned long long r4 = sub_720A7C(p0->f_8, &l1);
        return r4;
    } else {
        return 0;
    }
}
