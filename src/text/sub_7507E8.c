/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of 14 calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007507E8
 * Extent   : 0x007507E8 .. 0x00750938 (336 bytes, 84 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6A7798`, at 0x006A7798 (disc)
 * Callee   : `sub_6A77C0`, at 0x006A77C0 (disc)
 * Callee   : `sub_6A7A40`, at 0x006A7A40 (disc)
 * Callee   : `sub_6A7C30`, at 0x006A7C30 (disc)
 * Callee   : `sub_6A8130`, at 0x006A8130 (disc)
 * Callee   : `sub_6A8338`, at 0x006A8338 (disc)
 * Callee   : `sub_6A8948`, at 0x006A8948 (disc)
 * Callee   : `sub_6A8AB0`, at 0x006A8AB0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC0F0 (disc), the TOC entry it reads
 * Function : `sub_750248`, at 0x00750248 (disc), its descriptor at 0x00883480
 * Function : `sub_7502D0`, at 0x007502D0 (disc), its descriptor at 0x00883488
 * Function : `sub_75035C`, at 0x0075035C (disc), its descriptor at 0x00883490
 * Function : `sub_7503E4`, at 0x007503E4 (disc), its descriptor at 0x00883498
 * Function : `sub_7504E0`, at 0x007504E0 (disc), its descriptor at 0x008834A0
 * Function : `sub_7505C8`, at 0x007505C8 (disc), its descriptor at 0x008834A8
 * Function : `sub_7506B0`, at 0x007506B0 (disc), its descriptor at 0x008834B0
 * File TOC : 0x00857704 (disc), the file's own TOC (-mminimal-toc)
 * File slots : 0x00857714, 0x00857740, 0x00857744, 0x00857748,
 *            0x0085774C, 0x00857750, 0x00857754, 0x00857758,
 *            0x0085775C, 0x00857760, 0x00857764, 0x00857768,
 *            0x0085776C, 0x00857770, 0x00857774, 0x00857778 (disc),
 *            the 16 entries of that TOC the code reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O1 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 336 bytes at
 *            0x007507E8 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC0F0, the linked strings are the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7507E8.c
 *     disc: match: 336 bytes at 0x7507E8, and its TOC entries at 0x8AC0F0,
 *       and its file's TOC entries at 0x857714, 0x857740, 0x857744, 0x857748,
 *       0x85774C, 0x857750, 0x857754, 0x857758, 0x85775C, 0x857760, 0x857764,
 *       0x857768, 0x85776C, 0x857770, 0x857774, 0x857778,
 *       and its strings at 0x10003B98, 0x1001BDB0, 0x1002AEB0, 0x1002CE68,
 *       0x100384D8, 0x100393A8, 0x10039E40, 0x10039E48, 0x10039E50
 *
 * What the code does
 * ------------------
 * It calls `sub_6A8AB0` and passes it its first argument. It then calls
 * `sub_6A8948` and passes it two arguments: its first argument and the
 * string `"CLuaTimeContext"`. It then calls `sub_6A8338` and passes it
 * three arguments: its first argument; 0; and 0. It then calls
 * `sub_6A77C0` and passes it two arguments: its first argument and 0. It
 * then calls `sub_6A8130` and passes it five arguments: its first
 * argument; the string `"TimeContext"`; the string `"CLuaTimeContext"`;
 * the string `""`; and the address of the function `sub_750248`. It then
 * calls `sub_6A77C0` and passes it two arguments: its first argument and
 * the string `"TimeContext"`. It then calls `sub_6A7A40` and passes it
 * four arguments: its first argument; the string `"paused"`; the address
 * of the function `sub_7502D0`; and 0. It then calls `sub_6A7A40` and
 * passes it four arguments: its first argument; the string `"time"`; the
 * address of the function `sub_75035C`; and 0. It then calls `sub_6A7C30`
 * and passes it three arguments: its first argument; the string
 * `"tostring"`; and the address of the function `sub_7503E4`. It then
 * calls `sub_6A7C30` and passes it three arguments: its first argument;
 * the string `"play"`; and the address of the function `sub_7504E0`. It
 * then calls `sub_6A7C30` and passes it three arguments: its first
 * argument; the string `"pause"`; and the address of the function
 * `sub_7505C8`. It then calls `sub_6A7C30` and passes it three arguments:
 * its first argument; the string `"goToTime"`; and the address of the
 * function `sub_7506B0`. It then calls `sub_6A7798` and passes it its
 * first argument. It then calls `sub_6A7798` and passes it its first
 * argument. It returns 1.
 *
 * The extent
 * ----------
 * A frame and 14 calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3D6C(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, and in the TOC one entry
 * for the file, the address 0x8000 past their start (`.tc32`).  The code
 * reads 16 entries there, through the pointer, from -0x8000 on; the other
 * functions of the game's file read the ones before.  The gate lays each
 * entry the compiler writes, in the compiler's assembly, at the slot of
 * the `File slots` line that holds its value on the disc, one slot each,
 * and the assembler computes the displacements.  The bytes of the entries
 * are compared too: the pointer is the disc's, and an entry that holds
 * the address of a string is relocated to the literal of the source,
 * which the link places at the address the disc's entry holds, and the
 * gate compares its bytes with the disc's there.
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
 * * The name.  `sub_7507E8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern void sub_750248(void);
extern void sub_7502D0(void);
extern void sub_75035C(void);
extern void sub_7503E4(void);
extern void sub_7504E0(void);
extern void sub_7505C8(void);
extern void sub_7506B0(void);
extern void sub_6A7798(int);
extern void sub_6A77C0(int, char *);
extern void sub_6A7A40(int, char *, char *, int);
extern void sub_6A7C30(int, char *, char *);
extern void sub_6A8130(int, char *, char *, char *, char *);
extern void sub_6A8338(int, int, int);
extern void sub_6A8948(int, char *);
extern void sub_6A8AB0(int);

int sub_7507E8(int p0)
{
    sub_6A8AB0(p0);
    sub_6A8948(p0, "CLuaTimeContext");
    sub_6A8338(p0, 0, 0);
    sub_6A77C0(p0, 0);
    sub_6A8130(p0, "TimeContext", "CLuaTimeContext", "", sub_750248);
    sub_6A77C0(p0, "TimeContext");
    sub_6A7A40(p0, "paused", sub_7502D0, 0);
    sub_6A7A40(p0, "time", sub_75035C, 0);
    sub_6A7C30(p0, "tostring", sub_7503E4);
    sub_6A7C30(p0, "play", sub_7504E0);
    sub_6A7C30(p0, "pause", sub_7505C8);
    sub_6A7C30(p0, "goToTime", sub_7506B0);
    sub_6A7798(p0);
    sub_6A7798(p0);
    return 1;
}
