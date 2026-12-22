/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_75F9F0`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00786040
 * Extent   : 0x00786040 .. 0x007862B0 (624 bytes, 156 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_75F9F0`, at 0x0075F9F0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AC16C (disc), the TOC entry it reads
 * Global   : `g_10137130`, at 0x10137130 (disc)
 * Global   : `g_101374D0`, at 0x101374D0 (disc)
 * Global   : `g_10137870`, at 0x10137870 (disc)
 * Global   : `g_10137C10`, at 0x10137C10 (disc)
 * Global   : `g_10137FB0`, at 0x10137FB0 (disc)
 * Global   : `g_10138350`, at 0x10138350 (disc)
 * Global   : `g_101386F0`, at 0x101386F0 (disc)
 * Global   : `g_10138A90`, at 0x10138A90 (disc)
 * Global   : `g_10138E30`, at 0x10138E30 (disc)
 * Global   : `g_101391D0`, at 0x101391D0 (disc)
 * Global   : `g_10139570`, at 0x10139570 (disc)
 * Global   : `g_10139910`, at 0x10139910 (disc)
 * Global   : `g_10139CB0`, at 0x10139CB0 (disc)
 * Global   : `g_1013A050`, at 0x1013A050 (disc)
 * Global   : `g_1013A3F0`, at 0x1013A3F0 (disc)
 * Global   : `g_1013A790`, at 0x1013A790 (disc)
 * Global   : `g_1013AB30`, at 0x1013AB30 (disc)
 * Global   : `g_1013AED0`, at 0x1013AED0 (disc)
 * Global   : `g_1013B270`, at 0x1013B270 (disc)
 * Global   : `g_1013B610`, at 0x1013B610 (disc)
 * Global   : `g_1013B9B0`, at 0x1013B9B0 (disc)
 * Global   : `g_1013BD50`, at 0x1013BD50 (disc)
 * Global   : `g_1013C0F0`, at 0x1013C0F0 (disc)
 * Global   : `g_1013C490`, at 0x1013C490 (disc)
 * Global   : `g_1013C830`, at 0x1013C830 (disc)
 * Global   : `g_1013CBD0`, at 0x1013CBD0 (disc)
 * Global   : `g_1013CF70`, at 0x1013CF70 (disc)
 * Global   : `g_1013D310`, at 0x1013D310 (disc)
 * Global   : `g_1013D6B0`, at 0x1013D6B0 (disc)
 * Global   : `g_1013DA50`, at 0x1013DA50 (disc)
 * Global   : `g_1013DDF0`, at 0x1013DDF0 (disc)
 * Global   : `g_1013E190`, at 0x1013E190 (disc)
 * Global   : `g_1013E530`, at 0x1013E530 (disc)
 * Global   : `g_1013E8D0`, at 0x1013E8D0 (disc)
 * Global   : `g_1013EC70`, at 0x1013EC70 (disc)
 * Global   : `g_1013F010`, at 0x1013F010 (disc)
 * File TOC : 0x00858B00 (disc), the file's own TOC (-mminimal-toc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -mminimal-toc
 * Result   : **byte-exact on the disc**, the target.  The 624 bytes at
 *            0x00786040 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008AC16C and the linked file's TOC is
 *            the disc's bytes at 0x00858B00.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callee at
 * its retail address, its TOC entry at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_786040.c
 *     disc: match: 624 bytes at 0x786040, and its TOC entries at 0x8AC16C,
 *       and its file's TOC at 0x858B00
 *
 * What the code does
 * ------------------
 * It calls `sub_75F9F0`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, with `lwz r30,-0x3CF0(r2)`:
 * the pointer to its file's own TOC.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * the slot is the base plus the displacement.  With -mminimal-toc the
 * compiler writes the file's entries in a section of the file's own
 * (`.toc1`), in the order of their first use, a global's address on four
 * bytes and a float on eight, and in the TOC one entry for the file, the
 * address 0x8000 past their start (`.tc32`).  The code reads 36 entries
 * there, through the pointer, from -0x8000 on: they are the first of the
 * file's.  The link places the TOC entry at the slot and the file's TOC
 * at 0x858B00, the `File TOC` line, and the gate compares the bytes of
 * both with the disc's: the pointer is the disc's, and an entry that
 * holds the address of a global is relocated to the global, which the
 * link places at its disc address.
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
 *   minimal TOC).  The entries it reads are the first of the file's TOC,
 *   where a file that holds this function alone lays them; what the other
 *   functions of the game's file read is not reproduced here.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The globals.  Their types are not known: each is reached as bytes,
 *   and no structure is invented for any.  `g_` and the address on the
 *   disc make their aliases.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_786040` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char g_10137130[];
extern char g_101374D0[];
extern char g_10137870[];
extern char g_10137C10[];
extern char g_10137FB0[];
extern char g_10138350[];
extern char g_101386F0[];
extern char g_10138A90[];
extern char g_10138E30[];
extern char g_101391D0[];
extern char g_10139570[];
extern char g_10139910[];
extern char g_10139CB0[];
extern char g_1013A050[];
extern char g_1013A3F0[];
extern char g_1013A790[];
extern char g_1013AB30[];
extern char g_1013AED0[];
extern char g_1013B270[];
extern char g_1013B610[];
extern char g_1013B9B0[];
extern char g_1013BD50[];
extern char g_1013C0F0[];
extern char g_1013C490[];
extern char g_1013C830[];
extern char g_1013CBD0[];
extern char g_1013CF70[];
extern char g_1013D310[];
extern char g_1013D6B0[];
extern char g_1013DA50[];
extern char g_1013DDF0[];
extern char g_1013E190[];
extern char g_1013E530[];
extern char g_1013E8D0[];
extern char g_1013EC70[];
extern char g_1013F010[];
extern void sub_75F9F0(int, char *);

void sub_786040(int p0)
{
    sub_75F9F0(p0, g_1013F010);
    sub_75F9F0(p0, g_1013EC70);
    sub_75F9F0(p0, g_1013E8D0);
    sub_75F9F0(p0, g_1013E530);
    sub_75F9F0(p0, g_1013E190);
    sub_75F9F0(p0, g_1013DDF0);
    sub_75F9F0(p0, g_1013DA50);
    sub_75F9F0(p0, g_1013D6B0);
    sub_75F9F0(p0, g_1013D310);
    sub_75F9F0(p0, g_1013CF70);
    sub_75F9F0(p0, g_1013CBD0);
    sub_75F9F0(p0, g_1013C830);
    sub_75F9F0(p0, g_1013C490);
    sub_75F9F0(p0, g_1013C0F0);
    sub_75F9F0(p0, g_1013BD50);
    sub_75F9F0(p0, g_1013B9B0);
    sub_75F9F0(p0, g_1013B610);
    sub_75F9F0(p0, g_1013B270);
    sub_75F9F0(p0, g_1013AED0);
    sub_75F9F0(p0, g_1013AB30);
    sub_75F9F0(p0, g_1013A790);
    sub_75F9F0(p0, g_1013A3F0);
    sub_75F9F0(p0, g_1013A050);
    sub_75F9F0(p0, g_10139CB0);
    sub_75F9F0(p0, g_10139910);
    sub_75F9F0(p0, g_10139570);
    sub_75F9F0(p0, g_101391D0);
    sub_75F9F0(p0, g_10138E30);
    sub_75F9F0(p0, g_10138A90);
    sub_75F9F0(p0, g_101386F0);
    sub_75F9F0(p0, g_10138350);
    sub_75F9F0(p0, g_10137FB0);
    sub_75F9F0(p0, g_10137C10);
    sub_75F9F0(p0, g_10137870);
    sub_75F9F0(p0, g_101374D0);
    sub_75F9F0(p0, g_10137130);
}
