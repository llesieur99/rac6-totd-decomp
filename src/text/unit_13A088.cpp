/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_13A4A8` calls `sub_13A088`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_13A088`
 * Address  : 0x0013A088
 * Extent   : 0x0013A088 .. 0x0013A090 (8 bytes, 2 instructions)
 * Symbol   : `sub_13A4A8`
 * Address  : 0x0013A4A8
 * Extent   : 0x0013A4A8 .. 0x0013A588 (224 bytes, 56 instructions)
 * Callee   : `sub_D0E68`, at 0x000D0E68 (disc)
 * Callee   : `sub_E3C30`, at 0x000E3C30 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x0089220C (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 232 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x0089220C.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_13A088.cpp
 *     disc: match: 8 bytes at 0x13A088, and its TOC entries at 0x89220C
 *     disc: match: 224 bytes at 0x13A4A8, and its TOC entries at 0x89220C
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
 * * `sub_13A088`.  It returns the 32-bit field at 0x10 of its first
 *   argument.
 * * `sub_13A4A8`.  It calls `sub_E3C30` and `sub_D0E68`. It tests
 *   `r1 != 0 && p0->f_80 != 0`: when it holds, it calls `sub_13A088`,
 *   writes two fields, tests again and moves its variable on.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x0089220C on.  The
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
 *   and uses.  `sub_13A088` returns `void *`: each caller of the file
 *   takes its result as a pointer, and an integer converted to a pointer
 *   in the caller is tested as the integer, on which the compiler lays
 *   out the branch otherwise than the disc.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_13A4A8_s0;
struct sub_13A4A8_s1;
struct sub_13A4A8_s2;
struct sub_13A4A8_s3;
struct sub_13A4A8_s4;
extern "C" {
void *sub_13A088(const char *object);
void sub_13A4A8(struct sub_13A4A8_s3 *p0);
}

extern "C" void *sub_13A088(const char *object)
{
    return (void *)(*(const unsigned int *)(object + 0x10));
}

struct sub_13A4A8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_13A4A8_s0 {
    char pad_0[0x20];
    struct sub_13A4A8_vec4 f_20;
};
struct sub_13A4A8_s1 {
    char pad_0[0x850];
    unsigned int f_850;
};
struct sub_13A4A8_s2 {
    unsigned int f_0;
};
struct sub_13A4A8_s3 {
    char pad_0[0x80];
    unsigned char f_80;
};
struct sub_13A4A8_s4 {
    char pad_0[0x30];
    struct sub_13A4A8_vec4 f_30;
};

extern "C" {
extern struct sub_13A4A8_s2 g_10723AC0[];
extern unsigned char sub_D0E68(void *);
extern void sub_E3C30(void *);
}

extern "C" void sub_13A4A8(struct sub_13A4A8_s3 *p0)
{
    struct sub_13A4A8_s4 *x0;
    sub_E3C30(p0);
    struct sub_13A4A8_s0 *q0 = (struct sub_13A4A8_s0 *)((char *)p0 + 0x20);
    unsigned char r1 = sub_D0E68(q0);
    if (r1 != 0 && p0->f_80 != 0) {
        struct sub_13A4A8_s1 *r2 =
            (struct sub_13A4A8_s1 *)(sub_13A088((char *)p0));
        x0 = 0;
        if (r2->f_850 != -1) {
            x0 =
                (struct sub_13A4A8_s4 *)((r2->f_850 * 0x90) + g_10723AC0->f_0);
        }
        q0->f_20 = x0->f_30;
        p0->f_80 = 0;
    }
}
