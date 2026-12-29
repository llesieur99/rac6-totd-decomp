/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_2419F0` calls `sub_2418F0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_2418F0`
 * Address  : 0x002418F0
 * Extent   : 0x002418F0 .. 0x002419F0 (256 bytes, 64 instructions)
 * Symbol   : `sub_2419F0`
 * Address  : 0x002419F0
 * Extent   : 0x002419F0 .. 0x00241A98 (168 bytes, 42 instructions)
 * Callee   : `sub_10790`, at 0x00010790 (disc)
 * Callee   : `sub_135E0`, at 0x000135E0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00897BC8 (disc), the first of the TOC entries the file
 *            reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 424 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x00897BC8.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_2418F0.cpp
 *     disc: match: 256 bytes at 0x2418F0, and its TOC entries at 0x897BC8
 *     disc: match: 168 bytes at 0x2419F0, and its TOC entries at 0x897BC8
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
 * * `sub_2418F0`.  It tests `p0->f_5b == 0`: when it holds, it calls
 *   `sub_135E0` and tests again. It tests `p0->f_5c == 0`: when it holds,
 *   it calls `sub_10790` and tests again. It tests `p0->f_5d == 0`: when
 *   it holds, it calls `sub_10790` and tests again.
 * * `sub_2419F0`.  It moves its variable on. It tests `q0->f_8 != 0`:
 *   when it holds, it moves its variable on. It calls a function through
 *   a pointer and `sub_2418F0` and writes one field.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x00897BC8 on.  The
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

struct sub_2418F0_s0;
struct sub_2419F0_s0;
struct sub_2419F0_s1;
struct sub_2419F0_s2;
struct sub_2419F0_s3;
extern "C" {
void sub_2418F0(struct sub_2418F0_s0 *p0);
void sub_2419F0(struct sub_2419F0_s3 *p0);
}

struct sub_2418F0_s0 {
    char pad_0[0x10];
    char *f_10;
    char pad_14[0x47];
    unsigned char f_5b;
    unsigned char f_5c;
    unsigned char f_5d;
};

extern "C" {
extern unsigned char sub_10790(void *, int, float);
extern unsigned char sub_135E0(void *, int, float);
}

extern "C" void sub_2418F0(struct sub_2418F0_s0 *p0)
{
    char *v0 = p0->f_10;
    char *q0 = v0 + 0x2C;
    if (p0->f_5b == 0) {
        unsigned char r2 = sub_135E0(q0, 0, -1.0f);
        if (r2 != 0) {
            p0->f_5b = 1;
        }
    }
    if (p0->f_5c == 0) {
        unsigned char r1 = sub_10790(q0, 1, -1.0f);
        if (r1 != 0) {
            p0->f_5c = 1;
        }
    }
    if (p0->f_5d == 0) {
        unsigned char r0 = sub_10790(q0, 2, -1.0f);
        if (r0 != 0) {
            p0->f_5d = 1;
        }
    }
}

struct sub_2419F0_s0 {
    char pad_0[0x8];
    unsigned char f_8;
};
struct sub_2419F0_s1 {
    char pad_0[0x2C];
    char *f_2c;
};
struct sub_2419F0_s2 {
    char pad_0[0x30];
    char *f_30;
};
struct sub_2419F0_s3 {
    struct sub_2419F0_s2 *f_0;
};


extern "C" void sub_2419F0(struct sub_2419F0_s3 *p0)
{
    unsigned char x0;
    struct sub_2419F0_s0 *q0 = (struct sub_2419F0_s0 *)((char *)p0 + 0x14);
    x0 = q0->f_8;
    if (q0->f_8 != 0) {
        x0 = 1;
    }
    q0->f_8 = 0;
    struct sub_2419F0_s1 *v0 = (struct sub_2419F0_s1 *)p0->f_0;
    char *v1 = v0->f_2c;
    ((void (*)(void *, unsigned char))v1)(p0, (unsigned char)x0);
    sub_2418F0((struct sub_2418F0_s0 *)p0);
    struct sub_2419F0_s2 *v2 = p0->f_0;
    char *v3 = v2->f_30;
    ((void (*)(void *))v3)(p0);
}
