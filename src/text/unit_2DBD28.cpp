/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_2DBDC0` calls `sub_2DBD28`;
 * `sub_2DBE30` calls `sub_2DBD28`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_2DBD28`
 * Address  : 0x002DBD28
 * Extent   : 0x002DBD28 .. 0x002DBDC0 (152 bytes, 38 instructions)
 * Symbol   : `sub_2DBDC0`
 * Address  : 0x002DBDC0
 * Extent   : 0x002DBDC0 .. 0x002DBE2C (108 bytes, 27 instructions)
 * Symbol   : `sub_2DBE30`
 * Address  : 0x002DBE30
 * Extent   : 0x002DBE30 .. 0x002DBE64 (52 bytes, 13 instructions)
 * Callee   : `sub_24FDD8`, at 0x0024FDD8 (disc)
 * Callee   : `sub_251098`, at 0x00251098 (disc)
 * Callee   : `sub_2513F8`, at 0x002513F8 (disc)
 * Callee   : `sub_251EB8`, at 0x00251EB8 (disc)
 * Callee   : `sub_252748`, at 0x00252748 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x0089F3E8 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc. Where this header says "the disc" of a
 * comparison or of a measure of the flags, it was taken on that disc.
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
 * * `sub_2DBD28`.  It calls `sub_251098` and `sub_252748` and writes five
 *   fields.
 * * `sub_2DBDC0`.  It calls `sub_2513F8` and `sub_24FDD8` and
 *   `sub_2DBD28` and writes one field.
 * * `sub_2DBE30`.  It calls `sub_251EB8` and passes it its first
 *   argument. It then calls `sub_2DBD28` and passes it its first
 *   argument.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x0089F3E8 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (each of its functions differs).
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (two of its three functions differ).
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
 *   and uses.  A parameter `sub_2DBE30` hands unchanged to a routine of
 *   the file has the type of the routine's parameter: as an integer, the
 *   compiler would extend it at the call, which the disc does not do.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source matches the European disc. The gate has to be run on the
 * US disc before the bodies are proven there.
 */

struct sub_2DBD28_s0;
struct sub_2DBD28_s1;
struct sub_2DBD28_s2;
struct sub_2DBD28_s3;
extern "C" {
extern void sub_251EB8(void *);
void sub_2DBD28(struct sub_2DBD28_s3 *p0);
void sub_2DBDC0(struct sub_2DBD28_s3 *p0);
void sub_2DBE30(struct sub_2DBD28_s3 *p0);
}

struct sub_2DBD28_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_2DBD28_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_2DBD28_s1 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_2DBD28_s2 {
    char pad_0[0x30];
    struct sub_2DBD28_vec4 f_30;
};
struct sub_2DBD28_s3 {
    char pad_0[0x14];
    struct sub_2DBD28_s2 *f_14;
    char pad_18[0x14];
    unsigned char f_2c;
    char pad_2d[0xE3];
    struct sub_2DBD28_vec4 f_110;
};

extern "C" {
extern struct sub_2DBD28_s1 g_10731D00[];
extern void sub_251098(unsigned int, void *);
extern void sub_252748(void *, float, int);
}

extern "C" void sub_2DBD28(struct sub_2DBD28_s3 *p0)
{
    char *q0 = (char *)p0 + 0x100;
    p0->f_2c = 0;
    sub_251098((unsigned int)p0->f_14, q0);
    struct sub_2DBD28_s2 *v0 = p0->f_14;
    struct sub_2DBD28_s0 *q1 = (struct sub_2DBD28_s0 *)((char *)p0 + 0x20);
    v0->f_30 = p0->f_110;
    q1->f_0 = 0;
    q1->f_8 = 1;
    char *q2 = (char *)p0 + 0x40;
    q1->f_4 = g_10731D00->f_b4;
    sub_252748(q2, 1.0f, 0);
}

extern "C" {
extern void sub_24FDD8(void *, unsigned int);
extern void sub_2513F8(void *);
}

extern "C" void sub_2DBDC0(struct sub_2DBD28_s3 *p0)
{
    sub_2513F8(p0);
    char *q0 = (char *)p0 + 0x100;
    sub_24FDD8(q0, (unsigned int)p0->f_14);
    struct sub_2DBD28_s2 *v0 = p0->f_14;
    p0->f_110 = v0->f_30;
    sub_2DBD28(p0);
}

extern "C" void sub_2DBE30(struct sub_2DBD28_s3 *p0)
{
    sub_251EB8(p0);
    sub_2DBD28(p0);
}
