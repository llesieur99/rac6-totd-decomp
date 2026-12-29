/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_61BD48` calls `sub_61BBA0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_61BBA0`
 * Address  : 0x0061BBA0
 * Extent   : 0x0061BBA0 .. 0x0061BD44 (420 bytes, 105 instructions)
 * Symbol   : `sub_61BD48`
 * Address  : 0x0061BD48
 * Extent   : 0x0061BD48 .. 0x0061BDC8 (128 bytes, 32 instructions)
 * Callee   : `sub_59E2D0`, at 0x0059E2D0 (disc)
 * Callee   : `sub_59E650`, at 0x0059E650 (disc)
 * Callee   : `sub_59E730`, at 0x0059E730 (disc)
 * Callee   : `sub_5BE580`, at 0x005BE580 (disc)
 * Callee   : `sub_5BEBA8`, at 0x005BEBA8 (disc)
 * Callee   : `sub_61B718`, at 0x0061B718 (disc)
 * Callee   : `sub_61B728`, at 0x0061B728 (disc)
 * Callee   : `sub_61B868`, at 0x0061B868 (disc)
 * Callee   : `sub_6AB530`, at 0x006AB530 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 548 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_61BBA0.c
 *     disc: match: 420 bytes at 0x61BBA0
 *     disc: match: 128 bytes at 0x61BD48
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
 * * `sub_61BBA0`.  It calls `sub_6AB530` and `sub_5BEBA8` and
 *   `sub_61B718`. It tests `r2 != -1`: when it holds, it calls a function
 *   through a pointer, writes two fields and tests again. It calls
 *   `sub_6AB530` and `sub_59E2D0` and `sub_5BE580` and `sub_5BEBA8` and
 *   `sub_59E650` and `sub_59E730` and a function through a pointer.
 * * `sub_61BD48`.  It calls `sub_61BBA0` and passes it two arguments: its
 *   first argument and its second argument. It then calls `sub_6AB530`
 *   and passes it nothing. It writes the 16-byte field at 0x4 of its
 *   first argument into a local of its frame. It then calls `sub_5BEBA8`
 *   and passes it two arguments: the result of the second call and a
 *   local of its frame. It then calls the function whose pointer is the
 *   32-bit field at 0xC of the object pointed to by the pointer at 0x0 of
 *   the object the third call returns, and passes it the result of the
 *   third call.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (both its functions differ).
 * * The language.  The file is in C, though the game's own files are C++
 *   where these functions lie: the same statements in C++ give other
 *   bytes, and no C++ form that gives the disc's is known
 *   (docs/COMPILER.md, the language of the game's files).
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

struct sub_61BBA0_s0;
struct sub_61BBA0_s1;
struct sub_61BBA0_s2;
struct sub_61BBA0_s3;
struct sub_61BBA0_s4;
struct sub_61BD48_s0;
struct sub_61BD48_s1;
struct sub_61BD48_s2;
void sub_61BBA0(struct sub_61BBA0_s4 *p0, unsigned int p1);
void sub_61BD48(struct sub_61BD48_s2 *p0, unsigned int p1);

struct sub_61BBA0_halves {
    unsigned short f_0;
    unsigned short f_2;
};

struct sub_61BBA0_aligned {
    struct sub_61BBA0_halves h;
} __attribute__((aligned(4)));

struct sub_61BBA0_s0 {
    struct sub_61BBA0_s2 *f_0;
};
struct sub_61BBA0_s1 {
    struct sub_61BBA0_s3 *f_0;
};
struct sub_61BBA0_s2 {
    char pad_0[0x20];
    char *f_20;
};
struct sub_61BBA0_s3 {
    char pad_0[0x8];
    char *f_8;
};
struct sub_61BBA0_s4 {
    char *f_0;
    struct sub_61BBA0_aligned f_4;
    unsigned int f_8;
    char pad_c[0x4];
    unsigned int f_10;
};

extern char *sub_59E2D0(int);
extern char *sub_59E650(char *, int, char *);
extern int sub_59E730(int, char *);
extern int sub_5BE580(char *, char *, char *);
extern char *sub_5BEBA8(char *, struct sub_61BBA0_halves);
extern int sub_61B718(char *);
extern float sub_61B728(char *);
extern void sub_61B868(char *, int, float);
extern char *sub_6AB530(void);

void sub_61BBA0(struct sub_61BBA0_s4 *p0, unsigned int p1)
{
    struct sub_61BBA0_halves l0;
    struct sub_61BBA0_halves l1;
    unsigned int v0 = p0->f_8;
    char *r0 = sub_6AB530();
    l1 = p0->f_4.h;
    struct sub_61BBA0_s0 *r1 = sub_5BEBA8(r0, l1);
    int r2 = sub_61B718(r1);
    if (r2 != -1) {
        p0->f_10 = p1;
        struct sub_61BBA0_s2 *v1 = r1->f_0;
        char *v2 = v1->f_20;
        ((void (*)(char *))v2)(r1);
        char *v3 = p0->f_0;
        p0->f_10 = -1;
        if (v3 != 0) {
            float r4 = sub_61B728(r1);
            sub_61B868(v3, (int)r2, r4);
        }
    }
    char *r6 = sub_6AB530();
    char *r7 = sub_59E2D0((int)p1);
    char *q0 = (char *)p0 + 0x4;
    sub_5BE580(r6, q0, r7);
    char *r9 = sub_6AB530();
    l0 = p0->f_4.h;
    struct sub_61BBA0_s1 *r10 = sub_5BEBA8(r9, l0);
    sub_59E650(r10, 0, r7);
    sub_59E730((int)p1, r10);
    struct sub_61BBA0_s3 *v4 = r10->f_0;
    char *v5 = v4->f_8;
    ((void (*)(char *, int, char *))v5)(r10, (int)p1, v0);
}

struct sub_61BD48_aligned {
    struct sub_61BBA0_halves h;
} __attribute__((aligned(4)));

struct sub_61BD48_s0 {
    struct sub_61BD48_s1 *f_0;
};
struct sub_61BD48_s1 {
    char pad_0[0xC];
    char *f_c;
};
struct sub_61BD48_s2 {
    char pad_0[0x4];
    struct sub_61BD48_aligned f_4;
};

extern char *sub_5BEBA8(char *, struct sub_61BBA0_halves);
extern char *sub_6AB530(void);

void sub_61BD48(struct sub_61BD48_s2 *p0, unsigned int p1)
{
    struct sub_61BBA0_halves l0;
    sub_61BBA0((struct sub_61BBA0_s4 *)p0, p1);
    char *r1 = sub_6AB530();
    l0 = p0->f_4.h;
    struct sub_61BD48_s0 *r2 = sub_5BEBA8(r1, l0);
    struct sub_61BD48_s1 *v0 = r2->f_0;
    char *v1 = v0->f_c;
    ((void (*)(char *))v1)(r2);
}
