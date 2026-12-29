/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_57018` calls `sub_57008`;
 * `sub_57038` calls `sub_57008`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_57008`
 * Address  : 0x00057008
 * Extent   : 0x00057008 .. 0x00057018 (16 bytes, 4 instructions)
 * Symbol   : `sub_57018`
 * Address  : 0x00057018
 * Extent   : 0x00057018 .. 0x00057034 (28 bytes, 7 instructions)
 * Symbol   : `sub_57038`
 * Address  : 0x00057038
 * Extent   : 0x00057038 .. 0x000570AC (116 bytes, 29 instructions)
 * Callee   : `sub_13910`, at 0x00013910 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 160 bytes of
 *            the three functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_57008.cpp
 *     disc: match: 16 bytes at 0x57008
 *     disc: match: 28 bytes at 0x57018
 *     disc: match: 116 bytes at 0x57038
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
 * * `sub_57008`.  It writes its second argument into the 32-bit field at
 *   0x24 of the object its first argument points to; it writes 0 into the
 *   32-bit field at 0x28 of the object its first argument points to.
 * * `sub_57018`.  It tests `*(const unsigned int *)(p0 + 0x24) != 2`:
 *   when it holds, it calls `sub_57008`.
 * * `sub_57038`.  It calls `sub_13910` and passes it its first argument.
 *   It then calls `sub_57008` and passes it two arguments: its first
 *   argument and 0. It writes a value computed from the 64-bit field at
 *   0x118 of the object pointed to by the pointer at 0x14 of its first
 *   argument and the 32-bit field at 0x68 of the object pointed to by the
 *   pointer at 0x54 of the object pointed to by the pointer at 0x14 of
 *   its first argument into the 64-bit field at 0x118 of the object
 *   pointed to by the pointer at 0x14 of its first argument.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (one of its three functions differs).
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
 *   file without it fails (one of its three functions differs).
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

struct sub_57038_s0;
struct sub_57038_s1;
struct sub_57038_s2;
extern "C" {
void sub_57008(char *object, unsigned int value);
void sub_57018(char *p0);
void sub_57038(struct sub_57038_s2 *p0);
}

extern "C" void sub_57008(char *object, unsigned int value)
{
    *(unsigned int *)((char *)(char *)object + 0x24) = value;
    *(unsigned int *)((char *)(char *)object + 0x28) = 0;
}

extern "C" void sub_57018(char *p0)
{
    if (*(const unsigned int *)(p0 + 0x24) != 2) {
        sub_57008(p0, 2);
    }
}

struct sub_57038_s0 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_57038_s1 {
    char pad_0[0x54];
    struct sub_57038_s0 *f_54;
    char pad_58[0xC0];
    unsigned long long f_118;
};
struct sub_57038_s2 {
    char pad_0[0x14];
    struct sub_57038_s1 *f_14;
};

extern "C" {
extern void sub_13910(void *);
}

extern "C" void sub_57038(struct sub_57038_s2 *p0)
{
    sub_13910(p0);
    sub_57008((char *)p0, 0);
    struct sub_57038_s1 *v0 = p0->f_14;
    struct sub_57038_s0 *v1 = v0->f_54;
    v0->f_118 =
        (v0->f_118
                & (~((unsigned long long)(((unsigned long long)1 << v1->f_68)
                        - 1) << 1)));
}
