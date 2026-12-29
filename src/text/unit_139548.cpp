/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_139768` calls `sub_139548`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_139548`
 * Address  : 0x00139548
 * Extent   : 0x00139548 .. 0x001395FC (180 bytes, 45 instructions)
 * Symbol   : `sub_139768`
 * Address  : 0x00139768
 * Extent   : 0x00139768 .. 0x001398A8 (320 bytes, 80 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_13310`, at 0x00013310 (disc)
 * Callee   : `sub_DBE10`, at 0x000DBE10 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x0089219C, 0x008921A8, 0x008921AC, 0x008921B0,
 *            0x008921C8 (disc),
 *            the slots of the five TOC entries the file reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 500 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_139548.cpp
 *     disc: match: 180 bytes at 0x139548, and its TOC entries at 0x89219C,
 *       0x8921A8, 0x8921AC, 0x8921B0, 0x8921C8
 *     disc: match: 320 bytes at 0x139768, and its TOC entries at 0x89219C,
 *       0x8921A8, 0x8921AC, 0x8921B0, 0x8921C8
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
 * * `sub_139548`.  It calls `sub_13310`. It tests a condition: when it
 *   holds, it returns `1`; otherwise it returns `0`. It returns an `int`.
 * * `sub_139768`.  It writes one field. It tests `v0 != 0`: when it
 *   holds, it calls `sub_139548`, writes one field and tests again;
 *   otherwise it calls `sub_DBE10` and `sub_11330` and tests again.
 *
 * The TOC
 * -------
 * The functions read five entries of the TOC; they do not follow each
 * other.  The compiler writes a file's entries in the order of their
 * first use, function after function, so other functions of the game's
 * file read the entries between them first.  The gate compiles the file
 * to the compiler's assembly, gives each entry a section of its own and
 * places it at the slot whose entry holds the same value on the disc, and
 * compares the linked entries with the disc's; each one holds the address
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
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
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

struct sub_139548_s0;
struct sub_139548_s1;
struct sub_139548_s2;
struct sub_139768_s0;
struct sub_139768_s1;
struct sub_139768_s2;
struct sub_139768_s3;
struct sub_139768_s4;
struct sub_139768_s5;
extern "C" {
int sub_139548(struct sub_139548_s2 *p0);
void sub_139768(struct sub_139768_s5 *p0);
}

struct sub_139548_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_139548_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_139548_s1 {
    char pad_0[0x14];
    char *f_14;
};
struct sub_139548_s2 {
    char pad_0[0x10];
    struct sub_139548_s1 *f_10;
};

extern "C" {
extern struct sub_139548_vec4 sub_13310(void *);
}

extern "C" int sub_139548(struct sub_139548_s2 *p0)
{
    char *q0 = (char *)p0->f_10 + 0x258;
    struct sub_139548_vec4 r0 = sub_13310(q0);
    struct sub_139548_s0 *q1 =
        (struct sub_139548_s0 *)((p0->f_10)->f_14 + 0x30);
    if ((((r0.z - q1->f_8) * (r0.z - q1->f_8))
            + (((r0.x - q1->f_0) * (r0.x - q1->f_0))
                    + ((r0.y - q1->f_4) * (r0.y - q1->f_4)))) < 70.0f) {
        return 1;
    } else {
        return 0;
    }
}

struct sub_139768_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_139768_s1 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_139768_s2 {
    char pad_0[0x40];
    char *f_40;
};
struct sub_139768_s3 {
    char pad_0[0x54];
    struct sub_139768_s2 *f_54;
};
struct sub_139768_s4 {
    char pad_0[0x14];
    struct sub_139768_s3 *f_14;
};
struct sub_139768_s5 {
    char pad_0[0x10];
    struct sub_139768_s4 *f_10;
    char pad_14[0x21];
    unsigned char f_35;
};

extern "C" {
extern struct sub_139768_s1 g_10731D00[];
extern void sub_11230(void *, void *, float, float, float);
extern unsigned char sub_11330(void *);
extern void sub_DBE10(void *);
}

extern "C" void sub_139768(struct sub_139768_s5 *p0)
{
    struct sub_139768_s0 *q0 = (struct sub_139768_s0 *)((char *)p0 + 0x24);
    unsigned char v0 = q0->f_8;
    q0->f_8 = 0;
    if (v0 != 0) {
        p0->f_35 = 1;
        unsigned char r0 = sub_139548((struct sub_139548_s2 *)p0);
        if (r0 != 0) {
            struct sub_139768_s4 *v1 = p0->f_10;
            struct sub_139768_s3 *v2 = v1->f_14;
            struct sub_139768_s2 *v3 = v2->f_54;
            char *v4 = v3->f_40;
            char *q1 = v4 + 0x120;
            sub_11230(v2, q1, 0.0f, 1.0f, 0.1f);
        } else {
            struct sub_139768_s4 *v5 = p0->f_10;
            struct sub_139768_s3 *v6 = v5->f_14;
            struct sub_139768_s2 *v7 = v6->f_54;
            char *v8 = v7->f_40;
            char *q2 = v8 + 0x140;
            sub_11230(v6, q2, 0.0f, 1.0f, 0.1f);
        }
    } else {
        sub_DBE10(p0);
        struct sub_139768_s4 *v9 = p0->f_10;
        struct sub_139768_s3 *v10 = v9->f_14;
        unsigned char r4 = sub_11330(v10);
        if (r4 != 0) {
            q0->f_0 = 3;
            q0->f_8 = 1;
            float v11 = g_10731D00->f_b4;
            q0->f_4 = v11;
        }
    }
}
