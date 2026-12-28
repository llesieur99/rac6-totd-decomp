/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_62BB58` and `sub_7AD49C`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00771760
 * Extent   : 0x00771760 .. 0x007717C0 (96 bytes, 24 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_62BB58`, at 0x0062BB58 (disc)
 * Callee   : `sub_7AD49C`, at 0x007AD49C (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC14C (disc), the TOC entry it reads
 * Global   : `g_10136890`, at 0x10136890 (disc)
 * File TOC : 0x008580B0 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x008580B0, 0x008580B4, 0x008580B8 (disc),
 *            the three entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-strict-aliasing -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 96 bytes at
 *            0x00771760 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC14C, the linked strings are the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_771760.c
 *     disc: match: 96 bytes at 0x771760, and its TOC entries at 0x8AC14C,
 *       and its file's TOC entries at 0x8580B0, 0x8580B4, 0x8580B8,
 *       and its strings at 0x1003BCC0, 0x1003BCE8
 *
 * What the code does
 * ------------------
 * It calls `sub_62BB58` and `sub_7AD49C`, writes one field and returns
 * `r0`. It returns a `char *`.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3D10(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads three entries there, through the pointer, from -0x8000 on; the
 * strings other functions of the game's file read lie between its own.
 * The gate lays each entry the compiler writes, in the compiler's
 * assembly, at the slot of the `File slots` line that holds its value on
 * the disc, one slot each, and the assembler computes the displacements.
 * The bytes of the entries are compared too: the pointer is the disc's,
 * and an entry that holds the address of a global is relocated to the
 * global, which the link places at its disc address; an entry that holds
 * the address of a string is relocated to the literal of the source,
 * which the link places at the address the disc's entry holds, and the
 * gate compares its bytes with the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).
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
 *   `struct sub_771760_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_771760` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_771760_s0;
struct sub_771760_s0 {
    unsigned int f_0;
};

extern char g_10136890[];
extern char *sub_62BB58(int, char *, int, char *);
extern void sub_7AD49C(char *);

char *sub_771760(void)
{
    struct sub_771760_s0 *r0 =
        sub_62BB58(0x18,
                   "x:/rcf/code/devel/sdk/anark/Kernel/AKSceneGraph.cpp",
                   0x46,
                   "CreateConnection");
    sub_7AD49C(r0);
    r0->f_0 = g_10136890;
    return r0;
}
