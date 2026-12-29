/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_1F5650` calls `sub_1F55C0`;
 * `sub_1F5690` calls `sub_1F5650`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_1F55C0`
 * Address  : 0x001F55C0
 * Extent   : 0x001F55C0 .. 0x001F5650 (144 bytes, 36 instructions)
 * Symbol   : `sub_1F5650`
 * Address  : 0x001F5650
 * Extent   : 0x001F5650 .. 0x001F568C (60 bytes, 15 instructions)
 * Symbol   : `sub_1F5690`
 * Address  : 0x001F5690
 * Extent   : 0x001F5690 .. 0x001F56B8 (40 bytes, 10 instructions)
 * Callee   : `sub_104A0`, at 0x000104A0 (disc)
 * Callee   : `sub_11520`, at 0x00011520 (disc)
 * Callee   : `sub_12630`, at 0x00012630 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 244 bytes of
 *            the three functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_1F55C0.cpp
 *     disc: match: 144 bytes at 0x1F55C0
 *     disc: match: 60 bytes at 0x1F5650
 *     disc: match: 40 bytes at 0x1F5690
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
 * * `sub_1F55C0`.  It tests `p0->f_164 == 0`: when it holds, it calls
 *   `sub_11520` and tests again. It returns a `char *`.
 * * `sub_1F5650`.  It calls `sub_1F55C0` and passes it two arguments: its
 *   first argument and its second argument. It returns a value computed
 *   from the result of the first call.
 * * `sub_1F5690`.  It calls `sub_1F5650` and passes it two arguments: its
 *   first argument and its second argument. It returns a value computed
 *   from the result of the first call.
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
 *   and uses.  A parameter `sub_1F5650` and `sub_1F5690` hands unchanged
 *   to a routine of the file has the type of the routine's parameter: as
 *   an integer, the compiler would extend it at the call, which the disc
 *   does not do.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_1F55C0_s0;
struct sub_1F55C0_s1;
extern "C" {
char *sub_1F55C0(struct sub_1F55C0_s1 *p0, char *p1);
int sub_1F5650(struct sub_1F55C0_s1 *p0, char *p1);
unsigned char sub_1F5690(struct sub_1F55C0_s1 *p0, char *p1);
}

struct sub_1F55C0_s0 {
    char pad_0[0x2C];
    unsigned int f_2c;
    unsigned int f_30;
};
struct sub_1F55C0_s1 {
    char pad_0[0x164];
    unsigned char f_164;
};

extern "C" {
extern unsigned char sub_104A0(unsigned int);
extern char *sub_11520(void *);
extern char *sub_12630(void *, int);
}

extern "C" char *sub_1F55C0(struct sub_1F55C0_s1 *p0, char *p1)
{
    int z = 0;
    char *q0 = p1 + 0x1E00;
    if (p0->f_164 == 0) {
        struct sub_1F55C0_s0 *r0 = (struct sub_1F55C0_s0 *)(sub_11520(q0));
        if (r0 != 0) {
            unsigned int v0 = r0->f_30;
            unsigned char r1 = sub_104A0(r0->f_2c);
            char *r2 = sub_12630((void *)v0, (unsigned char)r1);
            z = (int)r2;
        }
    }
    return (char *)z;
}

extern "C" int sub_1F5650(struct sub_1F55C0_s1 *p0, char *p1)
{
    int r0 = (int)(sub_1F55C0(p0, p1));
    return (r0 == 1);
}

extern "C" unsigned char sub_1F5690(struct sub_1F55C0_s1 *p0, char *p1)
{
    int r0 = sub_1F5650(p0, p1);
    return (r0 ^ 1);
}
