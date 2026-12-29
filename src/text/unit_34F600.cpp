/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_34F7D8` calls `sub_34F600`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_34F600`
 * Address  : 0x0034F600
 * Extent   : 0x0034F600 .. 0x0034F6B8 (184 bytes, 46 instructions)
 * Symbol   : `sub_34F7D8`
 * Address  : 0x0034F7D8
 * Extent   : 0x0034F7D8 .. 0x0034F868 (144 bytes, 36 instructions)
 * Callee   : `sub_309A78`, at 0x00309A78 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A15E8, 0x008A15EC, 0x008A15F0, 0x008A15F4,
 *            0x008A15F8, 0x008A15FC, 0x008A1610, 0x008A1614,
 *            0x008A1618 (disc),
 *            the slots of the nine TOC entries the file reads
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 328 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_34F600.cpp
 *     disc: match: 184 bytes at 0x34F600, and its TOC entries at 0x8A15E8,
 *       0x8A15EC, 0x8A15F0, 0x8A15F4, 0x8A15F8, 0x8A15FC, 0x8A1610, 0x8A1614,
 *       0x8A1618
 *     disc: match: 144 bytes at 0x34F7D8, and its TOC entries at 0x8A15E8,
 *       0x8A15EC, 0x8A15F0, 0x8A15F4, 0x8A15F8, 0x8A15FC, 0x8A1610, 0x8A1614,
 *       0x8A1618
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
 * * `sub_34F600`.  It runs a round six times: each round, it writes four
 *   fields and moves its variable on.
 * * `sub_34F7D8`.  It calls `sub_309A78` and passes it its first
 *   argument. It writes 0 into the 32-bit field at 0x70 of the object its
 *   first argument points to; it writes the float constant 3.5 into the
 *   float field at 0x7C of the object its first argument points to; it
 *   writes 0 into the 32-bit field at 0x80 of the object its first
 *   argument points to; it writes the float constant 6.0 into the float
 *   field at 0x84 of the object its first argument points to. It then
 *   calls `sub_34F600` and passes it its first argument. It writes 0 into
 *   the 32-bit field at 0x0 of the member 0x5C bytes into its first
 *   argument; it copies the float field at 0xB4 of the global
 *   `g_10731D00` to the float field at 0x4 of the member 0x5C bytes into
 *   its first argument; it writes 1 into the byte at 0x8 of the member
 *   0x5C bytes into its first argument.
 *
 * The TOC
 * -------
 * The functions read nine entries of the TOC; they do not follow each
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
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (both its functions differ).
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

struct sub_34F600_s0;
struct sub_34F7D8_s0;
struct sub_34F7D8_s1;
struct sub_34F7D8_s2;
extern "C" {
void sub_34F600(unsigned int p0);
void sub_34F7D8(struct sub_34F7D8_s2 *p0);
}

struct sub_34F600_s0 {
    unsigned int f_0;
};

extern "C" {
extern struct sub_34F600_s0 g_106755B0[];
}

extern "C" void sub_34F600(unsigned int p0)
{
    int x14 = 0;
    int i0;
    for (i0 = 0; i0 < 6; i0++) {
        unsigned int t1 = g_106755B0->f_0;
        g_106755B0->f_0 =
            ((((g_106755B0->f_0 * 0x343FD) + 0x270000) - 0x613D) >> 1);
        *(float *)((x14 + p0) + 0x88) =
            ((((float)((((t1 * 0x343FD) + 0x270000) - 0x613D) >> 8)
                    * 5.9604645e-08f) * 6.2831855f) - 3.1415927f);
        unsigned int t0 = g_106755B0->f_0;
        g_106755B0->f_0 = ((((t0 * 0x343FD) + 0x270000) - 0x613D) >> 1);
        *(float *)((x14 + p0) + 0xA0) =
            ((((float)((((t0 * 0x343FD) + 0x270000) - 0x613D) >> 8)
                    * 5.9604645e-08f) * 4.712389f) + 1.5707964f);
        x14 += 4;
    }
}

struct sub_34F7D8_s0 {
    float f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_34F7D8_s1 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_34F7D8_s2 {
    char pad_0[0x70];
    unsigned int f_70;
    char pad_74[0x8];
    float f_7c;
    float f_80;
    float f_84;
};

extern "C" {
extern struct sub_34F7D8_s1 g_10731D00[];
extern void sub_309A78(void *);
}

extern "C" void sub_34F7D8(struct sub_34F7D8_s2 *p0)
{
    sub_309A78(p0);
    p0->f_7c = 3.5f;
    p0->f_84 = 6.0f;
    p0->f_80 = 0.0f;
    p0->f_70 = 0;
    sub_34F600((unsigned int)p0);
    struct sub_34F7D8_s0 *q0 = (struct sub_34F7D8_s0 *)((char *)p0 + 0x5C);
    q0->f_0 = 0.0f;
    q0->f_8 = 1;
    q0->f_4 = g_10731D00->f_b4;
}
