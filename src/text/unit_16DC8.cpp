/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_17198` calls `sub_16DC8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_16DC8`
 * Address  : 0x00016DC8
 * Extent   : 0x00016DC8 .. 0x00016E38 (112 bytes, 28 instructions)
 * Symbol   : `sub_17198`
 * Address  : 0x00017198
 * Extent   : 0x00017198 .. 0x00017238 (160 bytes, 40 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_14A48`, at 0x00014A48 (disc)
 * Callee   : `sub_15870`, at 0x00015870 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00888044, 0x00888048, 0x0088804C (disc),
 *            the slots of the three TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 272 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_16DC8.cpp
 *     disc: match: 112 bytes at 0x16DC8, and its TOC entries at 0x888044,
 *       0x888048, 0x88804C
 *     disc: match: 160 bytes at 0x17198, and its TOC entries at 0x888044,
 *       0x888048, 0x88804C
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
 * * `sub_16DC8`.  It calls `sub_14A48`. It tests `r0 != -1`: when it
 *   holds, it calls `sub_11230`.
 * * `sub_17198`.  It calls `sub_16DC8` and `sub_15870` and `sub_13310`
 *   and writes five fields.
 *
 * The TOC
 * -------
 * The functions read three entries of the TOC; they follow each other,
 * but the code first reads them in another order than the disc lays them.
 * The compiler writes a file's entries in the order of their first use,
 * function after function, so another function of the game's file reads
 * one of them first, or the compiler's order of their first use is not
 * the code's.  The gate compiles the file to the compiler's assembly,
 * gives each entry a section of its own and places it at the slot whose
 * entry holds the same value on the disc, and compares the linked entries
 * with the disc's; each one holds the address of what the code names.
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
 *   of the functions in it is their order on the disc.  The disc lays the
 *   file's TOC entries in another order than the one in which its code
 *   first reads them; what put them in that order - another function of
 *   the game's file, or the compiler's order of their first use - is not
 *   known, and the gate places each at its slot.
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

struct sub_17198_s0;
struct sub_17198_s1;
extern "C" {
extern void sub_11230(void *, void *, float, float, float);
extern int sub_14A48(void *, int);
void sub_16DC8(char *p0);
void sub_17198(struct sub_17198_s1 *p0);
}

extern "C" void sub_16DC8(char *p0)
{
    char *v0 = *(char *const *)(p0 + 0x10);
    int r0 = sub_14A48(v0, 7);
    if (r0 != -1) {
        char *v1 = *(char *const *)(v0 + 0x14);
        char *v2 = *(char *const *)(v1 + 0x54);
        sub_11230(v1,
                  (void *)((r0 << 5) + *(const unsigned int *)(v2 + 0x40)),
                  0.0f,
                  1.0f,
                  0.05f);
    }
}

struct sub_17198_ivec4 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
    unsigned int w;
} __attribute__((aligned(16)));

struct sub_17198_l0 {
    unsigned long long f_0;
    unsigned int f_8;
};

struct sub_17198_s0 {
    unsigned long long f_0;
    unsigned int f_8;
};
struct sub_17198_s1 {
    char pad_0[0x10];
    char *f_10;
    char pad_14[0x1C];
    struct sub_17198_ivec4 f_30;
    unsigned char f_40;
    unsigned char f_41;
};

extern "C" {
extern void sub_13310(struct sub_17198_ivec4 *, void *);
extern void sub_15870(struct sub_17198_l0 *, void *);
}

extern "C" void sub_17198(struct sub_17198_s1 *p0)
{
    struct sub_17198_l0 l0;
    struct sub_17198_ivec4 l1;
    sub_16DC8((char *)p0);
    char *v0 = p0->f_10;
    struct sub_17198_s0 *q0 = (struct sub_17198_s0 *)((char *)p0 + 0x18);
    char *q1 = v0 + 0x70;
    sub_15870(&l0, q1);
    q0->f_0 = l0.f_0;
    q0->f_8 = l0.f_8;
    sub_13310(&l1, q0);
    p0->f_30 = l1;
    p0->f_40 = 0;
    p0->f_41 = 0;
}
