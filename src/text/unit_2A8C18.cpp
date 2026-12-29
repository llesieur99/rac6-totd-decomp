/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_2A8DE8` calls `sub_2A8C18`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_2A8C18`
 * Address  : 0x002A8C18
 * Extent   : 0x002A8C18 .. 0x002A8DE8 (464 bytes, 116 instructions)
 * Symbol   : `sub_2A8DE8`
 * Address  : 0x002A8DE8
 * Extent   : 0x002A8DE8 .. 0x002A9040 (600 bytes, 150 instructions)
 * Callee   : `sub_250338`, at 0x00250338 (disc)
 * Callee   : `sub_251408`, at 0x00251408 (disc)
 * Callee   : `sub_2518C8`, at 0x002518C8 (disc)
 * Callee   : `sub_251C78`, at 0x00251C78 (disc)
 * Callee   : `sub_252BE8`, at 0x00252BE8 (disc)
 * Callee   : `sub_252CA8`, at 0x00252CA8 (disc)
 * Callee   : `sub_28FBE8`, at 0x0028FBE8 (disc)
 * Callee   : `sub_28FDB8`, at 0x0028FDB8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00899660, 0x00899664, 0x00899668, 0x0089E830,
 *            0x0089E864, 0x0089E954, 0x0089E968, 0x0089E96C (disc),
 *            the slots of the eight TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 1064 bytes of
 *            the two functions are reproduced at their addresses, the
 *            linked TOC entries hold what the disc's hold at their slots
 *            and the linked strings are the disc's bytes at the addresses
 *            the entries hold.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_2A8C18.cpp
 *     disc: match: 464 bytes at 0x2A8C18, and its TOC entries at 0x899660,
 *       0x899664, 0x899668, 0x89E830, 0x89E864, 0x89E954, 0x89E968, 0x89E96C,
 *       and its strings at 0x1001C1A8, 0x1001C1B8, 0x1001C1C8, 0x100209D8,
 *       0x10021440, 0x10021530
 *     disc: match: 600 bytes at 0x2A8DE8, and its TOC entries at 0x899660,
 *       0x899664, 0x899668, 0x89E830, 0x89E864, 0x89E954, 0x89E968, 0x89E96C,
 *       and its strings at 0x1001C1A8, 0x1001C1B8, 0x1001C1C8, 0x100209D8,
 *       0x10021440, 0x10021530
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
 * * `sub_2A8C18`.  It tests a condition: when it holds, it calls
 *   `sub_251408` and returns `0`; otherwise it calls `sub_2518C8` and
 *   tests again. It returns an `int`.
 * * `sub_2A8DE8`.  It tests a condition: when it holds, it calls
 *   `sub_2A8C18`; otherwise it calls `sub_2518C8` and tests again. It
 *   returns an `int`.
 *
 * The TOC
 * -------
 * The functions read eight entries of the TOC; they do not follow each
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
 *   these functions lie (docs/COMPILER.md, the language of the game's
 *   files), and the code agrees: the condition of a C++ `if` is a `bool`,
 *   and the compiler lays the tests out as the disc has them; the same
 *   `if` in C gives other bytes.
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

extern "C" {
int sub_2A8C18(int p0);
int sub_2A8DE8(int p0);
}

struct sub_2A8C18_word {
    unsigned int w;
};

extern "C" {
extern int sub_250338(int, int, const char *, int, void *);
extern void sub_251408(int, const char *, void *);
extern char *sub_2518C8(int, int, int);
extern float sub_251C78(int, int, float);
extern int sub_252BE8(int, int, void *);
extern int sub_252CA8(int, int, int, void *);
extern void sub_28FDB8(struct sub_2A8C18_word,
                       struct sub_2A8C18_word,
                       struct sub_2A8C18_word,
                       float);
}

