/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * 13 functions of one source file: routines of the file and the functions
 * that call them.  `sub_466258`, which twelve of them call.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_466258`
 * Address  : 0x00466258
 * Extent   : 0x00466258 .. 0x00466300 (168 bytes, 42 instructions)
 * Symbol   : `sub_4663D0`
 * Address  : 0x004663D0
 * Extent   : 0x004663D0 .. 0x004663F4 (36 bytes, 9 instructions)
 * Symbol   : `sub_4663F8`
 * Address  : 0x004663F8
 * Extent   : 0x004663F8 .. 0x00466420 (40 bytes, 10 instructions)
 * Symbol   : `sub_466420`
 * Address  : 0x00466420
 * Extent   : 0x00466420 .. 0x00466448 (40 bytes, 10 instructions)
 * Symbol   : `sub_466448`
 * Address  : 0x00466448
 * Extent   : 0x00466448 .. 0x00466470 (40 bytes, 10 instructions)
 * Symbol   : `sub_466470`
 * Address  : 0x00466470
 * Extent   : 0x00466470 .. 0x00466498 (40 bytes, 10 instructions)
 * Symbol   : `sub_4664C0`
 * Address  : 0x004664C0
 * Extent   : 0x004664C0 .. 0x004664E8 (40 bytes, 10 instructions)
 * Symbol   : `sub_466500`
 * Address  : 0x00466500
 * Extent   : 0x00466500 .. 0x00466528 (40 bytes, 10 instructions)
 * Symbol   : `sub_466568`
 * Address  : 0x00466568
 * Extent   : 0x00466568 .. 0x00466590 (40 bytes, 10 instructions)
 * Symbol   : `sub_466590`
 * Address  : 0x00466590
 * Extent   : 0x00466590 .. 0x004665B8 (40 bytes, 10 instructions)
 * Symbol   : `sub_4665B8`
 * Address  : 0x004665B8
 * Extent   : 0x004665B8 .. 0x004665E0 (40 bytes, 10 instructions)
 * Symbol   : `sub_4665E0`
 * Address  : 0x004665E0
 * Extent   : 0x004665E0 .. 0x004665F0 (16 bytes, 4 instructions)
 * Symbol   : `sub_4665F0`
 * Address  : 0x004665F0
 * Extent   : 0x004665F0 .. 0x0046662C (60 bytes, 15 instructions)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A5F00 (disc), the first of the TOC entries the file
 *            reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 640 bytes of
 *            the 13 functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008A5F00.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_466258.cpp
 *     disc: match: 168 bytes at 0x466258, and its TOC entries at 0x8A5F00
 *     disc: match: 36 bytes at 0x4663D0, and its TOC entries at 0x8A5F00
 *
 * and a line like these for each of the others.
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
 * * `sub_466258`.  It runs a round `v0->f_6a4` times: each round, it
 *   tests again. It returns a `float`.
 * * `sub_4663D0`.  It calls `sub_466258` and passes it four arguments:
 *   its first argument; the float field at 0x0 of the object at the sum
 *   of the 32-bit field at 0x48 of its first argument and a value
 *   computed from its second argument; 2; and its third argument.
 * * `sub_4663F8`.  It calls `sub_466258` and passes it four arguments:
 *   its first argument; the float field at 0x0 of the object at the sum
 *   of the 32-bit field at 0x48 of its first argument and a value
 *   computed from its second argument; 3; and its third argument.
 * * `sub_466420`.  It calls `sub_466258` and passes it four arguments:
 *   its first argument; the float field at 0x0 of the object at the sum
 *   of the 32-bit field at 0x48 of its first argument and a value
 *   computed from its second argument; 4; and its third argument.
 * * `sub_466448`.  It calls `sub_466258` and passes it four arguments:
 *   its first argument; the float field at 0x0 of the object at the sum
 *   of the 32-bit field at 0x48 of its first argument and a value
 *   computed from its second argument; 5; and its third argument.
 * * `sub_466470`.  It calls `sub_466258` and passes it four arguments:
 *   its first argument; the float field at 0x0 of the object at the sum
 *   of the 32-bit field at 0x48 of its first argument and a value
 *   computed from its second argument; 6; and its third argument.
 * * `sub_4664C0`.  It calls `sub_466258` and passes it four arguments:
 *   its first argument; the float field at 0x0 of the object at the sum
 *   of the 32-bit field at 0x48 of its first argument and a value
 *   computed from its second argument; 8; and its third argument.
 * * `sub_466500`.  It calls `sub_466258` and passes it four arguments:
 *   its first argument; the float field at 0x0 of the object at the sum
 *   of the 32-bit field at 0x48 of its first argument and a value
 *   computed from its second argument; 9; and its third argument.
 * * `sub_466568`.  It calls `sub_466258` and passes it four arguments:
 *   its first argument; the float field at 0x0 of the object at the sum
 *   of the 32-bit field at 0x48 of its first argument and a value
 *   computed from its second argument; 11; and its third argument.
 * * `sub_466590`.  It calls `sub_466258` and passes it four arguments:
 *   its first argument; the float field at 0x0 of the object at the sum
 *   of the 32-bit field at 0x48 of its first argument and a value
 *   computed from its second argument; 12; and its third argument.
 * * `sub_4665B8`.  It calls `sub_466258` and passes it four arguments:
 *   its first argument; the float field at 0x0 of the object at the sum
 *   of the 32-bit field at 0x48 of its first argument and a value
 *   computed from its second argument; 13; and its third argument.
 * * `sub_4665E0`.  It calls `sub_466258` and passes it four arguments:
 *   its first argument; the float constant 1.0; 14; and its second
 *   argument.
 * * `sub_4665F0`.  It calls `sub_466258` and passes it four arguments:
 *   its first argument; the float constant 1.0; 15; and its second
 *   argument. It returns a value computed from the result of the first
 *   call.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A5F00 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (twelve of its 13 functions differ).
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
 *   and uses.  A parameter `sub_4665E0` and `sub_4665F0` hands unchanged
 *   to a routine of the file has the type of the routine's parameter: as
 *   an integer, the compiler would extend it at the call, which the disc
 *   does not do.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_466258_s0;
struct sub_466258_s1;
struct sub_4663D0_s0;
struct sub_4663F8_s0;
struct sub_466420_s0;
struct sub_466448_s0;
struct sub_466470_s0;
struct sub_4664C0_s0;
struct sub_466500_s0;
struct sub_466568_s0;
struct sub_466590_s0;
struct sub_4665B8_s0;
extern "C" {
float sub_466258(struct sub_466258_s1 *p0, float f0, int p2, unsigned int p3);
void sub_4663D0(struct sub_4663D0_s0 *p0, int p1, unsigned int p2);
void sub_4663F8(struct sub_4663F8_s0 *p0, int p1, unsigned int p2);
void sub_466420(struct sub_466420_s0 *p0, int p1, unsigned int p2);
void sub_466448(struct sub_466448_s0 *p0, int p1, unsigned int p2);
void sub_466470(struct sub_466470_s0 *p0, int p1, unsigned int p2);
void sub_4664C0(struct sub_4664C0_s0 *p0, int p1, unsigned int p2);
void sub_466500(struct sub_466500_s0 *p0, int p1, unsigned int p2);
void sub_466568(struct sub_466568_s0 *p0, int p1, unsigned int p2);
void sub_466590(struct sub_466590_s0 *p0, int p1, unsigned int p2);
void sub_4665B8(struct sub_4665B8_s0 *p0, int p1, unsigned int p2);
void sub_4665E0(struct sub_466258_s1 *p0, unsigned int p1);
float sub_4665F0(struct sub_466258_s1 *p0, unsigned int p1);
}

struct sub_466258_a0 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_466258_a1 {
    char pad_0[0x450];
    struct sub_466258_a0 a[1];
};
struct sub_466258_a2 {
    unsigned int f_0;
    char pad_4[0x14];
};
struct sub_466258_a3 {
    char pad_0[0x468];
    struct sub_466258_a2 a[1];
};
struct sub_466258_a4 {
    char pad_0[0x4];
    float f_4;
    char pad_8[0x10];
};
struct sub_466258_a5 {
    char pad_0[0x468];
    struct sub_466258_a4 a[1];
};

struct sub_466258_s0 {
    char pad_0[0x6A4];
    unsigned int f_6a4;
};
struct sub_466258_s1 {
    char pad_0[0x48];
    struct sub_466258_s0 *f_48;
};

extern "C" float sub_466258(struct sub_466258_s1 *p0,
                            float f0,
                            int p2,
                            unsigned int p3)
{
    struct sub_466258_s0 *v0 = p0->f_48;
    float x2 = f0;
    float x4 = 1.0f;
    unsigned int x9;
    for (x9 = 0; x9 < v0->f_6a4; x9++) {
        if (((1 << x9) & p3) != 0
                && ((struct sub_466258_a1 *)v0)->a[x9].f_14 == p2) {
            if (((struct sub_466258_a3 *)v0)->a[x9].f_0 != 0) {
                x4 = (x4 + ((struct sub_466258_a5 *)v0)->a[x9].f_4);
            } else {
                x2 = (x2 + ((struct sub_466258_a5 *)v0)->a[x9].f_4);
            }
        }
    }
    return (x2 * x4);
}

struct sub_4663D0_a0 {
    float a[1];
};

struct sub_4663D0_s0 {
    char pad_0[0x48];
    char *f_48;
};


extern "C" void sub_4663D0(struct sub_4663D0_s0 *p0, int p1, unsigned int p2)
{
    char *v0 = p0->f_48;
    sub_466258((struct sub_466258_s1 *)p0,
               ((struct sub_4663D0_a0 *)v0)->a[p1],
               2,
               p2);
}

struct sub_4663F8_a0 {
    float a[1];
};

struct sub_4663F8_s0 {
    char pad_0[0x48];
    char *f_48;
};


extern "C" void sub_4663F8(struct sub_4663F8_s0 *p0, int p1, unsigned int p2)
{
    char *v0 = p0->f_48;
    sub_466258((struct sub_466258_s1 *)p0,
               ((struct sub_4663F8_a0 *)v0)->a[p1 + 20],
               3,
               p2);
}

struct sub_466420_a0 {
    float a[1];
};

struct sub_466420_s0 {
    char pad_0[0x48];
    char *f_48;
};


extern "C" void sub_466420(struct sub_466420_s0 *p0, int p1, unsigned int p2)
{
    char *v0 = p0->f_48;
    sub_466258((struct sub_466258_s1 *)p0,
               ((struct sub_466420_a0 *)v0)->a[p1 + 40],
               4,
               p2);
}

struct sub_466448_a0 {
    float a[1];
};

struct sub_466448_s0 {
    char pad_0[0x48];
    char *f_48;
};


extern "C" void sub_466448(struct sub_466448_s0 *p0, int p1, unsigned int p2)
{
    char *v0 = p0->f_48;
    sub_466258((struct sub_466258_s1 *)p0,
               ((struct sub_466448_a0 *)v0)->a[p1 + 60],
               5,
               p2);
}

struct sub_466470_a0 {
    float a[1];
};

struct sub_466470_s0 {
    char pad_0[0x48];
    char *f_48;
};


extern "C" void sub_466470(struct sub_466470_s0 *p0, int p1, unsigned int p2)
{
    char *v0 = p0->f_48;
    sub_466258((struct sub_466258_s1 *)p0,
               ((struct sub_466470_a0 *)v0)->a[p1 + 80],
               6,
               p2);
}

struct sub_4664C0_a0 {
    float a[1];
};

struct sub_4664C0_s0 {
    char pad_0[0x48];
    char *f_48;
};


extern "C" void sub_4664C0(struct sub_4664C0_s0 *p0, int p1, unsigned int p2)
{
    char *v0 = p0->f_48;
    sub_466258((struct sub_466258_s1 *)p0,
               ((struct sub_4664C0_a0 *)v0)->a[p1 + 120],
               8,
               p2);
}

struct sub_466500_a0 {
    float a[1];
};

struct sub_466500_s0 {
    char pad_0[0x48];
    char *f_48;
};


extern "C" void sub_466500(struct sub_466500_s0 *p0, int p1, unsigned int p2)
{
    char *v0 = p0->f_48;
    sub_466258((struct sub_466258_s1 *)p0,
               ((struct sub_466500_a0 *)v0)->a[p1 + 160],
               9,
               p2);
}

struct sub_466568_a0 {
    float a[1];
};

struct sub_466568_s0 {
    char pad_0[0x48];
    char *f_48;
};


extern "C" void sub_466568(struct sub_466568_s0 *p0, int p1, unsigned int p2)
{
    char *v0 = p0->f_48;
    sub_466258((struct sub_466258_s1 *)p0,
               ((struct sub_466568_a0 *)v0)->a[p1 + 220],
               0xB,
               p2);
}

struct sub_466590_a0 {
    float a[1];
};

struct sub_466590_s0 {
    char pad_0[0x48];
    char *f_48;
};


extern "C" void sub_466590(struct sub_466590_s0 *p0, int p1, unsigned int p2)
{
    char *v0 = p0->f_48;
    sub_466258((struct sub_466258_s1 *)p0,
               ((struct sub_466590_a0 *)v0)->a[p1 + 240],
               0xC,
               p2);
}

struct sub_4665B8_a0 {
    float a[1];
};

struct sub_4665B8_s0 {
    char pad_0[0x48];
    char *f_48;
};


extern "C" void sub_4665B8(struct sub_4665B8_s0 *p0, int p1, unsigned int p2)
{
    char *v0 = p0->f_48;
    sub_466258((struct sub_466258_s1 *)p0,
               ((struct sub_4665B8_a0 *)v0)->a[p1 + 260],
               0xD,
               p2);
}

extern "C" void sub_4665E0(struct sub_466258_s1 *p0, unsigned int p1)
{
    sub_466258(p0, 1.0f, 0xE, p1);
}

extern "C" float sub_4665F0(struct sub_466258_s1 *p0, unsigned int p1)
{
    float r0 = sub_466258(p0, 1.0f, 0xF, p1);
    return (r0 - 1.0f);
}
