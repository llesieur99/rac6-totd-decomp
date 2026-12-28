/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00753890
 * Extent   : 0x00753890 .. 0x00753928 (152 bytes, 38 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6673E0`, at 0x006673E0 (disc)
 * Callee   : `sub_6A8FD0`, at 0x006A8FD0 (disc)
 * Callee   : `sub_6A9F68`, at 0x006A9F68 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC0F8 (disc), the TOC entry it reads
 * File TOC : 0x00857980 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x00857980, 0x00857984 (disc),
 *            the two entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 152 bytes at
 *            0x00753890 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC0F8, the linked strings are the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_753890.c
 *     disc: match: 152 bytes at 0x753890, and its TOC entries at 0x8AC0F8,
 *       and its file's TOC entries at 0x857980, 0x857984,
 *       and its strings at 0x1003A830, 0x1003A888
 *
 * What the code does
 * ------------------
 * It calls `sub_6A9F68` and a function through a pointer and `sub_6673E0`
 * and `sub_6A8FD0` and returns `0`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3D64(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads two entries there, through the pointer, from -0x8000 on; the
 * strings other functions of the game's file read lie between its own.
 * The gate lays each entry the compiler writes, in the compiler's
 * assembly, at the slot of the `File slots` line that holds its value on
 * the disc, one slot each, and the assembler computes the displacements.
 * The bytes of the entries are compared too: the pointer is the disc's,
 * and an entry that holds the address of a string is relocated to the
 * literal of the source, which the link places at the address the disc's
 * entry holds, and the gate compares its bytes with the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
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
 *   `struct sub_753890_s0`, `struct sub_753890_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_753890` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_753890_s0;
struct sub_753890_s1;
struct sub_753890_s0 {
    struct sub_753890_s1 *f_0;
};
struct sub_753890_s1 {
    char *f_0;
};

extern void sub_6673E0(char *, char *, int, char *);
extern void sub_6A8FD0(int);
extern char *sub_6A9F68(int, int, int);

int sub_753890(int p0)
{
    struct sub_753890_s0 *r0 = sub_6A9F68(p0, 1, 0);
    struct sub_753890_s1 *v0 = r0->f_0;
    char *v1 = v0->f_0;
    ((void (*)(void))v1)();
    sub_6673E0(r0,
               "x:/rcf/code/devel/sdk/anark/Framework/LuaBindings/"
               "AKPresentationLuaBind.cpp",
               0x1A,
               "tolua_collect_CPresentation");
    sub_6A8FD0(p0);
    return 0;
}
