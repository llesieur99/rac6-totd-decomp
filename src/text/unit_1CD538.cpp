/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_1CD958` calls `sub_1CD538`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_1CD538`
 * Address  : 0x001CD538
 * Extent   : 0x001CD538 .. 0x001CD5F8 (192 bytes, 48 instructions)
 * Symbol   : `sub_1CD958`
 * Address  : 0x001CD958
 * Extent   : 0x001CD958 .. 0x001CD990 (56 bytes, 14 instructions)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * Callee   : `sub_BF230`, at 0x000BF230 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 248 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_1CD538.cpp
 *     disc: match: 192 bytes at 0x1CD538
 *     disc: match: 56 bytes at 0x1CD958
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
 * * `sub_1CD538`.  It tests a condition: when it holds, it calls a
 *   function through a pointer and `sub_BEE48`, writes one field and
 *   returns `(unsigned char)r1`; otherwise it returns `0`. It returns an
 *   `int`.
 * * `sub_1CD958`.  It calls `sub_1CD538` and passes it its first
 *   argument. It then calls `sub_BF230` and passes it its first argument.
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
 *   and uses.  A parameter `sub_1CD958` hands unchanged to a routine of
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

struct sub_1CD538_s0;
struct sub_1CD538_s1;
extern "C" {
extern void sub_BF230(void *);
int sub_1CD538(struct sub_1CD538_s1 *p0);
void sub_1CD958(struct sub_1CD538_s1 *p0);
}

struct sub_1CD538_s0 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_1CD538_s1 {
    struct sub_1CD538_s0 *f_0;
    char pad_4[0x550];
    unsigned int f_554;
    char pad_558[0x2A8];
    unsigned char f_800;
    char pad_801[0xB];
    unsigned int f_80c;
    unsigned int f_810;
    char pad_814[0xFF];
    unsigned char f_913;
};

extern "C" {
extern unsigned char sub_BEE48(void *, int, int);
}

extern "C" int sub_1CD538(struct sub_1CD538_s1 *p0)
{
    if (p0->f_80c != -1 && p0->f_810 != -1 && p0->f_913 == 0
            && p0->f_554 == -1 && p0->f_800 != 0) {
        p0->f_913 = 1;
        int r0 = ((int (*)(void *, int))(p0->f_0)->f_58)(p0, 4);
        unsigned char r1 = sub_BEE48(p0, (int)r0, 1);
        return (unsigned char)r1;
    } else {
        return 0;
    }
}

extern "C" void sub_1CD958(struct sub_1CD538_s1 *p0)
{
    sub_1CD538(p0);
    sub_BF230(p0);
}
