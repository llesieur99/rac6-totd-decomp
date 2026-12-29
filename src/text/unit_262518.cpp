/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_262578` calls `sub_262518`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_262518`
 * Address  : 0x00262518
 * Extent   : 0x00262518 .. 0x00262574 (92 bytes, 23 instructions)
 * Symbol   : `sub_262578`
 * Address  : 0x00262578
 * Extent   : 0x00262578 .. 0x0026257C (4 bytes, 1 instructions)
 * Callee   : `sub_252858`, at 0x00252858 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00898618, 0x0089861C (disc),
 *            the slots of the two TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 96 bytes of the
 *            two functions are reproduced at their addresses, and the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_262518.cpp
 *     disc: match: 92 bytes at 0x262518, and its TOC entries at 0x898618,
 *       0x89861C
 *     disc: match: 4 bytes at 0x262578, and its TOC entries at 0x898618,
 *       0x89861C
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
 * * `sub_262518`.  It writes five fields, at offsets from 0x0 to 0x68 of
 *   two objects. It calls `sub_252858` and passes it two arguments: the
 *   address 0x6C bytes into its first argument and 1.
 * * `sub_262578`.  It forwards its arguments and return value to
 *   `sub_262518` with a single relative branch.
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

struct sub_262518_s0;
struct sub_262518_s1;
extern "C" {
void sub_262518(char *p0);
void sub_262578(char *p0);
}

struct sub_262518_s0 {
    char pad_0[0x68];
    unsigned char f_68;
};
struct sub_262518_s1 {
    float f_0;
    float f_4;
    float f_8;
    float f_c;
};

extern "C" {
extern void sub_252858(void *, int);
}

extern "C" void sub_262518(char *p0)
{
    char *m_p0 = p0;
    struct sub_262518_s0 *q1 = (struct sub_262518_s0 *)(m_p0 + 0x6C);
    struct sub_262518_s1 *q0 = (struct sub_262518_s1 *)(m_p0 + 0x80);
    q0->f_0 = 0.5f;
    q0->f_8 = 0.5f;
    q0->f_4 = 0.75f;
    q0->f_c = 0.75f;
    q1->f_68 = 0;
    sub_252858(q1, 1);
}

extern "C" void sub_262578(char *p0)
{
    sub_262518(p0);
}
