/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_14CEC0` calls `sub_14C498`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_14C498`
 * Address  : 0x0014C498
 * Extent   : 0x0014C498 .. 0x0014C530 (152 bytes, 38 instructions)
 * Symbol   : `sub_14CEC0`
 * Address  : 0x0014CEC0
 * Extent   : 0x0014CEC0 .. 0x0014CF30 (112 bytes, 28 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11840`, at 0x00011840 (disc)
 * Callee   : `sub_119A0`, at 0x000119A0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00892634, 0x00892638 (disc),
 *            the slots of the two TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 264 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_14C498.cpp
 *     disc: match: 152 bytes at 0x14C498, and its TOC entries at 0x892634,
 *       0x892638
 *     disc: match: 112 bytes at 0x14CEC0, and its TOC entries at 0x892634,
 *       0x892638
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
 * * `sub_14C498`.  It calls `sub_11840` and `sub_119A0`. It tests
 *   `r1 != 0x22`: when it holds, it calls `sub_11230`.
 * * `sub_14CEC0`.  It calls a function through a pointer and `sub_14C498`
 *   and writes two fields.
 *
 * The TOC
 * -------
 * The functions read two entries of the TOC; they follow each other, but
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

struct sub_14C498_s0;
struct sub_14C498_s1;
struct sub_14C498_s2;
struct sub_14C498_s3;
struct sub_14CEC0_s0;
struct sub_14CEC0_s1;
struct sub_14CEC0_s2;
struct sub_14CEC0_s3;
struct sub_14CEC0_s4;
extern "C" {
void sub_14C498(struct sub_14C498_s3 *p0);
void sub_14CEC0(struct sub_14CEC0_s4 *p0);
}

struct sub_14C498_s0 {
    char pad_0[0x40];
    unsigned int f_40;
};
struct sub_14C498_s1 {
    char pad_0[0x54];
    struct sub_14C498_s0 *f_54;
};
struct sub_14C498_s2 {
    char pad_0[0x14];
    struct sub_14C498_s1 *f_14;
};
struct sub_14C498_s3 {
    char pad_0[0x20];
    struct sub_14C498_s2 *f_20;
};

extern "C" {
extern void sub_11230(void *, void *, float, float, float);
extern int sub_11840(void *, int, int);
extern int sub_119A0(void *);
}

extern "C" void sub_14C498(struct sub_14C498_s3 *p0)
{
    int r0 = sub_11840((p0->f_20)->f_14, 0x22, 0);
    int r1 = sub_119A0((p0->f_20)->f_14);
    if (r1 != 0x22) {
        sub_11230((p0->f_20)->f_14,
                  (void *)((r0 << 5) + (((p0->f_20)->f_14)->f_54)->f_40),
                  0.0f,
                  0.0f,
                  0.3f);
    }
}

struct sub_14CEC0_s0 {
    char pad_0[0x4C];
    char *f_4c;
};
struct sub_14CEC0_s1 {
    char pad_0[0x5B4];
    unsigned int f_5b4;
};
struct sub_14CEC0_s2 {
    char pad_0[0xB4];
    unsigned int f_b4;
};
struct sub_14CEC0_s3 {
    struct sub_14CEC0_s0 *f_0;
};
struct sub_14CEC0_s4 {
    char pad_0[0x10];
    struct sub_14CEC0_s2 *f_10;
    char pad_14[0xC];
    struct sub_14CEC0_s3 *f_20;
    char pad_24[0x24];
    unsigned short f_48;
};


extern "C" void sub_14CEC0(struct sub_14CEC0_s4 *p0)
{
    struct sub_14CEC0_s1 *v0 = (struct sub_14CEC0_s1 *)p0->f_10;
    v0->f_5b4 = p0->f_48;
    struct sub_14CEC0_s2 *v1 = p0->f_10;
    v1->f_b4 = (v1->f_b4 | 0x12);
    struct sub_14CEC0_s3 *v2 = p0->f_20;
    struct sub_14CEC0_s0 *v3 = v2->f_0;
    char *v4 = v3->f_4c;
    ((void (*)(void *))v4)(v2);
    sub_14C498((struct sub_14C498_s3 *)p0);
}
