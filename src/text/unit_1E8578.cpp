/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_1E8DC0` calls `sub_1E8578`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_1E8578`
 * Address  : 0x001E8578
 * Extent   : 0x001E8578 .. 0x001E85A8 (48 bytes, 12 instructions)
 * Symbol   : `sub_1E8DC0`
 * Address  : 0x001E8DC0
 * Extent   : 0x001E8DC0 .. 0x001E8E60 (160 bytes, 40 instructions)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 208 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_1E8578.cpp
 *     disc: match: 48 bytes at 0x1E8578
 *     disc: match: 160 bytes at 0x1E8DC0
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
 * * `sub_1E8578`.  It returns a `bool`.
 * * `sub_1E8DC0`.  It tests `p0->f_40 != 0`: when it holds, it calls
 *   `sub_13C10` and tests again; otherwise it returns `0`. It returns an
 *   `int`.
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
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (one of its two functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A parameter `sub_1E8DC0` hands unchanged to a routine of
 *   the file has the type of the routine's parameter: as an integer, the
 *   compiler would extend it at the call, which the disc does not do.
 *   `sub_1E8578` returns `void *`: each caller of the file takes its
 *   result as a pointer, and an integer converted to a pointer in the
 *   caller is tested as the integer, on which the compiler lays out the
 *   branch otherwise than the disc.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_1E8DC0_s0;
extern "C" {
bool sub_1E8578(char *p0, char *p1);
int sub_1E8DC0(struct sub_1E8DC0_s0 *p0, char *p1);
}

extern "C" bool sub_1E8578(char *p0, char *p1)
{
    if (*(const unsigned int *)((char *)p1
            + 0x64) == *(const unsigned int *)((char *)p0
            + 0x60)) {
        return 1;
    } else {
        return 0;
    }
}

struct sub_1E8DC0_s0 {
    char pad_0[0x40];
    char *f_40;
};

extern "C" {
extern unsigned char sub_13C10(void *, int);
}

extern "C" int sub_1E8DC0(struct sub_1E8DC0_s0 *p0, char *p1)
{
    if (p0->f_40 != 0) {
        unsigned char r0 = sub_13C10(p0->f_40, 0x211);
        if (r0 != 0) {
            char *q0 = p0->f_40 + 0x1FC0;
            if (q0 != 0) {
                int r1 = sub_1E8578(q0, p1);
                return r1;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
