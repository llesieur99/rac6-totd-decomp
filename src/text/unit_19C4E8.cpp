/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_19C5C0` calls `sub_19C4E8`;
 * `sub_19C9C8` calls `sub_19C4E8`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_19C4E8`
 * Address  : 0x0019C4E8
 * Extent   : 0x0019C4E8 .. 0x0019C5C0 (216 bytes, 54 instructions)
 * Symbol   : `sub_19C5C0`
 * Address  : 0x0019C5C0
 * Extent   : 0x0019C5C0 .. 0x0019C610 (80 bytes, 20 instructions)
 * Symbol   : `sub_19C9C8`
 * Address  : 0x0019C9C8
 * Extent   : 0x0019C9C8 .. 0x0019CA10 (72 bytes, 18 instructions)
 * Callee   : `sub_11B40`, at 0x00011B40 (disc)
 * Callee   : `sub_134C0`, at 0x000134C0 (disc)
 * Callee   : `sub_13AE0`, at 0x00013AE0 (disc)
 * Callee   : `sub_684A0`, at 0x000684A0 (disc)
 * Callee   : `sub_1E8480`, at 0x001E8480 (disc)
 * Callee   : `sub_1E8C10`, at 0x001E8C10 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00893F24 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 368 bytes of
 *            the three functions are reproduced at their addresses, and
 *            the linked TOC entries hold what the disc's hold from
 *            0x00893F24.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_19C4E8.cpp
 *     disc: match: 216 bytes at 0x19C4E8, and its TOC entries at 0x893F24
 *     disc: match: 80 bytes at 0x19C5C0, and its TOC entries at 0x893F24
 *     disc: match: 72 bytes at 0x19C9C8, and its TOC entries at 0x893F24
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
 * * `sub_19C4E8`.  It tests `v1 >= (v0 & 0xFFFF)`: when it holds, it
 *   tests again.
 * * `sub_19C5C0`.  It calls `sub_19C4E8` and `sub_11B40` and writes one
 *   field.
 * * `sub_19C9C8`.  It calls `sub_19C4E8` and `sub_13AE0` and writes one
 *   field.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x00893F24 on.  The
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

struct sub_19C4E8_s0;
struct sub_19C4E8_s1;
struct sub_19C5C0_s0;
struct sub_19C9C8_s0;
extern "C" {
void sub_19C4E8(struct sub_19C4E8_s1 *p0);
void sub_19C5C0(struct sub_19C5C0_s0 *p0);
void sub_19C9C8(struct sub_19C9C8_s0 *p0);
}

struct sub_19C4E8_s0 {
    unsigned int f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
struct sub_19C4E8_s1 {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0xE18];
    unsigned int f_e30;
};

extern "C" {
extern struct sub_19C4E8_s0 g_1064FC80[];
extern char *sub_134C0(void *);
extern void sub_684A0(void *);
extern void sub_1E8480(void *);
extern void sub_1E8C10(void *, unsigned int);
}

extern "C" void sub_19C4E8(struct sub_19C4E8_s1 *p0)
{
    unsigned int v0 = p0->f_e30;
    unsigned int v1 = g_1064FC80->f_10;
    if (v1 >= (v0 & 0xFFFF)) {
        unsigned int v2 = g_1064FC80->f_0;
        unsigned int v3 =
            *(const unsigned int *)((((v0 & 0xFFFF) * 0x180) + v2) + 0x64);
        if (((((v0 & 0xFFFF) * 0x180) + v2)
                & (~((int)((v3 - v0) | (v0 - v3)) >> 0x1F))) != 0) {
            char *v4 =
                *(char *const *)(((((v0 & 0xFFFF) * 0x180) + v2)
                        & (~((int)((v3 - v0) | (v0 - v3)) >> 0x1F))) + 0x40);
            if (v4 != 0) {
                char *r0 = sub_134C0(v4);
                sub_684A0(r0);
            }
            unsigned int v5 = p0->f_14;
            sub_1E8C10((void *)((((v0 & 0xFFFF) * 0x180) + v2)
                    & (~((int)((v3 - v0) | (v0 - v3)) >> 0x1F))), v5);
            char *q0 = v4 + 0x1FC0;
            sub_1E8480(q0);
            p0->f_e30 = 0;
        }
    }
}

struct sub_19C5C0_s0 {
    char pad_0[0xA3C];
    unsigned int f_a3c;
};

extern "C" {
extern void sub_11B40(void *);
}

extern "C" void sub_19C5C0(struct sub_19C5C0_s0 *p0)
{
    sub_19C4E8((struct sub_19C4E8_s1 *)p0);
    sub_11B40(p0);
    p0->f_a3c = 0;
}

struct sub_19C9C8_s0 {
    char pad_0[0xA3C];
    unsigned int f_a3c;
};

extern "C" {
extern void sub_13AE0(void *);
}

extern "C" void sub_19C9C8(struct sub_19C9C8_s0 *p0)
{
    p0->f_a3c = 0;
    sub_19C4E8((struct sub_19C4E8_s1 *)p0);
    sub_13AE0(p0);
}
