/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_117418` calls `sub_116FF0`;
 * `sub_1174D0` calls `sub_116FF0`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_116FF0`
 * Address  : 0x00116FF0
 * Extent   : 0x00116FF0 .. 0x00116FF8 (8 bytes, 2 instructions)
 * Symbol   : `sub_117418`
 * Address  : 0x00117418
 * Extent   : 0x00117418 .. 0x001174D0 (184 bytes, 46 instructions)
 * Symbol   : `sub_1174D0`
 * Address  : 0x001174D0
 * Extent   : 0x001174D0 .. 0x001174F8 (40 bytes, 10 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_195770`, at 0x00195770 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00891814, 0x00891818 (disc),
 *            the slots of the two TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 232 bytes of
 *            the three functions are reproduced at their addresses, and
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_116FF0.cpp
 *     disc: match: 8 bytes at 0x116FF0, and its TOC entries at 0x891814,
 *       0x891818
 *     disc: match: 184 bytes at 0x117418, and its TOC entries at 0x891814,
 *       0x891818
 *     disc: match: 40 bytes at 0x1174D0, and its TOC entries at 0x891814,
 *       0x891818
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
 * * `sub_116FF0`.  It returns the 32-bit value at offset 0x10 of the
 *   object, zero-extended.
 * * `sub_117418`.  It calls `sub_116FF0` and `sub_195770`. It tests
 *   `p0->f_14 == 0`: when it holds, it calls `sub_12B60` and tests again.
 * * `sub_1174D0`.  It calls `sub_116FF0` and passes it its first
 *   argument. It writes 0 into the byte at 0x8AC of the object the first
 *   call returns.
 *
 * The TOC
 * -------
 * The functions read two entries of the TOC; they follow each other, but
 * the code first reads them in another order than the disc lays them.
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
 *   it fails (two of its three functions differ).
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

struct sub_117418_s0;
struct sub_117418_s1;
struct sub_117418_s2;
extern "C" {
unsigned int sub_116FF0(const char *object);
void sub_117418(struct sub_117418_s2 *p0);
void sub_1174D0(const char *p0);
}

extern "C" unsigned int sub_116FF0(const char *object)
{
    return *(const unsigned int *)(object + 0x10);
}

struct sub_117418_s0 {
    char pad_0[0x88];
    char *f_88;
};
struct sub_117418_s1 {
    struct sub_117418_s0 *f_0;
};
struct sub_117418_s2 {
    char pad_0[0x4];
    unsigned int f_4;
    char pad_8[0x8];
    struct sub_117418_s1 *f_10;
    unsigned int f_14;
    char pad_18[0x14];
    float f_2c;
    float f_30;
};

extern "C" {
extern float sub_12B60(unsigned int);
extern void sub_195770(unsigned int, float, float);
}

extern "C" void sub_117418(struct sub_117418_s2 *p0)
{
    unsigned int r0 = sub_116FF0((char *)p0);
    sub_195770(r0, 25.0f, 0.5f);
    if (p0->f_14 == 0) {
        float r2 = sub_12B60(p0->f_4);
        if (p0->f_2c <= r2 && p0->f_30 >= r2) {
            struct sub_117418_s1 *v0 = p0->f_10;
            struct sub_117418_s0 *v1 = v0->f_0;
            char *v2 = v1->f_88;
            ((void (*)(void *))v2)(v0);
        }
    }
}

extern "C" void sub_1174D0(const char *p0)
{
    char *r0 = (char *)(sub_116FF0(p0));
    *(unsigned char *)(r0 + 0x8AC) = 0;
}