extern "C" int sub_2A8C18(int p0)
{
    char l0[16];
    if (sub_250338(p0, 1, "moby_handle", 0, l0) == 0
            || sub_250338(p0,
                          2,
                          "volume_handle",
                          0,
                          l0) == 0 || sub_250338(p0,
                          3,
                          "volume_handle",
                          0,
                          l0) == 0 || sub_252CA8(p0,
                          4,
                          0,
                          l0) == 0 || sub_252BE8(p0,
                          5,
                          l0) == 0)
        goto e0;
    {
        char *r6 = sub_2518C8(p0, 1, 0);
        if (r6 != 0) {
            struct sub_2A8C18_word v0 = *(struct sub_2A8C18_word const *)r6;
            char *r7 = sub_2518C8(p0, 2, 0);
            if (r7 != 0) {
                struct sub_2A8C18_word v1 =
                    *(struct sub_2A8C18_word const *)r7;
                char *r8 = sub_2518C8(p0, 3, 0);
                if (r8 != 0) {
                    struct sub_2A8C18_word v2 =
                        *(struct sub_2A8C18_word const *)r8;
                    float r9 = sub_251C78(p0, 4, 0.0f);
                    sub_28FDB8(v0, v1, v2, r9);
                } else {
                    sub_251408(p0, "Invalid volume_handle parameter.", 0);
                }
                return 0;
            } else {
                sub_251408(p0, "Invalid volume_handle parameter.", 0);
                return 0;
            }
        } else {
            sub_251408(p0, "Invalid moby_handle parameter.", 0);
            return 0;
        }
    }
e0:
    sub_251408(p0, "#ferror in function 'ally_skydive'.", l0);
    return 0;
}

struct sub_2A8DE8_pair {
    unsigned int f_0;
    unsigned int f_4;
};

struct sub_2A8DE8_word {
    unsigned int w;
};

extern "C" {
extern int sub_250338(int, int, const char *, int, void *);
extern void sub_251408(int, const char *, void *);
extern char *sub_2518C8(int, int, int);
extern float sub_251C78(int, int, float);
extern int sub_252BE8(int, int, void *);
extern int sub_252CA8(int, int, int, void *);
extern void sub_28FBE8(struct sub_2A8DE8_word,
                       struct sub_2A8DE8_word,
                       struct sub_2A8DE8_word,
                       float,
                       struct sub_2A8DE8_pair);
}

extern "C" int sub_2A8DE8(int p0)
{
    char l0[24];
    if (sub_250338(p0, 1, "moby_handle", 0, l0) == 0
            || sub_250338(p0,
                          2,
                          "volume_handle",
                          0,
                          l0) == 0 || sub_250338(p0,
                          3,
                          "volume_handle",
                          0,
                          l0) == 0 || sub_252CA8(p0,
                          4,
                          0,
                          l0) == 0 || sub_250338(p0,
                          5,
                          "area_handle",
                          0,
                          l0) == 0 || sub_252BE8(p0,
                          6,
                          l0) == 0)
        goto e0;
    {
        char *r7 = sub_2518C8(p0, 1, 0);
        if (r7 != 0) {
            struct sub_2A8DE8_word v0 = *(struct sub_2A8DE8_word const *)r7;
            char *r8 = sub_2518C8(p0, 2, 0);
            if (r8 != 0) {
                struct sub_2A8DE8_word v1 =
                    *(struct sub_2A8DE8_word const *)r8;
                char *r9 = sub_2518C8(p0, 3, 0);
                if (r9 != 0) {
                    struct sub_2A8DE8_word v2 =
                        *(struct sub_2A8DE8_word const *)r9;
                    float r10 = sub_251C78(p0, 4, 0.0f);
                    char *r11 = sub_2518C8(p0, 5, 0);
                    if (r11 != 0) {
                        struct sub_2A8DE8_pair w0 =
                            *(struct sub_2A8DE8_pair const *)r11;
                        struct sub_2A8DE8_pair w1 = w0;
                        sub_28FBE8(v0, v1, v2, r10, w1);
                    } else {
                        sub_251408(p0, "Invalid area_handle parameter.", 0);
                    }
                    return 0;
                } else {
                    sub_251408(p0, "Invalid volume_handle parameter.", 0);
                    return 0;
                }
            } else {
                sub_251408(p0, "Invalid volume_handle parameter.", 0);
                return 0;
            }
        } else {
            sub_251408(p0, "Invalid moby_handle parameter.", 0);
            return 0;
        }
    }
e0:
    {
        int r1 = sub_2A8C18(p0);
        return r1;
    }
}
