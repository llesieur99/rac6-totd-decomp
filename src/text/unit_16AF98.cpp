/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_16B3F8` calls `sub_16AF98`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_16AF98`
 * Address  : 0x0016AF98
 * Extent   : 0x0016AF98 .. 0x0016AFC0 (40 bytes, 10 instructions)
 * Symbol   : `sub_16B3F8`
 * Address  : 0x0016B3F8
 * Extent   : 0x0016B3F8 .. 0x0016B4D8 (224 bytes, 56 instructions)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00892CD8 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 264 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x00892CD8.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_16AF98.cpp
 *     disc: match: 40 bytes at 0x16AF98, and its TOC entries at 0x892CD8
 *     disc: match: 224 bytes at 0x16B3F8, and its TOC entries at 0x892CD8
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
 * * `sub_16AF98`.  It reads the pointer at 0x10 of the object its first
 *   argument points to, takes the entry 0x68 bytes into what it points
 *   to, and returns the pointer at 0x0 of that entry when the 32-bit
 *   field at 0x8 of the entry is 758; otherwise it returns 0.
 * * `sub_16B3F8`.  It calls `sub_16AF98` and `sub_13C10` and writes nine
 *   fields. It tests `r1 != 0`: when it holds, it writes one field and
 *   tests again.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x00892CD8 on.  The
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
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (one of its two functions differs).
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

struct sub_16B3F8_s0;
struct sub_16B3F8_s1;
struct sub_16B3F8_s2;
struct sub_16B3F8_s3;
struct sub_16B3F8_s4;
extern "C" {
void *sub_16AF98(const char *object);
void sub_16B3F8(struct sub_16B3F8_s4 *p0);
}

extern "C" void *sub_16AF98(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0x68;

    if (*(const int *)(entry + 0x8) == 758)
        return *(void *const *)entry;
    return 0;
}

struct sub_16B3F8_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_16B3F8_s1 {
    char pad_0[0x18];
    unsigned int f_18;
    unsigned int f_1c;
    char pad_20[0xC];
    float f_2c;
    float f_30;
    float f_34;
    float f_38;
    float f_3c;
};
struct sub_16B3F8_s2 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_16B3F8_s3 {
    char pad_0[0x934];
    unsigned char f_934;
};
struct sub_16B3F8_s4 {
    char pad_0[0x10];
    struct sub_16B3F8_s3 *f_10;
    char pad_14[0xAC];
    unsigned int f_c0;
    unsigned int f_c4;
    char pad_c8[0x8];
    unsigned int f_d0;
    float f_d4;
    float f_d8;
    float f_dc;
    float f_e0;
    float f_e4;
    unsigned char f_e8;
};

extern "C" {
extern struct sub_16B3F8_s2 g_10731D00[];
extern unsigned char sub_13C10(unsigned int, int);
}

extern "C" void sub_16B3F8(struct sub_16B3F8_s4 *p0)
{
    struct sub_16B3F8_s1 *r0 =
        (struct sub_16B3F8_s1 *)(sub_16AF98((char *)p0));
    p0->f_c4 = r0->f_18;
    p0->f_c0 = r0->f_1c;
    p0->f_d4 = r0->f_34;
    p0->f_d8 = r0->f_2c;
    p0->f_dc = r0->f_30;
    p0->f_e0 = r0->f_38;
    p0->f_e4 = r0->f_3c;
    p0->f_d0 = -1;
    p0->f_e8 = 0;
    unsigned char r1 = sub_13C10((unsigned int)p0->f_10, 0x2E2);
    if (r1 != 0) {
        struct sub_16B3F8_s3 *v0 = p0->f_10;
        unsigned char x0 = 0;
        if (v0->f_934 != 0) {
            x0 = 1;
        }
        p0->f_e8 = x0;
    }
    ((struct sub_16B3F8_s0 *)(struct sub_16B3F8_s0 *)((char *)p0
            + 0xA0))->f_0 = 0;
    ((struct sub_16B3F8_s0 *)(struct sub_16B3F8_s0 *)((char *)p0
            + 0xA0))->f_8 = 1;
    ((struct sub_16B3F8_s0 *)(struct sub_16B3F8_s0 *)((char *)p0
            + 0xA0))->f_4 = g_10731D00->f_b4;
}
