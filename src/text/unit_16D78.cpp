/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_17118` calls `sub_16D78`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_16D78`
 * Address  : 0x00016D78
 * Extent   : 0x00016D78 .. 0x00016DC8 (80 bytes, 20 instructions)
 * Symbol   : `sub_17118`
 * Address  : 0x00017118
 * Extent   : 0x00017118 .. 0x00017194 (124 bytes, 31 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 204 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_16D78.cpp
 *     disc: match: 80 bytes at 0x16D78
 *     disc: match: 124 bytes at 0x17118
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
 * * `sub_16D78`.  It calls `sub_12960`. It tests `r0 != 0`: when it
 *   holds, it writes one field.
 * * `sub_17118`.  It calls `sub_16D78` and `sub_11190`. It tests
 *   `r1 != 0`: when it holds, it calls `sub_13310` and writes one field.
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
extern int sub_12960(void *, int);
void sub_16D78(char *p0);
void sub_17118(char *p0);
}

extern "C" void sub_16D78(char *p0)
{
    char *v0 = *(char *const *)(p0 + 0x10);
    char *q0 = v0 + 0x8;
    int r0 = sub_12960(q0, 0x6B);
    if (r0 != 0) {
        *(unsigned char *)(p0 + 0x41) = 1;
    }
}

struct sub_17118_ivec4 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
    unsigned int w;
} __attribute__((aligned(16)));

extern "C" {
extern unsigned char sub_11190(void *);
extern void sub_13310(struct sub_17118_ivec4 *, void *);
}

extern "C" void sub_17118(char *p0)
{
    struct sub_17118_ivec4 l0;
    sub_16D78(p0);
    char *q0 = p0 + 0x18;
    unsigned char r1 = sub_11190(q0);
    if (r1 != 0) {
        sub_13310(&l0, q0);
        *(struct sub_17118_ivec4 *)(p0 + 0x30) = l0;
    }
}
