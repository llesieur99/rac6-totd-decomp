/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Eleven functions of one source file: `sub_278638` calls `sub_278608`;
 * `sub_278688` calls `sub_278608`; `sub_2786E8` calls `sub_278608`;
 * `sub_278738` calls `sub_278608`; `sub_278778` calls `sub_278608`;
 * `sub_2787B8` calls `sub_278608`; `sub_2787F8` calls `sub_278608`;
 * `sub_278838` calls `sub_278608`; `sub_27AED0` calls `sub_278608`;
 * `sub_27AF30` calls `sub_278608`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_278608`
 * Address  : 0x00278608
 * Extent   : 0x00278608 .. 0x00278634 (44 bytes, 11 instructions)
 * Symbol   : `sub_278638`
 * Address  : 0x00278638
 * Extent   : 0x00278638 .. 0x00278688 (80 bytes, 20 instructions)
 * Symbol   : `sub_278688`
 * Address  : 0x00278688
 * Extent   : 0x00278688 .. 0x002786E8 (96 bytes, 24 instructions)
 * Symbol   : `sub_2786E8`
 * Address  : 0x002786E8
 * Extent   : 0x002786E8 .. 0x00278734 (76 bytes, 19 instructions)
 * Symbol   : `sub_278738`
 * Address  : 0x00278738
 * Extent   : 0x00278738 .. 0x00278778 (64 bytes, 16 instructions)
 * Symbol   : `sub_278778`
 * Address  : 0x00278778
 * Extent   : 0x00278778 .. 0x002787B8 (64 bytes, 16 instructions)
 * Symbol   : `sub_2787B8`
 * Address  : 0x002787B8
 * Extent   : 0x002787B8 .. 0x002787F8 (64 bytes, 16 instructions)
 * Symbol   : `sub_2787F8`
 * Address  : 0x002787F8
 * Extent   : 0x002787F8 .. 0x00278838 (64 bytes, 16 instructions)
 * Symbol   : `sub_278838`
 * Address  : 0x00278838
 * Extent   : 0x00278838 .. 0x00278878 (64 bytes, 16 instructions)
 * Symbol   : `sub_27AED0`
 * Address  : 0x0027AED0
 * Extent   : 0x0027AED0 .. 0x0027AF2C (92 bytes, 23 instructions)
 * Symbol   : `sub_27AF30`
 * Address  : 0x0027AF30
 * Extent   : 0x0027AF30 .. 0x0027AF8C (92 bytes, 23 instructions)
 * Callee   : `sub_24F9C8`, at 0x0024F9C8 (disc)
 * Callee   : `sub_3CFAB0`, at 0x003CFAB0 (disc)
 * Callee   : `sub_3CFAD0`, at 0x003CFAD0 (disc)
 * Callee   : `sub_3D0A30`, at 0x003D0A30 (disc)
 * Callee   : `sub_3D0B68`, at 0x003D0B68 (disc)
 * Callee   : `sub_3D0CA0`, at 0x003D0CA0 (disc)
 * Callee   : `sub_3D0F30`, at 0x003D0F30 (disc)
 * Callee   : `sub_3D1390`, at 0x003D1390 (disc)
 * Callee   : `sub_3D1398`, at 0x003D1398 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 800 bytes of
 *            the eleven functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_278608.cpp
 *     disc: match: 44 bytes at 0x278608
 *     disc: match: 80 bytes at 0x278638
 *     disc: match: 96 bytes at 0x278688
 *     disc: match: 76 bytes at 0x2786E8
 *     disc: match: 64 bytes at 0x278738
 *     disc: match: 64 bytes at 0x278778
 *     disc: match: 64 bytes at 0x2787B8
 *     disc: match: 64 bytes at 0x2787F8
 *     disc: match: 64 bytes at 0x278838
 *     disc: match: 92 bytes at 0x27AED0
 *     disc: match: 92 bytes at 0x27AF30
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
 * * `sub_278608`.  It calls `sub_24F9C8` and passes it the 32-bit field
 *   at 0x0 of its first argument. It returns the result of the first
 *   call.
 * * `sub_278638`.  It calls `sub_278608`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_3CFAD0`.
 * * `sub_278688`.  It calls `sub_278608`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_3CFAB0`.
 * * `sub_2786E8`.  It calls `sub_278608`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_3D0CA0` and returns `(unsigned char)r1`;
 *   otherwise it returns `0`. It returns an `int`.
 * * `sub_278738`.  It calls `sub_278608`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_3D1398`.
 * * `sub_278778`.  It calls `sub_278608`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_3D0A30`.
 * * `sub_2787B8`.  It calls `sub_278608`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_3D0B68`.
 * * `sub_2787F8`.  It calls `sub_278608`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_3D0F30`.
 * * `sub_278838`.  It calls `sub_278608`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_3D1390`.
 * * `sub_27AED0`.  It calls `sub_278608`. It tests `r0 != 0`: when it
 *   holds, it calls a function through a pointer.
 * * `sub_27AF30`.  It calls `sub_278608`. It tests `r0 != 0`: when it
 *   holds, it calls a function through a pointer.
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

struct sub_27AED0_s0;
struct sub_27AED0_s1;
struct sub_27AED0_s2;
extern "C" {
extern char *sub_24F9C8(unsigned int);
extern void sub_3CFAD0(unsigned int, float);
extern void sub_3CFAB0(unsigned int, float, float);
extern unsigned char sub_3D0CA0(unsigned int);
extern void sub_3D1398(unsigned int);
extern void sub_3D0A30(unsigned int);
extern void sub_3D0B68(unsigned int);
extern void sub_3D0F30(unsigned int);
extern void sub_3D1390(unsigned int);
char *sub_278608(unsigned int *p0);
void sub_278638(unsigned int p0, float f0);
void sub_278688(unsigned int p0, float f0, float f1);
int sub_2786E8(unsigned int p0);
void sub_278738(unsigned int p0);
void sub_278778(unsigned int p0);
void sub_2787B8(unsigned int p0);
void sub_2787F8(unsigned int p0);
void sub_278838(unsigned int p0);
void sub_27AED0(unsigned int p0);
void sub_27AF30(unsigned int p0);
}

extern "C" char *sub_278608(unsigned int *p0)
{
    char *r0 = sub_24F9C8(*(const unsigned int *)p0);
    return r0;
}

extern "C" void sub_278638(unsigned int p0, float f0)
{
    char *r0 = sub_278608(&p0);
    if (r0 != 0) {
        sub_3CFAD0(*(const unsigned int *)(r0 + 0x40), f0);
    }
}

extern "C" void sub_278688(unsigned int p0, float f0, float f1)
{
    char *r0 = sub_278608(&p0);
    if (r0 != 0) {
        sub_3CFAB0(*(const unsigned int *)(r0 + 0x40), f0, f1);
    }
}

extern "C" int sub_2786E8(unsigned int p0)
{
    char *r0 = sub_278608(&p0);
    if (r0 != 0) {
        unsigned char r1 = sub_3D0CA0(*(const unsigned int *)(r0 + 0x40));
        return (unsigned char)r1;
    } else {
        return 0;
    }
}

extern "C" void sub_278738(unsigned int p0)
{
    char *r0 = sub_278608(&p0);
    if (r0 != 0) {
        sub_3D1398(*(const unsigned int *)(r0 + 0x40));
    }
}

extern "C" void sub_278778(unsigned int p0)
{
    char *r0 = sub_278608(&p0);
    if (r0 != 0) {
        sub_3D0A30(*(const unsigned int *)(r0 + 0x40));
    }
}

extern "C" void sub_2787B8(unsigned int p0)
{
    char *r0 = sub_278608(&p0);
    if (r0 != 0) {
        sub_3D0B68(*(const unsigned int *)(r0 + 0x40));
    }
}

extern "C" void sub_2787F8(unsigned int p0)
{
    char *r0 = sub_278608(&p0);
    if (r0 != 0) {
        sub_3D0F30(*(const unsigned int *)(r0 + 0x40));
    }
}

extern "C" void sub_278838(unsigned int p0)
{
    char *r0 = sub_278608(&p0);
    if (r0 != 0) {
        sub_3D1390(*(const unsigned int *)(r0 + 0x40));
    }
}

struct sub_27AED0_s0 {
    char pad_0[0x40];
    struct sub_27AED0_s2 *f_40;
};
struct sub_27AED0_s1 {
    char pad_0[0x30];
    char *f_30;
};
struct sub_27AED0_s2 {
    struct sub_27AED0_s1 *f_0;
};


extern "C" void sub_27AED0(unsigned int p0)
{
    struct sub_27AED0_s0 *r0 = (struct sub_27AED0_s0 *)(sub_278608(&p0));
    if (r0 != 0) {
        struct sub_27AED0_s2 *v0 = r0->f_40;
        struct sub_27AED0_s1 *v1 = v0->f_0;
        char *v2 = v1->f_30;
        ((void (*)(void *))v2)(v0);
    }
}

extern "C" void sub_27AF30(unsigned int p0)
{
    char *r0 = sub_278608(&p0);
    if (r0 != 0) {
        char *v0 = *(char *const *)(r0 + 0x40);
        char *v1 = *(char *const *)v0;
        char *v2 = *(char *const *)(v1 + 0x2C);
        ((void (*)(void *))v2)(v0);
    }
}
