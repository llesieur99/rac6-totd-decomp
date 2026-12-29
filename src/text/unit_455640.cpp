/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_4556F0` calls `sub_455640`;
 * `sub_455708` calls `sub_455640`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_455640`
 * Address  : 0x00455640
 * Extent   : 0x00455640 .. 0x004556F0 (176 bytes, 44 instructions)
 * Symbol   : `sub_4556F0`
 * Address  : 0x004556F0
 * Extent   : 0x004556F0 .. 0x00455708 (24 bytes, 6 instructions)
 * Symbol   : `sub_455708`
 * Address  : 0x00455708
 * Extent   : 0x00455708 .. 0x0045571C (20 bytes, 5 instructions)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A5B00 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 220 bytes of
 *            the three functions are reproduced at their addresses, and
 *            the linked TOC entries hold what the disc's hold from
 *            0x008A5B00.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_455640.cpp
 *     disc: match: 176 bytes at 0x455640, and its TOC entries at 0x8A5B00
 *     disc: match: 24 bytes at 0x4556F0, and its TOC entries at 0x8A5B00
 *     disc: match: 20 bytes at 0x455708, and its TOC entries at 0x8A5B00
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
 * * `sub_455640`.  It calls `sub_252E28` and `sub_24F0E8` and writes six
 *   fields.
 * * `sub_4556F0`.  It tests `*(const unsigned char *)(p0 + 0xE0) != 0`:
 *   when it holds, it calls `sub_455640`.
 * * `sub_455708`.  It calls `sub_455640` and writes one field.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A5B00 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (one of its three functions differs).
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

struct sub_455640_s0;
struct sub_455640_s1;
struct sub_455640_s2;
struct sub_455708_s0;
extern "C" {
void sub_455640(struct sub_455640_s2 *p0);
void sub_4556F0(char *p0);
void sub_455708(struct sub_455708_s0 *p0);
}

struct sub_455640_l0 {
    unsigned short f_0;
    unsigned short f_2;
    char pad_4[12];
};
struct sub_455640_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f[1];
};

struct sub_455640_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_455640_s1 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_455640_s2 {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x6];
    unsigned short f_1e;
    unsigned short f_20;
    char pad_22[0xB2];
    float f_d4;
    float f_d8;
};

extern "C" {
extern struct sub_455640_s1 g_10731D00[];
extern void sub_24F0E8(struct sub_455640_l0 *, void *);
extern void sub_252E28(void *, int);
}

extern "C" void sub_455640(struct sub_455640_s2 *p0)
{
    struct sub_455640_l0 l0;
    struct sub_455640_l1 l1;
    struct sub_455640_s0 *q0 = (struct sub_455640_s0 *)((char *)p0 + 0xB0);
    q0->f_8 = 1;
    q0->f_0 = 4;
    q0->f_4 = g_10731D00->f_b4;
    p0->f_d8 = p0->f_d4;
    sub_252E28(&l1, 0x5D);
    l1.f_7e = 1;
    l1.f_0 = p0->f_14;
    l1.f_64 = 1;
    sub_24F0E8(&l0, &l1);
    p0->f_1e = l0.f_0;
    p0->f_20 = l0.f_2;
}

extern "C" void sub_4556F0(char *p0)
{
    if (*(const unsigned char *)(p0 + 0xE0) != 0) {
        sub_455640((struct sub_455640_s2 *)p0);
    }
}

struct sub_455708_s0 {
    char pad_0[0xE0];
    unsigned char f_e0;
};


extern "C" void sub_455708(struct sub_455708_s0 *p0)
{
    p0->f_e0 = 1;
    sub_455640((struct sub_455640_s2 *)p0);
}
