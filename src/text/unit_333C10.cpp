/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_333CF0` calls `sub_333C10`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_333C10`
 * Address  : 0x00333C10
 * Extent   : 0x00333C10 .. 0x00333CF0 (224 bytes, 56 instructions)
 * Symbol   : `sub_333CF0`
 * Address  : 0x00333CF0
 * Extent   : 0x00333CF0 .. 0x00333D00 (16 bytes, 4 instructions)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A0EB8, 0x008A0ED0, 0x008A0ED4, 0x008A0ED8,
 *            0x008A0EDC, 0x008A0EE0, 0x008A0EE4, 0x008A0EE8,
 *            0x008A0EEC, 0x008A0EF0, 0x008A0EF4, 0x008A0EF8,
 *            0x008A0EFC, 0x008A0F00, 0x008A0F04, 0x008A0F08 (disc),
 *            the slots of the 16 TOC entries the file reads
 * Global   : `g_101EF9E0`, at 0x101EF9E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 240 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_333C10.cpp
 *     disc: match: 224 bytes at 0x333C10, and its TOC entries at 0x8A0EB8,
 *       0x8A0ED0, 0x8A0ED4, 0x8A0ED8, 0x8A0EDC, 0x8A0EE0, 0x8A0EE4, 0x8A0EE8,
 *       0x8A0EEC, 0x8A0EF0, 0x8A0EF4, 0x8A0EF8, 0x8A0EFC, 0x8A0F00, 0x8A0F04,
 *       0x8A0F08
 *     disc: match: 16 bytes at 0x333CF0, and its TOC entries at 0x8A0EB8,
 *       0x8A0ED0, 0x8A0ED4, 0x8A0ED8, 0x8A0EDC, 0x8A0EE0, 0x8A0EE4, 0x8A0EE8,
 *       0x8A0EEC, 0x8A0EF0, 0x8A0EF4, 0x8A0EF8, 0x8A0EFC, 0x8A0F00, 0x8A0F04,
 *       0x8A0F08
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
 * and the function is longer.  The pair is the one GCC writes for the
 * static objects of a file: `sub_333C10` constructs them when its
 * arguments are 1 and `0xFFFF` - initialise, at the default priority -,
 * and `sub_333CF0` calls it with those values.
 *
 * What the code does
 * ------------------
 * * `sub_333C10`.  It tests `p0 == 1 && p1 == 0xFFFF`: when it holds, it
 *   writes 32 fields.
 * * `sub_333CF0`.  It calls `sub_333C10` and passes it two arguments: 1
 *   and -1.
 *
 * The TOC
 * -------
 * The functions read 16 entries of the TOC; they do not follow each
 * other.  The compiler writes a file's entries in the order of their
 * first use, function after function, so other functions of the game's
 * file read the entries between them first.  The gate compiles the file
 * to the compiler's assembly, gives each entry a section of its own and
 * places it at the slot whose entry holds the same value on the disc, and
 * compares the linked entries with the disc's; each one holds the address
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
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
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

struct sub_333C10_s0;
extern "C" {
void sub_333C10(int p0, int p1);
void sub_333CF0(void);
}

struct sub_333C10_s0 {
    float f_0;
    float f_4;
    float f_8;
    unsigned int f_c;
    float f_10;
    float f_14;
    float f_18;
    unsigned int f_1c;
    float f_20;
    float f_24;
    float f_28;
    unsigned int f_2c;
    float f_30;
    float f_34;
    float f_38;
    int f_3c;
    float f_40;
    float f_44;
    float f_48;
    int f_4c;
    float f_50;
    float f_54;
    float f_58;
    unsigned int f_5c;
    float f_60;
    float f_64;
    float f_68;
    unsigned int f_6c;
    float f_70;
    float f_74;
    float f_78;
    unsigned int f_7c;
};

extern "C" {
extern struct sub_333C10_s0 g_101EF9E0[];
}

extern "C" void sub_333C10(int p0, int p1)
{
    if (p0 == 1 && p1 == 0xFFFF) {
        g_101EF9E0->f_0 = -0.33f;
        g_101EF9E0->f_10 = 0.33f;
        g_101EF9E0->f_4 = 1.9f;
        g_101EF9E0->f_14 = 1.9f;
        g_101EF9E0->f_8 = -0.15f;
        g_101EF9E0->f_18 = -0.15f;
        g_101EF9E0->f_20 = -0.75f;
        g_101EF9E0->f_c = 0;
        g_101EF9E0->f_1c = 0;
        g_101EF9E0->f_24 = 1.6f;
        g_101EF9E0->f_30 = 0.75f;
        g_101EF9E0->f_34 = 1.6f;
        g_101EF9E0->f_28 = -0.21f;
        g_101EF9E0->f_38 = -0.21f;
        g_101EF9E0->f_40 = -1.15f;
        g_101EF9E0->f_2c = 0;
        g_101EF9E0->f_3c = 0;
        g_101EF9E0->f_44 = 1.3f;
        g_101EF9E0->f_48 = -0.3f;
        g_101EF9E0->f_4c = 0;
        g_101EF9E0->f_50 = 1.15f;
        g_101EF9E0->f_54 = 1.3f;
        g_101EF9E0->f_60 = -1.5f;
        g_101EF9E0->f_58 = -0.3f;
        g_101EF9E0->f_5c = 0;
        g_101EF9E0->f_64 = 1.0f;
        g_101EF9E0->f_70 = 1.5f;
        g_101EF9E0->f_74 = 1.0f;
        g_101EF9E0->f_68 = -0.3f;
        g_101EF9E0->f_78 = -0.3f;
        g_101EF9E0->f_6c = 0;
        g_101EF9E0->f_7c = 0;
    }
}

extern "C" void sub_333CF0(void)
{
    sub_333C10(1, (unsigned short)-1);
}
