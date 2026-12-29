/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_105F10` calls `sub_105BC8`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_105BC8`
 * Address  : 0x00105BC8
 * Extent   : 0x00105BC8 .. 0x00105BD0 (8 bytes, 2 instructions)
 * Symbol   : `sub_105F10`
 * Address  : 0x00105F10
 * Extent   : 0x00105F10 .. 0x00105FB8 (168 bytes, 42 instructions)
 * Callee   : `sub_122E0`, at 0x000122E0 (disc)
 * Callee   : `sub_13750`, at 0x00013750 (disc)
 * Callee   : `sub_184340`, at 0x00184340 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00891298 (disc), the first of the TOC entries the file
 *            reads
 * Global   : `g_101D3B7C`, at 0x101D3B7C (disc)
 * Global   : `g_101F5048`, at 0x101F5048 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-unit-at-a-time -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 176 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x00891298.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_105BC8.c
 *     disc: match: 8 bytes at 0x105BC8, and its TOC entries at 0x891298
 *     disc: match: 168 bytes at 0x105F10, and its TOC entries at 0x891298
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
 * * `sub_105BC8`.  It returns the 32-bit value at offset 0x10 of the
 *   object, zero-extended.
 * * `sub_105F10`.  It calls `sub_105BC8` and `sub_184340` and
 *   `sub_13750`. It tests a condition: when it holds, it writes one field
 *   and tests again.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x00891298 on.  The
 * compiler writes the entries of a file in the order of their first use,
 * and the link lays them one after the other from the slot; the disc's
 * entries follow each other the same way, and each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (one of its two functions differs).
 * * The language.  The file is in C, though the game's own files are C++
 *   where these functions lie: the same statements in C++ give other
 *   bytes, and no C++ form that gives the disc's is known
 *   (docs/COMPILER.md, the language of the game's files).
 * * The functions one after the other.  `-fno-unit-at-a-time` is the
 *   file's: the compiler then compiles each function of the file in turn
 *   and does not use what it learns of a routine's code; the same file
 *   without it fails (one of its two functions differs): there the
 *   compiler knows that a routine only reads memory, and its caller reads
 *   before the call what the disc reads after it.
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

struct sub_105F10_s0;
struct sub_105F10_s1;
struct sub_105F10_s2;
unsigned int sub_105BC8(const char *object);
void sub_105F10(struct sub_105F10_s2 *p0);

unsigned int sub_105BC8(const char *object)
{
    return *(const unsigned int *)(object + 0x10);
}

struct sub_105F10_s0 {
    char *f_0;
};
struct sub_105F10_s1 {
    char pad_0[0x124];
    float f_124;
};
struct sub_105F10_s2 {
    char pad_0[0x10];
    struct sub_105F10_s1 *f_10;
    char pad_14[0x9C];
    float f_b0;
};

extern struct sub_105F10_s0 g_101D3B7C[];
extern char g_101F5048[];
extern void sub_122E0(char *, int, float);
extern int sub_13750(void);
extern void sub_184340(void);

void sub_105F10(struct sub_105F10_s2 *p0)
{
    sub_105BC8((const char *)p0);
    sub_184340();
    int r2 = sub_13750();
    if (r2 == 7 && (p0->f_10)->f_124 <= 0.0f && p0->f_b0 <= 0.0f) {
        char *v0 = g_101D3B7C->f_0;
        g_101D3B7C->f_0 = (v0 + 0x1);
        if ((v0 + 0x1) > 4) {
            sub_122E0(g_101F5048, 0xE, p0->f_b0);
        }
    }
}
