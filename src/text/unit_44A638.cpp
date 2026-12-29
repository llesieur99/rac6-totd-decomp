/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_44A6D8` calls `sub_44A638`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_44A638`
 * Address  : 0x0044A638
 * Extent   : 0x0044A638 .. 0x0044A694 (92 bytes, 23 instructions)
 * Symbol   : `sub_44A6D8`
 * Address  : 0x0044A6D8
 * Extent   : 0x0044A6D8 .. 0x0044A758 (128 bytes, 32 instructions)
 * Callee   : `sub_250588`, at 0x00250588 (disc)
 * Callee   : `sub_449D00`, at 0x00449D00 (disc)
 * Callee   : `sub_51F9E0`, at 0x0051F9E0 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A57D8 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 220 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008A57D8.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_44A638.cpp
 *     disc: match: 92 bytes at 0x44A638, and its TOC entries at 0x8A57D8
 *     disc: match: 128 bytes at 0x44A6D8, and its TOC entries at 0x8A57D8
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
 * * `sub_44A638`.  It calls `sub_250588` and `sub_51F9E0`.
 * * `sub_44A6D8`.  It calls `sub_449D00` and `sub_44A638`. It tests
 *   `p0->f_43c != 0`: when it holds, it calls a function through a
 *   pointer and writes one field.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A57D8 on.  The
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

struct sub_44A638_s0;
struct sub_44A638_s1;
struct sub_44A6D8_s0;
struct sub_44A6D8_s1;
extern "C" {
void sub_44A638(struct sub_44A638_s1 *p0);
void sub_44A6D8(struct sub_44A6D8_s1 *p0);
}

struct sub_44A638_s0 {
    char pad_0[0xA4];
    float f_a4;
};
struct sub_44A638_s1 {
    char pad_0[0x14];
    unsigned int f_14;
};

extern "C" {
extern struct sub_44A638_s0 g_10731D00[];
extern void sub_250588(void *, unsigned int, float, float, float, float);
extern void sub_51F9E0(unsigned int);
}

extern "C" void sub_44A638(struct sub_44A638_s1 *p0)
{
    char *q0 = (char *)p0 + 0x3F0;
    sub_250588(q0,
               p0->f_14,
               1.5707964f,
               1.5707964f,
               0.7853982f,
               g_10731D00->f_a4);
    sub_51F9E0(p0->f_14);
}

struct sub_44A6D8_s0 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_44A6D8_s1 {
    struct sub_44A6D8_s0 *f_0;
    char pad_4[0x438];
    unsigned int f_43c;
};

extern "C" {
extern void sub_449D00(void *);
}

extern "C" void sub_44A6D8(struct sub_44A6D8_s1 *p0)
{
    sub_449D00(p0);
    sub_44A638((struct sub_44A638_s1 *)p0);
    if (p0->f_43c != 0) {
        p0->f_43c = 0;
        ((void (*)(void *))(p0->f_0)->f_58)(p0);
    }
}
