/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_4421D0` calls `sub_4420C8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_4420C8`
 * Address  : 0x004420C8
 * Extent   : 0x004420C8 .. 0x004421D0 (264 bytes, 66 instructions)
 * Symbol   : `sub_4421D0`
 * Address  : 0x004421D0
 * Extent   : 0x004421D0 .. 0x00442280 (176 bytes, 44 instructions)
 * Callee   : `sub_2513F8`, at 0x002513F8 (disc)
 * Callee   : `sub_49E428`, at 0x0049E428 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A55C0 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 440 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008A55C0.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_4420C8.cpp
 *     disc: match: 264 bytes at 0x4420C8, and its TOC entries at 0x8A55C0
 *     disc: match: 176 bytes at 0x4421D0, and its TOC entries at 0x8A55C0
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
 * * `sub_4420C8`.  It tests `p0->f_3f != 0`: when it holds, it calls
 *   `sub_49E428` and tests again; otherwise it tests again.
 * * `sub_4421D0`.  It calls `sub_2513F8` and moves its variable on. It
 *   tests `p0->f_3c.b != 0`: when it holds, it moves its variable on. It
 *   writes three fields. It tests
 *   `(p0->f_3c.u & -0xFF0100) == 0x1000000`: when it holds, it calls
 *   `sub_4420C8`.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A55C0 on.  The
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

struct sub_4420C8_s0;
struct sub_4420C8_s1;
struct sub_4420C8_s2;
struct sub_4420C8_s3;
struct sub_4420C8_s4;
struct sub_4420C8_s5;
struct sub_4421D0_s0;
struct sub_4421D0_s1;
struct sub_4421D0_s2;
extern "C" {
void sub_4420C8(struct sub_4420C8_s5 *p0);
void sub_4421D0(struct sub_4421D0_s2 *p0);
}

struct sub_4420C8_s0 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_4420C8_s1 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_4420C8_s2 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_4420C8_s3 {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2E];
    struct sub_4420C8_s0 *f_80;
    char pad_84[0x4];
    struct sub_4420C8_s1 *f_88;
};
struct sub_4420C8_s4 {
    char pad_0[0x88];
    struct sub_4420C8_s2 *f_88;
};
struct sub_4420C8_s5 {
    char pad_0[0x14];
    struct sub_4420C8_s4 *f_14;
    char pad_18[0x27];
    unsigned char f_3f;
};

extern "C" {
extern void sub_49E428(void *, void *);
}

extern "C" void sub_4420C8(struct sub_4420C8_s5 *p0)
{
    if (p0->f_3f != 0) {
        struct sub_4420C8_s4 *v0 = p0->f_14;
        struct sub_4420C8_s2 *v1 = v0->f_88;
        sub_49E428(0, v1);
        if (v1 != 0) {
            v1->f_79 = (v1->f_79 & 0xFFFFFFF7);
        }
    } else {
        struct sub_4420C8_s3 *v2 = (struct sub_4420C8_s3 *)p0->f_14;
        if (v2->f_50 != 0xFFFF) {
            struct sub_4420C8_s0 *v4 = v2->f_80;
            struct sub_4420C8_s1 *v3 = v2->f_88;
            sub_49E428(v4, v3);
            if (v4 != 0) {
                v4->f_79 = (v4->f_79 & 0xFFFFFFF7);
            }
            if (v3 != 0) {
                v3->f_79 = (v3->f_79 & 0xFFFFFFF7);
            }
        }
    }
}

struct sub_4421D0_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_4421D0_s1 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_4421D0_s2 {
    char pad_0[0x3C];
    union {
        unsigned char b;
        unsigned int u;
    } f_3c;
};

extern "C" {
extern struct sub_4421D0_s1 g_10731D00[];
extern void sub_2513F8(void *);
}

extern "C" void sub_4421D0(struct sub_4421D0_s2 *p0)
{
    unsigned int x0;
    sub_2513F8(p0);
    struct sub_4421D0_s0 *q0 = (struct sub_4421D0_s0 *)((char *)p0 + 0x20);
    x0 = 0;
    if (p0->f_3c.b != 0) {
        x0 = 1;
    }
    q0->f_0 = x0;
    q0->f_8 = 1;
    q0->f_4 = g_10731D00->f_b4;
    if ((p0->f_3c.u & -0xFF0100) == 0x1000000) {
        sub_4420C8((struct sub_4420C8_s5 *)p0);
    }
}
