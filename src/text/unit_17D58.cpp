/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_17EB8` calls `sub_17D58`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_17D58`
 * Address  : 0x00017D58
 * Extent   : 0x00017D58 .. 0x00017D80 (40 bytes, 10 instructions)
 * Symbol   : `sub_17EB8`
 * Address  : 0x00017EB8
 * Extent   : 0x00017EB8 .. 0x00017FE8 (304 bytes, 76 instructions)
 * Callee   : `sub_14A48`, at 0x00014A48 (disc)
 * Callee   : `sub_D0430`, at 0x000D0430 (disc)
 * Callee   : `sub_D0AE0`, at 0x000D0AE0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008880A0, 0x008880A4, 0x008880A8, 0x008880AC (disc),
 *            the slots of the four TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 344 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_17D58.cpp
 *     disc: match: 40 bytes at 0x17D58, and its TOC entries at 0x8880A0,
 *       0x8880A4, 0x8880A8, 0x8880AC
 *     disc: match: 304 bytes at 0x17EB8, and its TOC entries at 0x8880A0,
 *       0x8880A4, 0x8880A8, 0x8880AC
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
 * * `sub_17D58`.  It reads the pointer at 0x10 of the object its first
 *   argument points to, takes the entry 0xAC bytes into what it points
 *   to, and returns the pointer at 0x0 of that entry when the 32-bit
 *   field at 0x8 of the entry is 1142; otherwise it returns 0.
 * * `sub_17EB8`.  It calls `sub_17D58` and a function through a pointer
 *   and `sub_D0AE0` and `sub_14A48` and `sub_D0430` and writes eleven
 *   fields.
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
 *   file without it fails (one of its two functions differs).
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

struct sub_17EB8_s0;
struct sub_17EB8_s1;
struct sub_17EB8_s2;
struct sub_17EB8_s3;
struct sub_17EB8_s4;
struct sub_17EB8_s5;
struct sub_17EB8_s6;
struct sub_17EB8_s7;
struct sub_17EB8_s8;
struct sub_17EB8_s9;
extern "C" {
void *sub_17D58(const char *object);
void sub_17EB8(struct sub_17EB8_s9 *p0);
}

extern "C" void *sub_17D58(const char *object)
{
    const char *entry = *(const char *const *)(object + 0x10) + 0xAC;

    if (*(const int *)(entry + 0x8) == 1142)
        return *(void *const *)entry;
    return 0;
}

struct sub_17EB8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_17EB8_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_17EB8_s1 {
    char pad_0[0x1C];
    unsigned int f_1c;
    char pad_20[0x20];
    unsigned int f_40;
    char pad_44[0xC];
    struct sub_17EB8_vec4 f_50;
    char pad_60[0x4];
    float f_64;
    float f_68;
    char pad_6c[0x4];
    unsigned char f_70;
    unsigned char f_71;
};
struct sub_17EB8_s2 {
    unsigned int f_0;
    unsigned int f_4;
};
struct sub_17EB8_s3 {
    char pad_0[0x5C];
    char *f_5c;
};
struct sub_17EB8_s4 {
    struct sub_17EB8_s3 *f_0;
};
struct sub_17EB8_s5 {
    char pad_0[0x388];
    char *f_388;
};
struct sub_17EB8_s6 {
    char pad_0[0x388];
    unsigned int f_388;
};
struct sub_17EB8_s7 {
    char pad_0[0xF8];
    unsigned int f_f8;
};
struct sub_17EB8_s8 {
    char pad_0[0x10];
    struct sub_17EB8_vec4 f_10;
};
struct sub_17EB8_s9 {
    char pad_0[0x4];
    struct sub_17EB8_s8 *f_4;
    char pad_8[0x8];
    struct sub_17EB8_s6 *f_10;
};

extern "C" {
extern unsigned int sub_14A48(unsigned int, unsigned int);
extern void sub_D0430(void *);
extern void sub_D0AE0(void *, unsigned int, float, float, float);
}

extern "C" void sub_17EB8(struct sub_17EB8_s9 *p0)
{
    struct sub_17EB8_s2 *r0 = (struct sub_17EB8_s2 *)(sub_17D58((char *)p0));
    struct sub_17EB8_s4 *v0 = (struct sub_17EB8_s4 *)p0->f_10;
    struct sub_17EB8_s3 *v1 = v0->f_0;
    struct sub_17EB8_s1 *q0 = (struct sub_17EB8_s1 *)((char *)p0 + 0x20);
    unsigned long long w_q0 = (unsigned int)q0;
    char *v2 = v1->f_5c;
    float r1 = ((float (*)(void *, unsigned int))v2)(v0, r0->f_0);
    struct sub_17EB8_s5 *v3 = (struct sub_17EB8_s5 *)p0->f_10;
    char *v4 = v3->f_388;
    struct sub_17EB8_s0 *q1 = (struct sub_17EB8_s0 *)(v4 + 0x1C4);
    q1->f_8 = r1;
    q1->f_0 = (r1 + r1);
    q1->f_4 = (r1 + r1);
    struct sub_17EB8_s6 *v5 = p0->f_10;
    sub_D0AE0((struct sub_17EB8_s1 *)(unsigned int)w_q0,
              v5->f_388,
              0.0f,
              1.0f,
              0.05f);
    unsigned int r3 = sub_14A48((unsigned int)p0->f_10, r0->f_0);
    q0->f_68 = r1;
    q0->f_1c = r3;
    q0->f_40 = r0->f_4;
    q0->f_71 = 0;
    struct sub_17EB8_s8 *v6 = p0->f_4;
    q0->f_50 = v6->f_10;
    q0->f_70 = 1;
    q0->f_64 = 0.1f;
    sub_D0430((struct sub_17EB8_s1 *)(unsigned int)w_q0);
    struct sub_17EB8_s7 *v7 = (struct sub_17EB8_s7 *)p0->f_10;
    v7->f_f8 = (v7->f_f8 & 0xFFFFFFF9);
}
