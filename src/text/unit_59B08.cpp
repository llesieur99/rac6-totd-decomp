/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_5AAB8` calls `sub_59B08`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_59B08`
 * Address  : 0x00059B08
 * Extent   : 0x00059B08 .. 0x00059B30 (40 bytes, 10 instructions)
 * Symbol   : `sub_5AAB8`
 * Address  : 0x0005AAB8
 * Extent   : 0x0005AAB8 .. 0x0005AC50 (408 bytes, 102 instructions)
 * Callee   : `sub_109C0`, at 0x000109C0 (disc)
 * Callee   : `sub_10C00`, at 0x00010C00 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_12DA0`, at 0x00012DA0 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_13CA0`, at 0x00013CA0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x0088A3D8, 0x0088A3E4, 0x0088A3E8 (disc),
 *            the slots of the three TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 448 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_59B08.cpp
 *     disc: match: 40 bytes at 0x59B08, and its TOC entries at 0x88A3D8,
 *       0x88A3E4, 0x88A3E8
 *     disc: match: 408 bytes at 0x5AAB8, and its TOC entries at 0x88A3D8,
 *       0x88A3E4, 0x88A3E8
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
 * * `sub_59B08`.  It reads the pointer at 0x10 of the object its first
 *   argument points to, takes the entry 0x38 bytes into what it points
 *   to, and returns the pointer at 0x0 of that entry when the 32-bit
 *   field at 0x8 of the entry is 1339; otherwise it returns 0.
 * * `sub_5AAB8`.  It calls `sub_59B08` and `sub_10C00` and `sub_109C0`
 *   and writes six fields. It tests `r2 != 0 && r1 != -1`: when it holds,
 *   it calls `sub_10C00` and `sub_13CA0`. It calls `sub_137E0` and
 *   `sub_11070` and `sub_12DA0` and `sub_11230`.
 *
 * The TOC
 * -------
 * The functions read three entries of the TOC; they do not follow each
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
 *   file without it fails (one of its two functions differs).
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

struct sub_5AAB8_s0;
struct sub_5AAB8_s1;
struct sub_5AAB8_s2;
struct sub_5AAB8_s3;
struct sub_5AAB8_s4;
struct sub_5AAB8_s5;
struct sub_5AAB8_s6;
struct sub_5AAB8_s7;
struct sub_5AAB8_s8;
struct sub_5AAB8_s9;
extern "C" {
void *sub_59B08(const char *object);
void sub_5AAB8(struct sub_5AAB8_s9 *p0);
}

extern "C" void *sub_59B08(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0x38;

    if (*(const int *)(entry + 0x8) == 1339)
        return *(void *const *)entry;
    return 0;
}

struct sub_5AAB8_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
};

struct sub_5AAB8_s0 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned int f_8;
    float f_c;
    unsigned int f_10;
};
struct sub_5AAB8_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_5AAB8_s2 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_5AAB8_s3 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_5AAB8_s4 {
    char pad_0[0x54];
    struct sub_5AAB8_s1 *f_54;
};
struct sub_5AAB8_s5 {
    char pad_0[0x54];
    struct sub_5AAB8_s2 *f_54;
};
struct sub_5AAB8_s6 {
    char pad_0[0x54];
    struct sub_5AAB8_s3 *f_54;
};
struct sub_5AAB8_s7 {
    char pad_0[0x14];
    struct sub_5AAB8_s5 *f_14;
};
struct sub_5AAB8_s8 {
    char pad_0[0x14];
    struct sub_5AAB8_s6 *f_14;
};
struct sub_5AAB8_s9 {
    char pad_0[0x10];
    struct sub_5AAB8_s8 *f_10;
    unsigned int f_14;
    unsigned int f_18;
    unsigned int f_1c;
    char pad_20[0x50];
    float f_70;
    unsigned short f_74;
    unsigned short f_76;
};

extern "C" {
extern unsigned char sub_109C0(unsigned int, int);
extern int sub_10C00(unsigned int, int);
extern void sub_11070(void *, void *);
extern void sub_11230(void *, void *, float, float, float);
extern void sub_12DA0(void *, void *, float, float, float, void *);
extern void sub_137E0(void *, int);
extern void sub_13CA0(void *, void *, float);
}

extern "C" void sub_5AAB8(struct sub_5AAB8_s9 *p0)
{
    char l0[16];
    struct sub_5AAB8_l1 l1;
    struct sub_5AAB8_s0 *r0 = (struct sub_5AAB8_s0 *)(sub_59B08((char *)p0));
    p0->f_14 = r0->f_0;
    p0->f_18 = r0->f_4;
    p0->f_1c = r0->f_8;
    p0->f_70 = r0->f_c;
    p0->f_76 = r0->f_10;
    p0->f_74 = 1;
    struct sub_5AAB8_s7 *v0 = (struct sub_5AAB8_s7 *)p0->f_10;
    int r1 = sub_10C00((unsigned int)v0->f_14, 0);
    unsigned char r2 = sub_109C0((unsigned int)v0->f_14, 0);
    if (r2 != 0 && r1 != -1) {
        int r3 = sub_10C00((unsigned int)v0->f_14, 0);
        struct sub_5AAB8_s4 *v1 = (struct sub_5AAB8_s4 *)v0->f_14;
        sub_13CA0(v1, (void *)(((struct sub_5AAB8_s1 *)v1->f_54)->f_40
                + (r3 << 5)), 0.05f);
    }
    sub_137E0(&l1, 0x17);
    l1.f_0 = (unsigned int)v0->f_14;
    l1.f_64 = 1;
    sub_11070(l0, &l1);
    struct sub_5AAB8_s5 *v3 = v0->f_14;
    struct sub_5AAB8_s2 *v4 = v3->f_54;
    char *v5 = v4->f_40;
    char *q0 = v5 + 0x460;
    sub_12DA0(v3, q0, 0.0f, 0.5f, 0.05f, v3);
    struct sub_5AAB8_s8 *v6 = p0->f_10;
    struct sub_5AAB8_s6 *v7 = v6->f_14;
    struct sub_5AAB8_s3 *v8 = v7->f_54;
    char *v9 = v8->f_40;
    char *q1 = v9 + 0x280;
    sub_11230(v7, q1, 0.0f, 0.5f, 0.05f);
}
