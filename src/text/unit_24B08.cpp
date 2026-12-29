/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_24B38` calls `sub_24B08`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_24B08`
 * Address  : 0x00024B08
 * Extent   : 0x00024B08 .. 0x00024B38 (48 bytes, 12 instructions)
 * Symbol   : `sub_24B38`
 * Address  : 0x00024B38
 * Extent   : 0x00024B38 .. 0x00024B88 (80 bytes, 20 instructions)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00888624 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 128 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x00888624.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_24B08.cpp
 *     disc: match: 48 bytes at 0x24B08, and its TOC entries at 0x888624
 *     disc: match: 80 bytes at 0x24B38, and its TOC entries at 0x888624
 *
 * The file
 * --------
 * The call has no `nop` after it, and a call last in a function is a
 * jump: the compiler knew that the callee binds locally, which it does
 * for a function defined in the same file, and then never leaves the
 * linker a TOC to restore.  So the functions are written in one file, in
 * the order of their addresses, each routine declared before the first
 * function that calls it; `-ffunction-sections` puts each in a section of
 * its own, which the gate links at its address.  With the routine
 * declared apart, in a file of its own, the call is followed by a `nop`,
 * and the function is longer.
 *
 * What the code does
 * ------------------
 * * `sub_24B08`.  It tests `g_101EFB20.a[p0 + 276] != 0`: when it holds,
 *   it returns `1`; otherwise it returns `0`. It returns an `int`.
 * * `sub_24B38`.  It tests `p0 != 7`: when it holds, it returns `1`;
 *   otherwise it calls `sub_24B08` and returns `(unsigned char)r0`. It
 *   returns an `int`.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x00888624 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (both its functions differ).
 * * The language.  The file is C++, as the game's own files are where
 *   these functions lie: classes and their destructors are found all
 *   around them, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime; it is not measured on the code.
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

extern "C" {
int sub_24B08(int p0);
int sub_24B38(int p0);
}

struct sub_24B08_a0 {
    char pad_0[0xC];
    unsigned int a[1];
};

extern "C" {
extern struct sub_24B08_a0 g_101EFB20;
}

extern "C" int sub_24B08(int p0)
{
    if (g_101EFB20.a[p0 + 276] != 0) {
        return 1;
    } else {
        return 0;
    }
}

extern "C" int sub_24B38(int p0)
{
    if (p0 != 7) {
        return 1;
    } else {
        unsigned char r0 = sub_24B08(7);
        return (unsigned char)r0;
    }
}
