/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_E5EA8` calls `sub_E5D28`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_E5D28`
 * Address  : 0x000E5D28
 * Extent   : 0x000E5D28 .. 0x000E5D48 (32 bytes, 8 instructions)
 * Symbol   : `sub_E5EA8`
 * Address  : 0x000E5EA8
 * Extent   : 0x000E5EA8 .. 0x000E5F68 (192 bytes, 48 instructions)
 * Callee   : `sub_14000`, at 0x00014000 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00890A30, 0x00890A34, 0x00890A40, 0x00890A44,
 *            0x00890A48, 0x00890A4C (disc),
 *            the slots of the six TOC entries the file reads
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 224 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_E5D28.cpp
 *     disc: match: 32 bytes at 0xE5D28, and its TOC entries at 0x890A30,
 *       0x890A34, 0x890A40, 0x890A44, 0x890A48, 0x890A4C
 *     disc: match: 192 bytes at 0xE5EA8, and its TOC entries at 0x890A30,
 *       0x890A34, 0x890A40, 0x890A44, 0x890A48, 0x890A4C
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
 * * `sub_E5D28`.  It tests `(f0 * 2.5f) > 1.75f`: when it holds, it
 *   returns a value; otherwise it returns `(f0 * 2.5f)`. It returns a
 *   `float`.
 * * `sub_E5EA8`.  It calls `sub_14000`. It tests `r0 == 0`: when it
 *   holds, it calls `sub_E5D28` and writes one field; otherwise it writes
 *   two fields.
 *
 * The TOC
 * -------
 * The functions read six entries of the TOC; they do not follow each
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
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A routine of the file a caller hands more arguments than
 *   it reads - `sub_E5D28` - takes them all: a parameter the code does
 *   not read changes none of its bytes, and C++ does not let a call hand
 *   more arguments than the definition takes.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_E5EA8_s0;
struct sub_E5EA8_s1;
struct sub_E5EA8_s2;
extern "C" {
float sub_E5D28(char *p0, float f0);
void sub_E5EA8(struct sub_E5EA8_s2 *p0);
}

extern "C" float sub_E5D28(char *p0, float f0)
{
    if ((f0 * 2.5f) > 1.75f) {
        return (1.75f - ((f0 * 2.5f) - 1.75f));
    } else {
        return (f0 * 2.5f);
    }
}

struct sub_E5EA8_s0 {
    char pad_0[0xD0];
    float f_d0;
};
struct sub_E5EA8_s1 {
    char pad_0[0x14];
    struct sub_E5EA8_s0 *f_14;
};
struct sub_E5EA8_s2 {
    char pad_0[0x10];
    struct sub_E5EA8_s1 *f_10;
    char pad_14[0x3C];
    float f_50;
    unsigned int f_54;
    float f_58;
};

extern "C" {
extern char g_10731DA0[];
extern unsigned char sub_14000(void *, void *, float);
}

extern "C" void sub_E5EA8(struct sub_E5EA8_s2 *p0)
{
    char *q0 = (char *)p0 + 0x58;
    unsigned char r0 = sub_14000(g_10731DA0, q0, 1.0f);
    if (r0 == 0) {
        struct sub_E5EA8_s1 *v0 = p0->f_10;
        struct sub_E5EA8_s0 *v1 = v0->f_14;
        float r1 =
            sub_E5D28((char *)p0, (((p0->f_58 / 0.15f) * -0.6f) + 1.0f));
        v1->f_d0 = (r1 * p0->f_50);
    } else {
        p0->f_58 = 0.15f;
        p0->f_54 = 1;
    }
}
