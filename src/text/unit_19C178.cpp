/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Four functions of one source file: `sub_19C378` calls `sub_19C178`;
 * `sub_19C378` calls `sub_19C260`; `sub_19C378` calls `sub_19C338`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_19C178`
 * Address  : 0x0019C178
 * Extent   : 0x0019C178 .. 0x0019C1A8 (48 bytes, 12 instructions)
 * Symbol   : `sub_19C260`
 * Address  : 0x0019C260
 * Extent   : 0x0019C260 .. 0x0019C2A8 (72 bytes, 18 instructions)
 * Symbol   : `sub_19C338`
 * Address  : 0x0019C338
 * Extent   : 0x0019C338 .. 0x0019C378 (64 bytes, 16 instructions)
 * Symbol   : `sub_19C378`
 * Address  : 0x0019C378
 * Extent   : 0x0019C378 .. 0x0019C3B8 (64 bytes, 16 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00893EF0, 0x00893F18, 0x00893F1C (disc),
 *            the slots of the three TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 248 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_19C178.cpp
 *     disc: match: 48 bytes at 0x19C178, and its TOC entries at 0x893EF0,
 *       0x893F18, 0x893F1C
 *     disc: match: 72 bytes at 0x19C260, and its TOC entries at 0x893EF0,
 *       0x893F18, 0x893F1C
 *     disc: match: 64 bytes at 0x19C338, and its TOC entries at 0x893EF0,
 *       0x893F18, 0x893F1C
 *     disc: match: 64 bytes at 0x19C378, and its TOC entries at 0x893EF0,
 *       0x893F18, 0x893F1C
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
 * * `sub_19C178`.  It tests `p1 != 0`: when it holds, it writes one
 *   field; otherwise it writes one field.
 * * `sub_19C260`.  It tests `p1 != 0`: when it holds, it writes two
 *   fields; otherwise it writes two fields.
 * * `sub_19C338`.  It calls `sub_11230`.
 * * `sub_19C378`.  It calls `sub_19C260` and passes it two arguments: its
 *   first argument and 1. It then calls `sub_19C178` and passes it two
 *   arguments: its first argument and 1. It then calls `sub_19C338` and
 *   passes it its first argument.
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
 *   it fails (each of its functions differs).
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
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A parameter `sub_19C378` hands unchanged to a routine of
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

struct sub_19C178_s0;
struct sub_19C260_s0;
struct sub_19C338_s0;
struct sub_19C338_s1;
struct sub_19C338_s2;
extern "C" {
void sub_19C178(struct sub_19C178_s0 *p0, int p1);
void sub_19C260(struct sub_19C260_s0 *p0, int p1);
void sub_19C338(struct sub_19C338_s2 *p0);
void sub_19C378(struct sub_19C260_s0 *p0);
}

struct sub_19C178_s0 {
    char pad_0[0xE2C];
    unsigned int f_e2c;
};

extern "C" void sub_19C178(struct sub_19C178_s0 *p0, int p1)
{
    if (p1 != 0) {
        p0->f_e2c = (p0->f_e2c | 2);
    } else {
        p0->f_e2c = (p0->f_e2c & 0xFFFFFFFD);
    }
}

struct sub_19C260_s0 {
    char pad_0[0xE18];
    float f_e18;
    char pad_e1c[0x10];
    unsigned int f_e2c;
};

extern "C" void sub_19C260(struct sub_19C260_s0 *p0, int p1)
{
    if (p1 != 0) {
        p0->f_e18 = 0.5f;
        p0->f_e2c = ((p0->f_e2c & 0xFFFFEFFF) | 0x880);
    } else {
        p0->f_e18 = 0.5f;
        p0->f_e2c = ((p0->f_e2c & -0x881) | 0x1000);
    }
}

struct sub_19C338_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_19C338_s1 {
    char pad_0[0x54];
    struct sub_19C338_s0 *f_54;
};
struct sub_19C338_s2 {
    char pad_0[0x14];
    struct sub_19C338_s1 *f_14;
};

extern "C" {
extern void sub_11230(void *, unsigned int, float, float, float);
}

extern "C" void sub_19C338(struct sub_19C338_s2 *p0)
{
    struct sub_19C338_s1 *v0 = p0->f_14;
    struct sub_19C338_s0 *v1 = v0->f_54;
    sub_11230(v0, v1->f_40, 0.0f, 1.0f, 0.5f);
}

extern "C" void sub_19C378(struct sub_19C260_s0 *p0)
{
    sub_19C260(p0, 1);
    sub_19C178((struct sub_19C178_s0 *)p0, 1);
    sub_19C338((struct sub_19C338_s2 *)p0);
}
