/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_454CF8` calls `sub_4549B0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_4549B0`
 * Address  : 0x004549B0
 * Extent   : 0x004549B0 .. 0x00454A30 (128 bytes, 32 instructions)
 * Symbol   : `sub_454CF8`
 * Address  : 0x00454CF8
 * Extent   : 0x00454CF8 .. 0x00454DA8 (176 bytes, 44 instructions)
 * Callee   : `sub_250918`, at 0x00250918 (disc)
 * Callee   : `sub_2509C8`, at 0x002509C8 (disc)
 * Callee   : `sub_250D48`, at 0x00250D48 (disc)
 * Callee   : `sub_252DC8`, at 0x00252DC8 (disc)
 * Callee   : `sub_454800`, at 0x00454800 (disc)
 * Callee   : `sub_51F9E0`, at 0x0051F9E0 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A5ACC, 0x008A5AD0, 0x008A5AD4, 0x008A5AD8 (disc),
 *            the slots of the four TOC entries the file reads
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 304 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_4549B0.cpp
 *     disc: match: 128 bytes at 0x4549B0, and its TOC entries at 0x8A5ACC,
 *       0x8A5AD0, 0x8A5AD4, 0x8A5AD8
 *     disc: match: 176 bytes at 0x454CF8, and its TOC entries at 0x8A5ACC,
 *       0x8A5AD0, 0x8A5AD4, 0x8A5AD8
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
 * * `sub_4549B0`.  It calls `sub_250D48` and `sub_252DC8` and
 *   `sub_250918` and `sub_51F9E0` and writes two fields.
 * * `sub_454CF8`.  It tests `p0->f_2c == 1`: when it holds, it calls
 *   `sub_454800` and `sub_2509C8` and tests again. It tests
 *   `p0->f_36 != 0`: when it holds, it calls `sub_4549B0`.
 *
 * The TOC
 * -------
 * The functions read four entries of the TOC; they follow each other, but
 * the code first reads them in another order than the disc lays them.
 * The compiler writes a file's entries in the order of their first use,
 * function after function, so another function of the game's file reads
 * one of them first, or the compiler's order of their first use is not
 * the code's.  The gate compiles the file to the compiler's assembly,
 * gives each entry a section of its own and places it at the slot whose
 * entry holds the same value on the disc, and compares the linked entries
 * with the disc's; each one holds the address of what the code names.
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
 *   file without it fails (both its functions differ).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.  The disc lays the
 *   file's TOC entries in another order than the one in which its code
 *   first reads them; what put them in that order - another function of
 *   the game's file, or the compiler's order of their first use - is not
 *   known, and the gate places each at its slot.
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

struct sub_4549B0_s0;
struct sub_4549B0_s1;
struct sub_454CF8_s0;
struct sub_454CF8_s1;
struct sub_454CF8_s2;
struct sub_454CF8_s3;
extern "C" {
void sub_4549B0(struct sub_4549B0_s1 *p0);
void sub_454CF8(struct sub_454CF8_s3 *p0);
}

struct sub_4549B0_s0 {
    char pad_0[0x34];
    float f_34;
};
struct sub_4549B0_s1 {
    char pad_0[0x14];
    struct sub_4549B0_s0 *f_14;
    char pad_18[0xC];
    float f_24;
    float f_28;
};

extern "C" {
extern char g_10731DA0[];
extern float sub_250918(float);
extern float sub_250D48(void *, float, float);
extern float sub_252DC8(float);
extern void sub_51F9E0(unsigned int);
}

extern "C" void sub_4549B0(struct sub_4549B0_s1 *p0)
{
    float v0 = p0->f_24;
    float r0 = sub_250D48(g_10731DA0, 6.2831855f, 1.0f);
    float r1 = sub_252DC8((v0 + r0));
    p0->f_24 = r1;
    float r2 = sub_250918(r1);
    struct sub_4549B0_s0 *v1 = p0->f_14;
    v1->f_34 = ((r2 * 0.2f) + p0->f_28);
    sub_51F9E0((unsigned int)p0->f_14);
}

struct sub_454CF8_s0 {
    unsigned char f_0;
};
struct sub_454CF8_s1 {
    char pad_0[0x6C];
    struct sub_454CF8_s0 *f_6c;
};
struct sub_454CF8_s2 {
    char pad_0[0x54];
    struct sub_454CF8_s1 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_454CF8_s3 {
    char pad_0[0x14];
    struct sub_454CF8_s2 *f_14;
    char pad_18[0x14];
    unsigned int f_2c;
    unsigned int f_30;
    char pad_34[0x2];
    unsigned char f_36;
};

extern "C" {
extern unsigned char sub_2509C8(unsigned int);
extern void sub_454800(void *);
}

extern "C" void sub_454CF8(struct sub_454CF8_s3 *p0)
{
    if (p0->f_2c == 1) {
        sub_454800(p0);
        unsigned char r2 = sub_2509C8(p0->f_30);
        if (r2 == 0) {
            struct sub_454CF8_s2 *v0 = p0->f_14;
            struct sub_454CF8_s1 *v1 = v0->f_54;
            struct sub_454CF8_s0 *v2 = v1->f_6c;
            v0->f_118 = (v0->f_118 | ((unsigned long long)1 << v2->f_0));
            p0->f_2c = (r2 & 0xFF);
        }
    }
    if (p0->f_36 != 0) {
        sub_4549B0((struct sub_4549B0_s1 *)p0);
    }
}
