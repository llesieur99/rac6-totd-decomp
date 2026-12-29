/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_3BBB18` calls `sub_3BB158`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_3BB158`
 * Address  : 0x003BB158
 * Extent   : 0x003BB158 .. 0x003BB1C4 (108 bytes, 27 instructions)
 * Symbol   : `sub_3BBB18`
 * Address  : 0x003BBB18
 * Extent   : 0x003BBB18 .. 0x003BBBC0 (168 bytes, 42 instructions)
 * Callee   : `sub_24EF38`, at 0x0024EF38 (disc)
 * Callee   : `sub_24F9C8`, at 0x0024F9C8 (disc)
 * Callee   : `sub_24FB68`, at 0x0024FB68 (disc)
 * Callee   : `sub_24FB88`, at 0x0024FB88 (disc)
 * Callee   : `sub_2526B8`, at 0x002526B8 (disc)
 * Callee   : `sub_253048`, at 0x00253048 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A36C8 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 276 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008A36C8.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_3BB158.cpp
 *     disc: match: 108 bytes at 0x3BB158, and its TOC entries at 0x8A36C8
 *     disc: match: 168 bytes at 0x3BBB18, and its TOC entries at 0x8A36C8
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
 * * `sub_3BB158`.  It calls `sub_24F9C8`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_24FB88` and `sub_24EF38` and `sub_2526B8`.
 * * `sub_3BBB18`.  It calls `sub_24FB68` and `sub_253048`. It tests
 *   `p0->f_38a != 0 && p0->f_24 != 4`: when it holds, it calls
 *   `sub_3BB158` and writes four fields.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A36C8 on.  The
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
 *   and uses.  A parameter `sub_3BB158` hands unchanged to a routine of
 *   the file has the type of the routine's parameter: as an integer, the
 *   compiler would extend it at the call, which the disc does not do.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_3BBB18_s0;
struct sub_3BBB18_s1;
struct sub_3BBB18_s2;
extern "C" {
extern char *sub_24EF38(void *);
extern char *sub_24F9C8(void *);
extern char *sub_24FB88(void);
extern void sub_2526B8(void *, int, unsigned int);
void sub_3BB158(void *p0, int p1);
void sub_3BBB18(struct sub_3BBB18_s2 *p0);
}

extern "C" void sub_3BB158(void *p0, int p1)
{
    char *r0 = sub_24F9C8((void *)p1);
    if (r0 != 0) {
        char *v0 = *(char *const *)(r0 + 0x40);
        char *r1 = sub_24FB88();
        char *r2 = sub_24EF38(r1);
        char *v1 = *(char *const *)(v0 + 0x8);
        sub_2526B8(r2,
                   (int)*(const unsigned int *)(v0 + 0x54),
                   *(const unsigned int *)(v1 + 0x54));
    }
}

struct sub_3BBB18_s0 {
    float f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_3BBB18_s1 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_3BBB18_s2 {
    char pad_0[0x24];
    unsigned int f_24;
    char pad_28[0x34C];
    unsigned int f_374;
    char pad_378[0x12];
    unsigned char f_38a;
};

extern "C" {
extern struct sub_3BBB18_s1 g_10731D00[];
extern void sub_24FB68(void *);
extern void sub_253048(void *, int);
}

extern "C" void sub_3BBB18(struct sub_3BBB18_s2 *p0)
{
    sub_24FB68(p0);
    char *q0 = (char *)p0 + 0x1E;
    sub_253048(q0, 0);
    if (p0->f_38a != 0 && p0->f_24 != 4) {
        sub_3BB158(p0, (int)p0->f_374);
        struct sub_3BBB18_s0 *q1 = (struct sub_3BBB18_s0 *)((char *)p0 + 0x24);
        p0->f_38a = 0;
        q1->f_0 = 0.0f;
        q1->f_8 = 1;
        q1->f_4 = g_10731D00->f_b4;
    }
}
