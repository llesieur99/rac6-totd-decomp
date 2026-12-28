/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 13 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00749948
 * Extent   : 0x00749948 .. 0x00749A64 (284 bytes, 71 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6A7798`, at 0x006A7798 (disc)
 * Callee   : `sub_6A77C0`, at 0x006A77C0 (disc)
 * Callee   : `sub_6A7C30`, at 0x006A7C30 (disc)
 * Callee   : `sub_6A8338`, at 0x006A8338 (disc)
 * Callee   : `sub_6A8948`, at 0x006A8948 (disc)
 * Callee   : `sub_6A8AB0`, at 0x006A8AB0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC0C8 (disc), the TOC entry it reads
 * Function : `sub_7494F8`, at 0x007494F8 (disc), its descriptor at 0x00883100
 * Function : `sub_7496C8`, at 0x007496C8 (disc), its descriptor at 0x00883108
 * Function : `sub_7497B4`, at 0x007497B4 (disc), its descriptor at 0x00883110
 * Function : `sub_749888`, at 0x00749888 (disc), its descriptor at 0x00883118
 * File TOC : 0x008571F4 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x008571F8, 0x00857208, 0x00857210, 0x00857214,
 *            0x00857218, 0x0085721C, 0x00857220, 0x00857224,
 *            0x00857228, 0x0085722C, 0x00857230 (disc),
 *            the eleven entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 284 bytes at
 *            0x00749948 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC0C8, the linked strings are the
 *            disc's bytes at the addresses the entries hold and the
 *            linked entries of the file's TOC hold what the disc's hold
 *            at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_749948.c
 *     disc: match: 284 bytes at 0x749948, and its TOC entries at 0x8AC0C8,
 *       and its file's TOC entries at 0x8571F8, 0x857208, 0x857210, 0x857214,
 *       0x857218, 0x85721C, 0x857220, 0x857224, 0x857228, 0x85722C, 0x857230,
 *       and its strings at 0x10037F50, 0x10038840, 0x100388E8, 0x100388F0,
 *       0x100388F8, 0x10038908, 0x10038918
 *
 * What the code does
 * ------------------
 * It calls `sub_6A8AB0` and passes it its first argument. It then calls
 * `sub_6A8948` and passes it two arguments: its first argument and the
 * string `"CLuaObjectEvent"`. It then calls `sub_6A8948` and passes it
 * two arguments: its first argument and the string `"CLuaObjectElement"`.
 * It then calls `sub_6A8338` and passes it three arguments: its first
 * argument; 0; and 0. It then calls `sub_6A77C0` and passes it two
 * arguments: its first argument and 0. It then calls `sub_6A8338` and
 * passes it three arguments: its first argument; the string `"ak"`; and
 * 0. It then calls `sub_6A77C0` and passes it two arguments: its first
 * argument and the string `"ak"`. It then calls `sub_6A7C30` and passes
 * it three arguments: its first argument; the string `"output"`; and the
 * address of the function `sub_7494F8`. It then calls `sub_6A7C30` and
 * passes it three arguments: its first argument; the string
 * `"fireEvent"`; and the address of the function `sub_7496C8`. It then
 * calls `sub_6A7C30` and passes it three arguments: its first argument;
 * the string `"createElement"`; and the address of the function
 * `sub_7497B4`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"deleteElement"`; and the address of
 * the function `sub_749888`. It then calls `sub_6A7798` and passes it its
 * first argument. It then calls `sub_6A7798` and passes it its first
 * argument. It returns 1.
 *
 * The extent
 * ----------
 * A frame and 13 calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3D94(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads eleven entries there, through the pointer, from -0x8000 on; the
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
 * * The level.  Only `-O1` gives these bytes: the same source at `-O2`
 *   fails (docs/COMPILER.md, the optimisation level is a property of the
 *   file).
 * * The TOC.  `-mminimal-toc` is the file's: the code reads its entries
 *   through a pointer to the file's own TOC, which only that option
 *   writes, and the same source without it fails (docs/COMPILER.md, the
 *   minimal TOC).  The gate lays the entries it reads at their slots;
 *   what the other functions of the game's file read is not reproduced
 *   here.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The functions whose address the code takes.  Their types are not
 *   known: `void (void)` is written, and the address of a function is the
 *   same whatever its type.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_749948` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_7494F8(void);
extern void sub_7496C8(void);
extern void sub_7497B4(void);
extern void sub_749888(void);
extern void sub_6A7798(int);
extern void sub_6A77C0(int, char *);
extern void sub_6A7C30(int, char *, char *);
extern void sub_6A8338(int, char *, int);
extern void sub_6A8948(int, char *);
extern void sub_6A8AB0(int);

int sub_749948(int p0)
{
    sub_6A8AB0(p0);
    sub_6A8948(p0, "CLuaObjectEvent");
    sub_6A8948(p0, "CLuaObjectElement");
    sub_6A8338(p0, 0, 0);
    sub_6A77C0(p0, 0);
    sub_6A8338(p0, "ak", 0);
    sub_6A77C0(p0, "ak");
    sub_6A7C30(p0, "output", sub_7494F8);
    sub_6A7C30(p0, "fireEvent", sub_7496C8);
    sub_6A7C30(p0, "createElement", sub_7497B4);
    sub_6A7C30(p0, "deleteElement", sub_749888);
    sub_6A7798(p0);
    sub_6A7798(p0);
    return 1;
}
