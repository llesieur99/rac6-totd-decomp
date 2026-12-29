/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_62DEB0` calls `sub_62DDC8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_62DDC8`
 * Address  : 0x0062DDC8
 * Extent   : 0x0062DDC8 .. 0x0062DEAC (228 bytes, 57 instructions)
 * Symbol   : `sub_62DEB0`
 * Address  : 0x0062DEB0
 * Extent   : 0x0062DEB0 .. 0x0062DEC0 (16 bytes, 4 instructions)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A9524 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10722498`, at 0x10722498 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 244 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008A9524.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_62DDC8.cpp
 *     disc: match: 228 bytes at 0x62DDC8, and its TOC entries at 0x8A9524
 *     disc: match: 16 bytes at 0x62DEB0, and its TOC entries at 0x8A9524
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
 * * `sub_62DDC8`.  It tests `p0 == 1 && (p1 ^ 0xFFFF0000) == -1`: when it
 *   holds, it writes 48 fields.
 * * `sub_62DEB0`.  It calls `sub_62DDC8` and passes it two arguments: 1
 *   and -1.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A9524 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (one of its two functions differs).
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

struct sub_62DDC8_s0;
extern "C" {
void sub_62DDC8(int p0, int p1);
void sub_62DEB0(void);
}

struct sub_62DDC8_s0 {
    char pad_0[0xC];
    float f_c;
    unsigned int f_10;
    float f_14;
    float f_18;
    unsigned int f_1c;
    float f_20;
    float f_24;
    unsigned int f_28;
    float f_2c;
    float f_30;
    unsigned int f_34;
    float f_38;
    float f_3c;
    unsigned int f_40;
    float f_44;
    float f_48;
    unsigned int f_4c;
    float f_50;
    float f_54;
    unsigned int f_58;
    float f_5c;
    float f_60;
    unsigned int f_64;
    float f_68;
    float f_6c;
    unsigned int f_70;
    float f_74;
    float f_78;
    unsigned int f_7c;
    float f_80;
    float f_84;
    unsigned int f_88;
    float f_8c;
    float f_90;
    unsigned int f_94;
    float f_98;
    float f_9c;
    unsigned int f_a0;
    float f_a4;
    float f_a8;
    unsigned int f_ac;
    float f_b0;
    float f_b4;
    unsigned int f_b8;
    float f_bc;
    float f_c0;
    unsigned int f_c4;
    float f_c8;
};

extern "C" {
extern struct sub_62DDC8_s0 g_10722498[];
}

extern "C" void sub_62DDC8(int p0, int p1)
{
    if (p0 == 1 && (p1 ^ 0xFFFF0000) == -1) {
        g_10722498->f_c = 0.0f;
        g_10722498->f_10 = 0;
        g_10722498->f_14 = 0.0f;
        g_10722498->f_18 = 0.0f;
        g_10722498->f_1c = 0;
        g_10722498->f_20 = 0.0f;
        g_10722498->f_24 = 0.0f;
        g_10722498->f_28 = 0;
        g_10722498->f_2c = 0.0f;
        g_10722498->f_30 = 0.0f;
        g_10722498->f_34 = 0;
        g_10722498->f_38 = 0.0f;
        g_10722498->f_3c = 0.0f;
        g_10722498->f_40 = 0;
        g_10722498->f_44 = 0.0f;
        g_10722498->f_48 = 0.0f;
        g_10722498->f_4c = 0;
        g_10722498->f_50 = 0.0f;
        g_10722498->f_54 = 0.0f;
        g_10722498->f_58 = 0;
        g_10722498->f_5c = 0.0f;
        g_10722498->f_60 = 0.0f;
        g_10722498->f_64 = 0;
        g_10722498->f_68 = 0.0f;
        g_10722498->f_6c = 0.0f;
        g_10722498->f_70 = 0;
        g_10722498->f_74 = 0.0f;
        g_10722498->f_78 = 0.0f;
        g_10722498->f_7c = 0;
        g_10722498->f_80 = 0.0f;
        g_10722498->f_84 = 0.0f;
        g_10722498->f_88 = 0;
        g_10722498->f_8c = 0.0f;
        g_10722498->f_90 = 0.0f;
        g_10722498->f_94 = 0;
        g_10722498->f_98 = 0.0f;
        g_10722498->f_9c = 0.0f;
        g_10722498->f_a0 = 0;
        g_10722498->f_a4 = 0.0f;
        g_10722498->f_a8 = 0.0f;
        g_10722498->f_ac = 0;
        g_10722498->f_b0 = 0.0f;
        g_10722498->f_b4 = 0.0f;
        g_10722498->f_b8 = 0;
        g_10722498->f_bc = 0.0f;
        g_10722498->f_c0 = 0.0f;
        g_10722498->f_c4 = 0;
        g_10722498->f_c8 = 0.0f;
    }
}

extern "C" void sub_62DEB0(void)
{
    sub_62DDC8(1, (unsigned short)-1);
}
