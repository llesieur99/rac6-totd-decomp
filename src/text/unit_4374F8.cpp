/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_4375F0` calls `sub_4374F8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_4374F8`
 * Address  : 0x004374F8
 * Extent   : 0x004374F8 .. 0x004375F0 (248 bytes, 62 instructions)
 * Symbol   : `sub_4375F0`
 * Address  : 0x004375F0
 * Extent   : 0x004375F0 .. 0x00437710 (288 bytes, 72 instructions)
 * Callee   : `sub_24F5A8`, at 0x0024F5A8 (disc)
 * Callee   : `sub_24FA48`, at 0x0024FA48 (disc)
 * Callee   : `sub_251538`, at 0x00251538 (disc)
 * Callee   : `sub_251708`, at 0x00251708 (disc)
 * Callee   : `sub_252218`, at 0x00252218 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A52A0 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_10723AC0`, at 0x10723AC0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 536 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008A52A0.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_4374F8.cpp
 *     disc: match: 248 bytes at 0x4374F8, and its TOC entries at 0x8A52A0
 *     disc: match: 288 bytes at 0x4375F0, and its TOC entries at 0x8A52A0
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
 * * `sub_4374F8`.  It tests `p1 != -1`: when it holds, it calls
 *   `sub_24FA48` and loops. It returns an `int`.
 * * `sub_4375F0`.  It tests `p0->f_1c != 0`: when it holds, it switches
 *   on a value.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A52A0 on.  The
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
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A parameter `sub_4374F8` hands unchanged to a routine of
 *   the file has the type of the routine's parameter: as an integer, the
 *   compiler would extend it at the call, which the disc does not do.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_4374F8_s0;
struct sub_4374F8_s1;
struct sub_4375F0_s0;
struct sub_4375F0_s1;
struct sub_4375F0_s2;
extern "C" {
int sub_4374F8(void *p0, int p1);
void sub_4375F0(struct sub_4375F0_s2 *p0);
}

struct sub_4374F8_s0 {
    char pad_0[0x14];
    char *f_14;
};
struct sub_4374F8_s1 {
    unsigned int f_0;
};

extern "C" {
extern struct sub_4374F8_s1 g_10723AC0[];
extern int sub_24F5A8(void *);
extern int sub_24FA48(void *);
extern unsigned char sub_251538(void *);
extern char *sub_251708(void *, void *);
extern char *sub_252218(void *);
}

extern "C" int sub_4374F8(void *p0, int p1)
{
    char l0[16];
    int r4;
    if (p1 != -1) {
        int r0 = sub_24FA48(l0);
        while (sub_251538(l0) != 0) {
            struct sub_4374F8_s0 *r2 =
                (struct sub_4374F8_s0 *)(sub_252218(l0));
            char *v0 = r2->f_14;
            char *q0 = v0 + 0x30;
            char *r3 = sub_251708(q0, (void *)((p1 * 0x90) + g_10723AC0->f_0));
            if (r3 == 0) {
                r4 = sub_24F5A8(l0);
            } else {
                return 1;
            }
        }
    }
    return 0;
}

struct sub_4375F0_s0 {
    char pad_0[0x50];
    char *f_50;
};
struct sub_4375F0_s1 {
    char pad_0[0x4C];
    char *f_4c;
};
struct sub_4375F0_s2 {
    struct sub_4375F0_s0 *f_0;
    char pad_4[0x18];
    unsigned char f_1c;
    char pad_1d[0x3];
    unsigned int f_20;
    char pad_24[0x10];
    unsigned int f_34;
    unsigned int f_38;
    char pad_3c[0x1];
    unsigned char f_3d;
};


extern "C" void sub_4375F0(struct sub_4375F0_s2 *p0)
{
    char *x3;
    if (p0->f_1c != 0) {
        switch (p0->f_20) {
        case 0: {
            unsigned char r2 = sub_4374F8(p0, (int)p0->f_34);
            if (r2 != 0) {
                struct sub_4375F0_s1 *v0 = (struct sub_4375F0_s1 *)p0->f_0;
                char *v1 = v0->f_4c;
                x3 = v1;
                ((void (*)(void *, int))x3)(p0, 0);
            }
            break;
        }
        case 1:
            switch (p0->f_3d) {
            case 0: {
                unsigned char r1 = sub_4374F8(p0, (int)p0->f_38);
                if (r1 != 0) {
                    struct sub_4375F0_s0 *v4 = p0->f_0;
                    char *v5 = v4->f_50;
                    x3 = v5;
                    ((void (*)(void *, int))x3)(p0, 0);
                }
                break;
            }
            case 1: {
                unsigned char r0 = sub_4374F8(p0, (int)p0->f_34);
                if (r0 == 0) {
                    struct sub_4375F0_s0 *v2 = p0->f_0;
                    char *v3 = v2->f_50;
                    x3 = v3;
                    ((void (*)(void *, int))x3)(p0, 0);
                }
                break;
            }
            }
            break;
        }
    }
}
