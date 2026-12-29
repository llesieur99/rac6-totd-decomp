/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Four functions of one source file: `sub_455548` calls `sub_4550B8`;
 * `sub_455548` calls `sub_455258`; `sub_455548` calls `sub_4552D0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_4550B8`
 * Address  : 0x004550B8
 * Extent   : 0x004550B8 .. 0x004550E0 (40 bytes, 10 instructions)
 * Symbol   : `sub_455258`
 * Address  : 0x00455258
 * Extent   : 0x00455258 .. 0x004552D0 (120 bytes, 30 instructions)
 * Symbol   : `sub_4552D0`
 * Address  : 0x004552D0
 * Extent   : 0x004552D0 .. 0x004553B0 (224 bytes, 56 instructions)
 * Symbol   : `sub_455548`
 * Address  : 0x00455548
 * Extent   : 0x00455548 .. 0x00455640 (248 bytes, 62 instructions)
 * Callee   : `sub_24F5A8`, at 0x0024F5A8 (disc)
 * Callee   : `sub_24FA48`, at 0x0024FA48 (disc)
 * Callee   : `sub_251488`, at 0x00251488 (disc)
 * Callee   : `sub_251538`, at 0x00251538 (disc)
 * Callee   : `sub_251708`, at 0x00251708 (disc)
 * Callee   : `sub_252698`, at 0x00252698 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A5B00, 0x008A5B18, 0x008A5B30 (disc),
 *            the slots of the three TOC entries the file reads
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 632 bytes of
 *            the four functions are reproduced at their addresses, and
 *            the linked TOC entries hold what the disc's hold at their
 *            slots.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_4550B8.cpp
 *     disc: match: 40 bytes at 0x4550B8, and its TOC entries at 0x8A5B00,
 *       0x8A5B18, 0x8A5B30
 *     disc: match: 120 bytes at 0x455258, and its TOC entries at 0x8A5B00,
 *       0x8A5B18, 0x8A5B30
 *     disc: match: 224 bytes at 0x4552D0, and its TOC entries at 0x8A5B00,
 *       0x8A5B18, 0x8A5B30
 *     disc: match: 248 bytes at 0x455548, and its TOC entries at 0x8A5B00,
 *       0x8A5B18, 0x8A5B30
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
 * * `sub_4550B8`.  It writes 2 into the 32-bit field at 0x0 of the member
 *   0xB0 bytes into its first argument; it copies the float field at 0xB4
 *   of the global `g_10731D00` to the float field at 0x4 of the member
 *   0xB0 bytes into its first argument; it writes 1 into the byte at 0x8
 *   of the member 0xB0 bytes into its first argument.
 * * `sub_455258`.  It calls `sub_252698`. It tests a condition: when it
 *   holds, it sets the result; otherwise it sets the result to `1`. It
 *   returns an `int`.
 * * `sub_4552D0`.  It tests a condition: when it holds, it calls
 *   `sub_251708` and returns `(bool)r0`; otherwise it does nothing more.
 *   It returns an `int`.
 * * `sub_455548`.  It calls `sub_24FA48`. It runs rounds while
 *   `sub_251538(l0) != 0` holds: each round, it calls `sub_251488` and
 *   `sub_24F5A8` and tests again.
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
 *   it fails (each of its functions differs).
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
 *   file without it fails (one of its four functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A parameter `sub_455258` hands unchanged to a routine of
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

struct sub_4550B8_s0;
struct sub_455548_s0;
struct sub_455548_s1;
struct sub_455548_s2;
extern "C" {
extern char *sub_252698(void *);
extern char g_10723AC0[];
extern int sub_251708(void *, void *);
void sub_4550B8(char *p0);
int sub_455258(void *p0, void *p1);
int sub_4552D0(char *p0, char *p1, float f0);
void sub_455548(struct sub_455548_s2 *p0);
}

struct sub_4550B8_s0 {
    char pad_0[0xB4];
    float f_b4;
};

extern "C" {
extern struct sub_4550B8_s0 g_10731D00[];
}

extern "C" void sub_4550B8(char *p0)
{
    char *q0 = (char *)p0 + 0xB0;
    *(unsigned int *)q0 = 2;
    *(unsigned char *)(q0 + 0x8) = 1;
    *(float *)(q0 + 0x4) = g_10731D00->f_b4;
}

extern "C" int sub_455258(void *p0, void *p1)
{
    char *r0 = sub_252698(p1);
    unsigned long long rv0;
    if (*(const unsigned int *)((r0 + 0x10000) - 0x4F90) != 0
            && *(const unsigned int *)((r0 + 0x10000) - 0x4F90) != 3) {
        rv0 = (*(const unsigned int *)((r0 + 0x10000) - 0x4F90) == 4);
    } else {
        rv0 = 1;
    }
    return rv0;
}

extern "C" int sub_4552D0(char *p0, char *p1, float f0)
{
    if (*(const unsigned int *)((char *)p0 + 0xC8) != -1) {
        char *v0 = *(char *const *)((char *)p1 + 0x14);
        char *q0 = v0 + 0x30;
        int r0 =
            sub_251708(q0, (void *)((*(const unsigned int *)((char *)p0
                    + 0xC8) * 0x90) + *(const unsigned int *)g_10723AC0));
        return (bool)r0;
    } else {
        char *v1 = *(char *const *)((char *)p0 + 0x14);
        char *v2 = *(char *const *)((char *)p1 + 0x14);
        char *q1 = v1 + 0x30;
        char *q2 = v2 + 0x30;
        if ((((*(const float *)(q1 + 0x8) - *(const float *)(q2 + 0x8))
                * (*(const float *)(q1 + 0x8) - *(const float *)(q2 + 0x8)))
                + (((*(const float *)q1 - *(const float *)q2)
                * (*(const float *)q1 - *(const float *)q2))
                + ((*(const float *)(q1 + 0x4) - *(const float *)(q2 + 0x4))
                * (*(const float *)(q1 + 0x4)
                - *(const float *)(q2 + 0x4))))) < f0) {
            return 1;
        } else {
            return 0;
        }
    }
}

struct sub_455548_s0 {
    char pad_0[0x14];
    struct sub_455548_s1 *f_14;
};
struct sub_455548_s1 {
    char pad_0[0x48];
    unsigned long long f_48;
};
struct sub_455548_s2 {
    char pad_0[0xC0];
    unsigned long long f_c0;
};

extern "C" {
extern void sub_24F5A8(void *);
extern void sub_24FA48(void *);
extern char *sub_251488(void *);
extern unsigned char sub_251538(void *);
}

extern "C" void sub_455548(struct sub_455548_s2 *p0)
{
    char l0[16];
    sub_24FA48(l0);
    while (sub_251538(l0) != 0) {
        struct sub_455548_s0 *r2 = (struct sub_455548_s0 *)(sub_251488(l0));
        if (r2 != 0) {
            unsigned char r3 = sub_4552D0((char *)p0, (char *)r2, 16.0f);
            if (r3 != 0) {
                struct sub_455548_s1 *v0 = r2->f_14;
                p0->f_c0 = v0->f_48;
                unsigned char r4 = sub_455258((void *)p0, r2);
                if (r4 != 0) {
                    sub_4550B8((char *)p0);
                }
            }
        }
        sub_24F5A8(l0);
    }
}
