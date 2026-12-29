/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_1F600` calls `sub_1F5D8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_1F5D8`
 * Address  : 0x0001F5D8
 * Extent   : 0x0001F5D8 .. 0x0001F600 (40 bytes, 10 instructions)
 * Symbol   : `sub_1F600`
 * Address  : 0x0001F600
 * Extent   : 0x0001F600 .. 0x0001F690 (144 bytes, 36 instructions)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00888370 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 184 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x00888370.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_1F5D8.cpp
 *     disc: match: 40 bytes at 0x1F5D8, and its TOC entries at 0x888370
 *     disc: match: 144 bytes at 0x1F600, and its TOC entries at 0x888370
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
 * * `sub_1F5D8`.  It reads the pointer at 0x10 of the object its first
 *   argument points to, takes the entry 0xAC bytes into what it points
 *   to, and returns the pointer at 0x0 of that entry when the 32-bit
 *   field at 0x8 of the entry is 1142; otherwise it returns 0.
 * * `sub_1F600`.  It calls `sub_1F5D8` and passes it its first argument.
 *   It writes nine fields, at offsets from 0x0 to 0xF8 of three objects.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x00888370 on.  The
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

struct sub_1F600_s0;
struct sub_1F600_s1;
struct sub_1F600_s2;
struct sub_1F600_s3;
struct sub_1F600_s4;
extern "C" {
void *sub_1F5D8(const char *object);
void sub_1F600(struct sub_1F600_s4 *p0);
}

extern "C" void *sub_1F5D8(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0xAC;

    if (*(const int *)(entry + 0x8) == 1142)
        return *(void *const *)entry;
    return 0;
}

struct sub_1F600_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_1F600_s1 {
    char pad_0[0x4];
    unsigned int f_4;
    float f_8;
    float f_c;
    float f_10;
};
struct sub_1F600_s2 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_1F600_s3 {
    char pad_0[0xF8];
    unsigned int f_f8;
};
struct sub_1F600_s4 {
    char pad_0[0x10];
    struct sub_1F600_s3 *f_10;
    char pad_14[0xAC];
    unsigned int f_c0;
    unsigned int f_c4;
    float f_c8;
    float f_cc;
    float f_d0;
};

extern "C" {
extern struct sub_1F600_s2 g_10731D00[];
}

extern "C" void sub_1F600(struct sub_1F600_s4 *p0)
{
    struct sub_1F600_s1 *r0 = (struct sub_1F600_s1 *)(sub_1F5D8((char *)p0));
    p0->f_c0 = r0->f_4;
    struct sub_1F600_s0 *q0 = (struct sub_1F600_s0 *)((char *)p0 + 0xA4);
    p0->f_c8 = r0->f_10;
    p0->f_cc = r0->f_8;
    p0->f_d0 = r0->f_c;
    p0->f_c4 = -1;
    struct sub_1F600_s3 *v0 = p0->f_10;
    v0->f_f8 = (v0->f_f8 & 0xFFFFFFF9);
    q0->f_0 = 0;
    q0->f_8 = 1;
    q0->f_4 = g_10731D00->f_b4;
}
