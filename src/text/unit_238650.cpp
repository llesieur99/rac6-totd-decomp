/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Four functions of one source file: `sub_238680` calls `sub_238650`;
 * `sub_238708` calls `sub_238680`; `sub_238710` calls `sub_238680`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_238650`
 * Address  : 0x00238650
 * Extent   : 0x00238650 .. 0x00238680 (48 bytes, 12 instructions)
 * Symbol   : `sub_238680`
 * Address  : 0x00238680
 * Extent   : 0x00238680 .. 0x00238708 (136 bytes, 34 instructions)
 * Symbol   : `sub_238708`
 * Address  : 0x00238708
 * Extent   : 0x00238708 .. 0x0023870C (4 bytes, 1 instructions)
 * Symbol   : `sub_238710`
 * Address  : 0x00238710
 * Extent   : 0x00238710 .. 0x00238714 (4 bytes, 1 instructions)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00897800, 0x00897804, 0x00897808 (disc),
 *            the slots of the three TOC entries the file reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 192 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_238650.cpp
 *     disc: match: 48 bytes at 0x238650, and its TOC entries at 0x897800,
 *       0x897804, 0x897808
 *     disc: match: 136 bytes at 0x238680, and its TOC entries at 0x897800,
 *       0x897804, 0x897808
 *     disc: match: 4 bytes at 0x238708, and its TOC entries at 0x897800,
 *       0x897804, 0x897808
 *     disc: match: 4 bytes at 0x238710, and its TOC entries at 0x897800,
 *       0x897804, 0x897808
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
 * * `sub_238650`.  It tests `*(const unsigned int *)g_10731D00 == 4`:
 *   when it holds, it returns `1`; otherwise it returns `0`. It returns
 *   an `int`.
 * * `sub_238680`.  It calls `sub_238650` and writes one field. It tests
 *   `r0 != 0`: when it holds, it writes one field; otherwise it writes
 *   one field.
 * * `sub_238708`.  It forwards its arguments and return value to
 *   `sub_238680` with a single relative branch.
 * * `sub_238710`.  It forwards its arguments and return value to
 *   `sub_238680` with a single relative branch.
 *
 * The TOC
 * -------
 * The functions read three entries of the TOC; they follow each other,
 * but the code first reads them in another order than the disc lays them.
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
 *   it fails (one of its four functions differs).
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

struct sub_238680_s0;
struct sub_238680_s1;
extern "C" {
extern char g_10731D00[];
int sub_238650(char *p0);
void sub_238680(struct sub_238680_s1 *p0);
void sub_238708(struct sub_238680_s1 *p0);
void sub_238710(struct sub_238680_s1 *p0);
}

extern "C" int sub_238650(char *p0)
{
    if (*(const unsigned int *)g_10731D00 == 4) {
        return 1;
    } else {
        return 0;
    }
}

struct sub_238680_s0 {
    unsigned int f_0;
    char pad_4[0xD0];
    float f_d4;
};
struct sub_238680_s1 {
    char pad_0[0x14];
    unsigned int f_14;
    float f_18;
};

extern "C" void sub_238680(struct sub_238680_s1 *p0)
{
    p0->f_14 = ((struct sub_238680_s0 *)g_10731D00)->f_0;
    int r0 = sub_238650((char *)p0);
    if (r0 != 0) {
        p0->f_18 =
            (1.0f / ((((struct sub_238680_s0 *)g_10731D00)->f_d4
                    * -0.6666667f) + 1.0f));
    } else {
        p0->f_18 = 1.0f;
    }
}

extern "C" void sub_238708(struct sub_238680_s1 *p0)
{
    sub_238680(p0);
}

extern "C" void sub_238710(struct sub_238680_s1 *p0)
{
    sub_238680(p0);
}
