/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_1E85A8` calls `sub_1E8480`;
 * `sub_1E8C10` calls `sub_1E85A8`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_1E8480`
 * Address  : 0x001E8480
 * Extent   : 0x001E8480 .. 0x001E8494 (20 bytes, 5 instructions)
 * Symbol   : `sub_1E85A8`
 * Address  : 0x001E85A8
 * Extent   : 0x001E85A8 .. 0x001E85E0 (56 bytes, 14 instructions)
 * Symbol   : `sub_1E8C10`
 * Address  : 0x001E8C10
 * Extent   : 0x001E8C10 .. 0x001E8CA0 (144 bytes, 36 instructions)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008956A4, 0x008956AC (disc),
 *            the slots of the two TOC entries the file reads
 * Global   : `g_100608A8`, at 0x100608A8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 220 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_1E8480.cpp
 *     disc: match: 20 bytes at 0x1E8480, and its TOC entries at 0x8956A4,
 *       0x8956AC
 *     disc: match: 56 bytes at 0x1E85A8, and its TOC entries at 0x8956A4,
 *       0x8956AC
 *     disc: match: 144 bytes at 0x1E8C10, and its TOC entries at 0x8956A4,
 *       0x8956AC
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
 * * `sub_1E8480`.  It writes the float constant 1.65 into the float field
 *   at 0x64 of the object its first argument points to; it writes 0 into
 *   the 32-bit field at 0x68 of the object its first argument points to.
 * * `sub_1E85A8`.  It tests `p1 == 0 || p1->f_64 == p0->f_60`: when it
 *   holds, it calls `sub_1E8480` and writes two fields.
 * * `sub_1E8C10`.  It tests `p0->f_40 != 0`: when it holds, it calls
 *   `sub_13C10` and tests again.
 *
 * The TOC
 * -------
 * The functions read two entries of the TOC; they do not follow each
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
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (one of its three functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A parameter `sub_1E8C10` hands unchanged to a routine of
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

struct sub_1E85A8_s0;
struct sub_1E85A8_s1;
struct sub_1E85A8_s2;
struct sub_1E8C10_s0;
extern "C" {
void sub_1E8480(char *p0);
void sub_1E85A8(struct sub_1E85A8_s1 *p0, struct sub_1E85A8_s2 *p1);
void sub_1E8C10(struct sub_1E8C10_s0 *p0, struct sub_1E85A8_s2 *p1);
}

extern "C" void sub_1E8480(char *p0)
{
    *(float *)((char *)p0 + 0x64) = 1.65f;
    *(unsigned int *)((char *)p0 + 0x68) = 0;
}

struct sub_1E85A8_s0 {
    float f_0;
};
struct sub_1E85A8_s1 {
    char pad_0[0x60];
    unsigned int f_60;
    char pad_64[0x10];
    float f_74;
};
struct sub_1E85A8_s2 {
    char pad_0[0x64];
    unsigned int f_64;
};

extern "C" {
extern struct sub_1E85A8_s0 g_100608A8[];
}

extern "C" void sub_1E85A8(struct sub_1E85A8_s1 *p0, struct sub_1E85A8_s2 *p1)
{
    if (p1 == 0 || p1->f_64 == p0->f_60) {
        p0->f_60 = 0;
        p0->f_74 = g_100608A8->f_0;
        sub_1E8480((char *)p0);
    }
}

struct sub_1E8C10_s0 {
    char pad_0[0x40];
    char *f_40;
};

extern "C" {
extern unsigned char sub_13C10(void *, int);
}

extern "C" void sub_1E8C10(struct sub_1E8C10_s0 *p0, struct sub_1E85A8_s2 *p1)
{
    if (p0->f_40 != 0) {
        unsigned char r0 = sub_13C10(p0->f_40, 0x211);
        if (r0 != 0) {
            char *q0 = p0->f_40 + 0x1FC0;
            if (q0 != 0) {
                sub_1E85A8((struct sub_1E85A8_s1 *)q0, p1);
            }
        }
    }
}
