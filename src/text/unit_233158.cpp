/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Five functions of one source file: `sub_2333D0` calls `sub_233158`;
 * `sub_2333D0` calls `sub_233160`; `sub_2333D0` calls `sub_233188`;
 * `sub_2333D0` calls `sub_233250`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_233158`
 * Address  : 0x00233158
 * Extent   : 0x00233158 .. 0x00233160 (8 bytes, 2 instructions)
 * Symbol   : `sub_233160`
 * Address  : 0x00233160
 * Extent   : 0x00233160 .. 0x00233188 (40 bytes, 10 instructions)
 * Symbol   : `sub_233188`
 * Address  : 0x00233188
 * Extent   : 0x00233188 .. 0x00233194 (12 bytes, 3 instructions)
 * Symbol   : `sub_233250`
 * Address  : 0x00233250
 * Extent   : 0x00233250 .. 0x002332D0 (128 bytes, 32 instructions)
 * Symbol   : `sub_2333D0`
 * Address  : 0x002333D0
 * Extent   : 0x002333D0 .. 0x002334E0 (272 bytes, 68 instructions)
 * Callee   : `sub_13550`, at 0x00013550 (disc)
 * Callee   : `sub_1EA798`, at 0x001EA798 (disc)
 * Callee   : `sub_1EAB20`, at 0x001EAB20 (disc)
 * Callee   : `sub_1EAC00`, at 0x001EAC00 (disc)
 * Callee   : `sub_1EACE0`, at 0x001EACE0 (disc)
 * Callee   : `sub_1EBE68`, at 0x001EBE68 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00897564 (disc), the first of the TOC entries the file
 *            reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 460 bytes of
 *            the five functions are reproduced at their addresses, and
 *            the linked TOC entries hold what the disc's hold from
 *            0x00897564.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_233158.cpp
 *     disc: match: 8 bytes at 0x233158, and its TOC entries at 0x897564
 *     disc: match: 40 bytes at 0x233160, and its TOC entries at 0x897564
 *     disc: match: 12 bytes at 0x233188, and its TOC entries at 0x897564
 *     disc: match: 128 bytes at 0x233250, and its TOC entries at 0x897564
 *     disc: match: 272 bytes at 0x2333D0, and its TOC entries at 0x897564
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
 * * `sub_233158`.  It returns 0.
 * * `sub_233160`.  It tests a condition: when it holds, it returns `1`;
 *   otherwise it returns `0`. It returns a `bool`.
 * * `sub_233188`.  It returns a value computed from the byte at 0x133C of
 *   its first argument.
 * * `sub_233250`.  It tests `*(const float *)(q0 + 0x44) > 0.0f`: when it
 *   holds, it calls `sub_13550` and tests again; otherwise it returns
 *   `0`. It returns an `int`.
 * * `sub_2333D0`.  It calls `sub_1EAB20`. It tests `r0 != 0`: when it
 *   holds, it returns `1`; otherwise it calls `sub_1EAC00` and tests
 *   again. It returns an `int`.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x00897564 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (two of its five functions differ).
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
 *   file without it fails (one of its five functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A routine of the file a caller hands more arguments than
 *   it reads - `sub_233158` - takes them all: a parameter the code does
 *   not read changes none of its bytes, and C++ does not let a call hand
 *   more arguments than the definition takes.  `sub_233158` and
 *   `sub_233160` returns `void *`: each caller of the file takes its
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

struct sub_2333D0_s0;
extern "C" {
extern char *sub_13550(unsigned int);
void *sub_233158(char *p0);
bool sub_233160(char *p0);
unsigned long long sub_233188(char *p0);
int sub_233250(char *p0);
int sub_2333D0(struct sub_2333D0_s0 *p0);
}

extern "C" void *sub_233158(char *p0)
{
    return 0;
}

extern "C" bool sub_233160(char *p0)
{
    if (*(const unsigned int *)((char *)p0 + 0x1338) == 3) {
        return 1;
    } else {
        return 0;
    }
}

extern "C" unsigned long long sub_233188(char *p0)
{
    return (*(const unsigned char *)((char *)p0 + 0x133C) & 1);
}

extern "C" int sub_233250(char *p0)
{
    char *q0 = (char *)p0 + 0x12F0;
    if (*(const float *)(q0 + 0x44) > 0.0f) {
        char *r0 = sub_13550(*(const unsigned int *)(q0 + 0x48));
        if (r0 != 0) {
            unsigned long long rv0;
            if (*(const unsigned char *)(r0 + 0x2) != 8) {
                rv0 = (*(const unsigned char *)(r0 + 0x2) == 6);
            } else {
                rv0 = 1;
            }
            return rv0;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

struct sub_2333D0_s0 {
    char pad_0[0x14];
    char *f_14;
};

extern "C" {
extern int sub_1EA798(void *);
extern unsigned char sub_1EAB20(void *);
extern unsigned char sub_1EAC00(void *);
extern unsigned char sub_1EACE0(void *);
extern unsigned char sub_1EBE68(void *);
}

extern "C" int sub_2333D0(struct sub_2333D0_s0 *p0)
{
    char *v0 = p0->f_14;
    char *q0 = v0 + 0x30;
    unsigned char r0 = sub_1EAB20(q0);
    if (r0 != 0) {
        return 1;
    } else {
        char *v1 = p0->f_14;
        char *q1 = v1 + 0x30;
        unsigned char r1 = sub_1EAC00(q1);
        if (r1 == 0) {
            unsigned char r2 = sub_233250((char *)p0);
            if (r2 == 0) {
                char *v2 = p0->f_14;
                char *q2 = v2 + 0x30;
                unsigned char r3 = sub_1EACE0(q2);
                if (r3 == 0) {
                    char *r4 = (char *)(sub_233158((char *)p0));
                    if (r4 == 0) {
                        char *v3 = p0->f_14;
                        char *q3 = v3 + 0x30;
                        int r5 = sub_1EA798(q3);
                        if (r5 == 0) {
                            unsigned char r6 = sub_1EBE68(p0);
                            if (r6 == 0) {
                                int r7 = sub_233160((char *)p0);
                                if (r7 == 0) {
                                    int r8 = sub_233188((char *)p0);
                                    return r8;
                                } else {
                                    return 1;
                                }
                            } else {
                                return 1;
                            }
                        } else {
                            return 1;
                        }
                    } else {
                        return 1;
                    }
                } else {
                    return 1;
                }
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    }
}
