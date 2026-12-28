/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An accessor with a switch: it returns a value it reads or computes.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007CF914
 * Extent   : 0x007CF914 .. 0x007CF9D8 (196 bytes, 49 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008AC600, 0x008AC604, 0x008AC608, 0x008AC60C,
 *            0x008AC610, 0x008AC614, 0x008AC618, 0x008AC61C,
 *            0x008AC620, 0x008AC624, 0x008AC628, 0x008AC62C,
 *            0x008AC630, 0x008AC634 (disc),
 *            the slots of the 14 TOC entries it reads
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 196 bytes at
 *            0x007CF914 are reproduced, the linked TOC entries hold what
 *            the disc's hold at their slots and the linked strings are
 *            the disc's bytes at the addresses the entries hold.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with its TOC entries
 * at their slots and the TOC base at the disc's; the code is compared
 * with the disc's bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7CF914.c
 *     disc: match: 196 bytes at 0x7CF914, and its TOC entries at 0x8AC600,
 *       0x8AC604, 0x8AC608, 0x8AC60C, 0x8AC610, 0x8AC614, 0x8AC618, 0x8AC61C,
 *       0x8AC620, 0x8AC624, 0x8AC628, 0x8AC62C, 0x8AC630, 0x8AC634, and its
 *       strings at 0x1003F850, 0x1003F860, 0x1003F870, 0x1003F880, 0x1003F898,
 *       0x1003F8A8, 0x1003F8C0, 0x1003F8D0, 0x1003F8E0, 0x1003F8F0,
 *       0x1003F900, 0x1003F918, 0x1003F928
 *
 * What the code does
 * ------------------
 * It switches on `(int)p1`: 13 values have a case each; for the others it
 * returns `0`. It returns a `char *`.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.
 *
 * The TOC
 * -------
 * The function reads 14 entries of the TOC, the first time with
 * `lwz r11,-0x385C(r2)`; they follow each other, but the code first reads
 * them in another order than the disc lays them.  The compiler writes a
 * file's entries in the order of their first use, so another function of
 * the game's file reads one of them first, or the compiler's order of
 * their first use is not the code's.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * each slot is the base plus a displacement of the code, the `Slots`
 * line.  The gate compiles the file to the compiler's assembly, gives
 * each entry (`.tc32`) a section of its own, and links each at the slot
 * of the `Slots` line that holds its value on the disc, one slot each;
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a jump
 * table is relocated to the table, which the compiler writes in the code
 * after the jump that reads it, so its words are among the bytes
 * compared; an entry that holds the address of a string is relocated to
 * the literal of the source; the gate gives each literal (what a label of
 * `.rodata` opens) a section of its own too, the link places it at the
 * address the disc's entry at the slot holds, and the gate compares its
 * bytes with the disc's there.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The `switch`.  The values each case holds are the code's.  The order
 *   of the cases is one that gives the disc's layout of the blocks; the
 *   values are plain numbers here, and the names the authors had for them
 *   are not known.
 * * The name.  `sub_7CF914` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */


char *sub_7CF914(int p0, char *p1)
{
    switch ((int)p1) {
    case 0:
        return "MEDIA_SEEK";
    case 1:
        return "MEDIA_SEEK_4K";
    case 2:
        return "MEDIA_READ_SETUP";
    case 3:
        return "MEDIA_READ_4K";
    case 4:
        return "MEDIA_WRITE_SETUP";
    case 5:
        return "MEDIA_WRITE_4K";
    case 6:
        return "MEDIA_STAT";
    case 7:
        return "MEDIA_OPEN";
    case 8:
        return "MEDIA_CLOSE";
    case 9:
        return "MEDIA_GETDIRENTRIES";
    case 10:
        return "MEDIA_CREATEDIR";
    case 11:
        return "MEDIA_UNLINK";
    case 12:
        return "MEDIA_SYNC";
    default:
        return 0;
    }
}
