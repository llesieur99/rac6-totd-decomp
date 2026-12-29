/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_2EC108` calls `sub_2EC058`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_2EC058`
 * Address  : 0x002EC058
 * Extent   : 0x002EC058 .. 0x002EC108 (176 bytes, 44 instructions)
 * Symbol   : `sub_2EC108`
 * Address  : 0x002EC108
 * Extent   : 0x002EC108 .. 0x002EC1A8 (160 bytes, 40 instructions)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_253048`, at 0x00253048 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x0089F974 (disc), the first of the TOC entries the file
 *            reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 336 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x0089F974.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_2EC058.cpp
 *     disc: match: 176 bytes at 0x2EC058, and its TOC entries at 0x89F974
 *     disc: match: 160 bytes at 0x2EC108, and its TOC entries at 0x89F974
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
 * * `sub_2EC058`.  It calls `sub_253048` and `sub_252E28` and
 *   `sub_24F0E8` and writes three fields.
 * * `sub_2EC108`.  It tests `v0 == 0`: when it holds, it calls
 *   `sub_252E28` and `sub_24F0E8` and `sub_2EC058` and writes three
 *   fields.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x0089F974 on.  The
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
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (one of its two functions differs).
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

struct sub_2EC058_s0;
struct sub_2EC108_s0;
extern "C" {
void sub_2EC058(struct sub_2EC058_s0 *p0, int p1);
void sub_2EC108(struct sub_2EC108_s0 *p0);
}

struct sub_2EC058_l0 {
    unsigned short f_0;
    unsigned short f_2;
    char pad_4[12];
};
struct sub_2EC058_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[16];
    unsigned short f_78;
    char pad_7a[4];
    unsigned char f_7e;
    char pad_7f[1];
};

struct sub_2EC058_s0 {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x6];
    unsigned short f_1e;
    unsigned short f_20;
    char pad_22[0xE];
    float f_30;
};

extern "C" {
extern void sub_24F0E8(void *, void *);
extern void sub_252E28(void *, int);
extern void sub_253048(void *, int);
}

extern "C" void sub_2EC058(struct sub_2EC058_s0 *p0, int p1)
{
    struct sub_2EC058_l0 l0;
    struct sub_2EC058_l1 l1;
    char *q0 = (char *)p0 + 0x1E;
    sub_253048(q0, 0);
    sub_252E28(&l1, 0x62);
    l1.f_78 = (p1 & 0xFF);
    l1.f_7e = 1;
    l1.f_0 = p0->f_14;
    l1.f_64 = 1;
    sub_24F0E8(&l0, &l1);
    p0->f_1e = l0.f_0;
    p0->f_20 = l0.f_2;
    p0->f_30 = 10.0f;
}

struct sub_2EC108_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
};

struct sub_2EC108_s0 {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x1C];
    unsigned char f_34;
    unsigned char f_35;
};

extern "C" {
extern void sub_24F0E8(void *, void *);
extern void sub_252E28(void *, int);
}

extern "C" void sub_2EC108(struct sub_2EC108_s0 *p0)
{
    char l0[16];
    struct sub_2EC108_l1 l1;
    unsigned char v0 = p0->f_35;
    if (v0 == 0) {
        p0->f_35 = 1;
        sub_252E28(&l1, 2);
        l1.f_0 = p0->f_14;
        l1.f_64 = 1;
        sub_24F0E8(l0, &l1);
        p0->f_34 = v0;
        sub_2EC058((struct sub_2EC058_s0 *)p0, 0);
        p0->f_35 = 1;
    }
}
