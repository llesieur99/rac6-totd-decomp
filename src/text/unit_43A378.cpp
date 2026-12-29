/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_43A4D0` calls `sub_43A378`;
 * `sub_43A4D0` calls `sub_43A428`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_43A378`
 * Address  : 0x0043A378
 * Extent   : 0x0043A378 .. 0x0043A424 (172 bytes, 43 instructions)
 * Symbol   : `sub_43A428`
 * Address  : 0x0043A428
 * Extent   : 0x0043A428 .. 0x0043A4CC (164 bytes, 41 instructions)
 * Symbol   : `sub_43A4D0`
 * Address  : 0x0043A4D0
 * Extent   : 0x0043A4D0 .. 0x0043A548 (120 bytes, 30 instructions)
 * Callee   : `sub_439F40`, at 0x00439F40 (disc)
 * Callee   : `sub_4919F0`, at 0x004919F0 (disc)
 * Callee   : `sub_4944D8`, at 0x004944D8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A5340 (disc), the first of the TOC entries the file
 *            reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 456 bytes of
 *            the three functions are reproduced at their addresses, and
 *            the linked TOC entries hold what the disc's hold from
 *            0x008A5340.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_43A378.cpp
 *     disc: match: 172 bytes at 0x43A378, and its TOC entries at 0x8A5340
 *     disc: match: 164 bytes at 0x43A428, and its TOC entries at 0x8A5340
 *     disc: match: 120 bytes at 0x43A4D0, and its TOC entries at 0x8A5340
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
 * * `sub_43A378`.  It writes 0 into the byte at 0x50 of the object its
 *   first argument points to. It calls `sub_4919F0` and passes it the
 *   pointer at 0x40 of the object pointed to by the pointer at 0x54 of
 *   the object pointed to by the pointer at 0x14 of its first argument,
 *   advanced by 0x20. It then calls `sub_4944D8` and passes it four
 *   arguments: the 32-bit field at 0x14 of its first argument; the
 *   pointer at 0x40 of the object pointed to by the pointer at 0x54 of
 *   the object pointed to by the pointer at 0x14 of its first argument,
 *   advanced by 0x20; a value computed from the pointer at 0x6 of the
 *   object the first call returns, advanced by 0x-1; and the float
 *   constant 1.0.
 * * `sub_43A428`.  It writes 1 into the byte at 0x50 of the object its
 *   first argument points to. It calls `sub_4919F0` and passes it the
 *   32-bit field at 0x40 of the object pointed to by the pointer at 0x54
 *   of the object pointed to by the pointer at 0x14 of its first
 *   argument. It then calls `sub_4944D8` and passes it four arguments:
 *   the 32-bit field at 0x14 of its first argument; the 32-bit field at
 *   0x40 of the object pointed to by the pointer at 0x54 of the object
 *   pointed to by the pointer at 0x14 of its first argument; a value
 *   computed from the pointer at 0x6 of the object the first call
 *   returns, advanced by 0x-1; and the float constant 1.0.
 * * `sub_43A4D0`.  It calls `sub_439F40` and writes one field. It tests
 *   `p0->f_50 != 0`: when it holds, it calls `sub_43A428`; otherwise it
 *   calls `sub_43A378`.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A5340 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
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
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (two of its three functions differ).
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

struct sub_43A378_s0;
struct sub_43A378_s1;
struct sub_43A378_s2;
struct sub_43A378_s3;
struct sub_43A428_s0;
struct sub_43A428_s1;
struct sub_43A428_s2;
struct sub_43A428_s3;
struct sub_43A4D0_s0;
extern "C" {
void sub_43A378(struct sub_43A378_s3 *p0);
void sub_43A428(struct sub_43A428_s3 *p0);
void sub_43A4D0(struct sub_43A4D0_s0 *p0);
}

struct sub_43A378_s0 {
    char pad_0[0x6];
    unsigned short f_6;
};
struct sub_43A378_s1 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_43A378_s2 {
    char pad_0[0x54];
    struct sub_43A378_s1 *f_54;
};
struct sub_43A378_s3 {
    char pad_0[0x14];
    struct sub_43A378_s2 *f_14;
    char pad_18[0x38];
    unsigned char f_50;
};

extern "C" {
extern char *sub_4919F0(void *);
extern void sub_4944D8(unsigned int, void *, float, float);
}

extern "C" void sub_43A378(struct sub_43A378_s3 *p0)
{
    struct sub_43A378_s2 *v0 = p0->f_14;
    p0->f_50 = 0;
    struct sub_43A378_s1 *v1 = v0->f_54;
    char *v2 = v1->f_40;
    char *q0 = v2 + 0x20;
    struct sub_43A378_s0 *r0 = (struct sub_43A378_s0 *)(sub_4919F0(q0));
    sub_4944D8((unsigned int)p0->f_14, q0, (float)(int)(r0->f_6 - 0x1), 1.0f);
}

struct sub_43A428_s0 {
    char pad_0[0x6];
    unsigned short f_6;
};
struct sub_43A428_s1 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_43A428_s2 {
    char pad_0[0x54];
    struct sub_43A428_s1 *f_54;
};
struct sub_43A428_s3 {
    char pad_0[0x14];
    struct sub_43A428_s2 *f_14;
    char pad_18[0x38];
    unsigned char f_50;
};

extern "C" {
extern char *sub_4919F0(void *);
extern void sub_4944D8(unsigned int, void *, float, float);
}

extern "C" void sub_43A428(struct sub_43A428_s3 *p0)
{
    struct sub_43A428_s2 *v0 = p0->f_14;
    p0->f_50 = 1;
    struct sub_43A428_s1 *v1 = v0->f_54;
    unsigned int v2 = v1->f_40;
    struct sub_43A428_s0 *r0 =
        (struct sub_43A428_s0 *)(sub_4919F0((void *)v2));
    sub_4944D8((unsigned int)p0->f_14,
               (void *)v2,
               (float)(int)(r0->f_6 - 0x1),
               1.0f);
}

struct sub_43A4D0_s0 {
    char pad_0[0x44];
    unsigned int f_44;
    char pad_48[0x8];
    unsigned char f_50;
};

extern "C" {
extern void sub_439F40(void *);
}

extern "C" void sub_43A4D0(struct sub_43A4D0_s0 *p0)
{
    sub_439F40(p0);
    p0->f_44 = 0x1B;
    if (p0->f_50 != 0) {
        sub_43A428((struct sub_43A428_s3 *)p0);
    } else {
        sub_43A378((struct sub_43A378_s3 *)p0);
    }
}
