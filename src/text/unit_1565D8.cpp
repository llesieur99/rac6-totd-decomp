/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_156828` calls `sub_1565D8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_1565D8`
 * Address  : 0x001565D8
 * Extent   : 0x001565D8 .. 0x00156600 (40 bytes, 10 instructions)
 * Symbol   : `sub_156828`
 * Address  : 0x00156828
 * Extent   : 0x00156828 .. 0x001568E0 (184 bytes, 46 instructions)
 * Callee   : `sub_12860`, at 0x00012860 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00892868 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 224 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x00892868.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_1565D8.cpp
 *     disc: match: 40 bytes at 0x1565D8, and its TOC entries at 0x892868
 *     disc: match: 184 bytes at 0x156828, and its TOC entries at 0x892868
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
 * * `sub_1565D8`.  It reads the pointer at 0x10 of the object its first
 *   argument points to, takes the entry 0x68 bytes into what it points
 *   to, and returns the pointer at 0x0 of that entry when the 32-bit
 *   field at 0x8 of the entry is 758; otherwise it returns 0.
 * * `sub_156828`.  It calls `sub_1565D8` and `sub_12860` and writes five
 *   fields. It tests `r1 == -1`: when it holds, it writes one field. It
 *   writes three fields.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x00892868 on.  The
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

struct sub_156828_s0;
struct sub_156828_s1;
struct sub_156828_s2;
struct sub_156828_s3;
struct sub_156828_s4;
struct sub_156828_s5;
struct sub_156828_s6;
extern "C" {
void *sub_1565D8(const char *object);
void sub_156828(struct sub_156828_s6 *p0);
}

extern "C" void *sub_1565D8(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0x68;

    if (*(const int *)(entry + 0x8) == 758)
        return *(void *const *)entry;
    return 0;
}

struct sub_156828_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_156828_s1 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_156828_s2 {
    char pad_0[0x10];
    unsigned int f_10;
    char pad_14[0x4];
    unsigned int f_18;
    char pad_1c[0x10];
    float f_2c;
    float f_30;
    float f_34;
};
struct sub_156828_s3 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_156828_s4 {
    char pad_0[0x550];
    char *f_550;
};
struct sub_156828_s5 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_156828_s6 {
    char pad_0[0x4];
    struct sub_156828_s5 *f_4;
    char pad_8[0x8];
    char *f_10;
    char pad_14[0x9C];
    unsigned int f_b0;
    unsigned int f_b4;
};

extern "C" {
extern struct sub_156828_s3 g_10731D00[];
extern int sub_12860(void *);
}

extern "C" void sub_156828(struct sub_156828_s6 *p0)
{
    struct sub_156828_s2 *r0 =
        (struct sub_156828_s2 *)(sub_1565D8((char *)p0));
    unsigned int v0 = r0->f_18;
    struct sub_156828_s4 *v1 = (struct sub_156828_s4 *)p0->f_10;
    p0->f_b0 = v0;
    unsigned int v2 = r0->f_10;
    p0->f_b4 = v2;
    char *v3 = v1->f_550;
    float v4 = r0->f_2c;
    float v5 = r0->f_30;
    float v6 = r0->f_34;
    struct sub_156828_s0 *q0 = (struct sub_156828_s0 *)(v3 + 0x1C4);
    q0->f_0 = v4;
    q0->f_4 = v5;
    q0->f_8 = v6;
    char *v7 = p0->f_10;
    char *q1 = v7 + 0x54;
    int r1 = sub_12860(q1);
    struct sub_156828_s1 *q2 = (struct sub_156828_s1 *)((char *)p0 + 0x18);
    if (r1 == -1) {
        struct sub_156828_s5 *v8 = p0->f_4;
        unsigned int v9 = v8->f_68;
        v8->f_68 = (v9 | 0x4000000);
    }
    q2->f_0 = 0;
    q2->f_8 = 1;
    float v10 = g_10731D00->f_b4;
    q2->f_4 = v10;
}
