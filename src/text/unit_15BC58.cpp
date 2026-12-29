/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_15C5D8` calls `sub_15BC58`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_15BC58`
 * Address  : 0x0015BC58
 * Extent   : 0x0015BC58 .. 0x0015BCB8 (96 bytes, 24 instructions)
 * Symbol   : `sub_15C5D8`
 * Address  : 0x0015C5D8
 * Extent   : 0x0015C5D8 .. 0x0015C6F0 (280 bytes, 70 instructions)
 * Callee   : `sub_10DC0`, at 0x00010DC0 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008929C8, 0x008929DC, 0x008929E0 (disc),
 *            the slots of the three TOC entries the file reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 376 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_15BC58.cpp
 *     disc: match: 96 bytes at 0x15BC58, and its TOC entries at 0x8929C8,
 *       0x8929DC, 0x8929E0
 *     disc: match: 280 bytes at 0x15C5D8, and its TOC entries at 0x8929C8,
 *       0x8929DC, 0x8929E0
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
 * * `sub_15BC58`.  It returns an `int`.
 * * `sub_15C5D8`.  It tests `v0 == 0`: when it holds, it calls
 *   `sub_15BC58` and tests again; otherwise it tests again.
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
 *   these functions lie (docs/COMPILER.md, the language of the game's
 *   files), and the code agrees: the condition of a C++ `if` is a `bool`,
 *   and the compiler lays the tests out as the disc has them; the same
 *   `if` in C gives other bytes.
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

struct sub_15C5D8_s0;
struct sub_15C5D8_s1;
struct sub_15C5D8_s2;
extern "C" {
int sub_15BC58(char *p0, float f0);
void sub_15C5D8(struct sub_15C5D8_s2 *p0);
}

extern "C" int sub_15BC58(char *p0, float f0)
{
    char *v0 = *(char *const *)((char *)p0 + 0x4);
    char *q0 = (char *)p0 + 0x40;
    char *q1 = v0 + 0x30;
    if ((((*(const float *)(q0 + 0x8) - *(const float *)(q1 + 0x8))
            * (*(const float *)(q0 + 0x8) - *(const float *)(q1 + 0x8)))
            + (((*(const float *)q0 - *(const float *)q1)
            * (*(const float *)q0 - *(const float *)q1))
            + ((*(const float *)(q0 + 0x4) - *(const float *)(q1 + 0x4))
            * (*(const float *)(q0 + 0x4)
            - *(const float *)(q1 + 0x4))))) < (f0 * f0)) {
        return 1;
    } else {
        return 0;
    }
}

struct sub_15C5D8_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_15C5D8_s1 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_15C5D8_s2 {
    char pad_0[0x4];
    unsigned int f_4;
};

extern "C" {
extern struct sub_15C5D8_s1 g_10731D00[];
extern int sub_10DC0(unsigned int);
extern unsigned char sub_11330(unsigned int);
}

extern "C" void sub_15C5D8(struct sub_15C5D8_s2 *p0)
{
    struct sub_15C5D8_s0 *q0 = (struct sub_15C5D8_s0 *)((char *)p0 + 0x28);
    unsigned int v0 = q0->f_0;
    if (v0 == 0) {
        int r3 = sub_15BC58((char *)p0, 1.5f);
        if (r3 != 0) {
            q0->f_0 = 1;
            q0->f_8 = 1;
            q0->f_4 = g_10731D00->f_b4;
        }
    } else {
        if (v0 == 1) {
            unsigned char r0 = sub_11330(p0->f_4);
            if (r0 == 0) {
                int r1 = sub_10DC0(p0->f_4);
                if (r1 == 1 && sub_15BC58((char *)p0, 0.1f) != 0) {
                    q0->f_8 = v0;
                    q0->f_0 = 2;
                    q0->f_4 = g_10731D00->f_b4;
                }
            } else {
                q0->f_8 = v0;
                q0->f_0 = 2;
                q0->f_4 = g_10731D00->f_b4;
            }
        }
    }
}
