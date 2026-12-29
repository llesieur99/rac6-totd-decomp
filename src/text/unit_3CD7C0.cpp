/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_3CD968` calls `sub_3CD7C0`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_3CD7C0`
 * Address  : 0x003CD7C0
 * Extent   : 0x003CD7C0 .. 0x003CD840 (128 bytes, 32 instructions)
 * Symbol   : `sub_3CD968`
 * Address  : 0x003CD968
 * Extent   : 0x003CD968 .. 0x003CDA34 (204 bytes, 51 instructions)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_24F298`, at 0x0024F298 (disc)
 * Callee   : `sub_250048`, at 0x00250048 (disc)
 * Callee   : `sub_250658`, at 0x00250658 (disc)
 * Callee   : `sub_250858`, at 0x00250858 (disc)
 * Callee   : `sub_251038`, at 0x00251038 (disc)
 * Callee   : `sub_2515C8`, at 0x002515C8 (disc)
 * Callee   : `sub_251798`, at 0x00251798 (disc)
 * Callee   : `sub_251BA8`, at 0x00251BA8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_253138`, at 0x00253138 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A3B70 (disc), the first of the TOC entries the file
 *            reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections -fno-exceptions
 * Result   : **byte-exact on the disc**, the target.  The 332 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold from
 *            0x008A3B70.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_3CD7C0.cpp
 *     disc: match: 128 bytes at 0x3CD7C0, and its TOC entries at 0x8A3B70
 *     disc: match: 204 bytes at 0x3CD968, and its TOC entries at 0x8A3B70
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
 * * `sub_3CD7C0`.  It calls `sub_252E28` and passes it two arguments: the
 *   address of a local of its frame and 1. It writes the 32-bit field at
 *   0x8 of its first argument into a local of its frame; it writes 5 into
 *   a local of its frame; it writes the 32-bit field at 0x60 of its first
 *   argument into a local of its frame; it writes 1 into a local of its
 *   frame. It then calls `sub_24F0E8` and passes it two arguments: the
 *   address of a local of its frame and the address of a local of its
 *   frame. It copies a local of its frame to the 32-bit field at 0x64 of
 *   the object its first argument points to.
 * * `sub_3CD968`.  It calls `sub_2515C8` and `sub_24F298` and
 *   `sub_250858` and `sub_253138` and `sub_251BA8` and `sub_250048` and
 *   `sub_251038` and `sub_250658` and `sub_251798` and `sub_3CD7C0` and
 *   writes one field.
 *
 * The TOC
 * -------
 * The functions read the TOC from the entry at 0x008A3B70 on.  The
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
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (both its functions differ).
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

struct sub_3CD968_s0;
extern "C" {
void sub_3CD7C0(char *p0);
void sub_3CD968(struct sub_3CD968_s0 *p0);
}

struct sub_3CD7C0_l0 {
    unsigned int f_0;
    char pad_4[12];
};
struct sub_3CD7C0_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[16];
    unsigned short f_78;
    char pad_7a[4];
    unsigned char f_7e;
    char pad_7f[1];
};

extern "C" {
extern void sub_24F0E8(struct sub_3CD7C0_l0 *, void *);
extern void sub_252E28(void *, int);
}

extern "C" void sub_3CD7C0(char *p0)
{
    struct sub_3CD7C0_l0 l0;
    struct sub_3CD7C0_l1 l1;
    sub_252E28(&l1, 1);
    l1.f_7e = 1;
    l1.f_78 = *(const unsigned int *)(p0 + 0x60);
    l1.f_0 = *(const unsigned int *)(p0 + 0x8);
    l1.f_64 = 5;
    sub_24F0E8(&l0, &l1);
    *(unsigned int *)(p0 + 0x64) = l0.f_0;
}

struct sub_3CD968_s0 {
    char pad_0[0x40];
    float f_40;
    float f_44;
    float f_48;
    float f_4c;
    float f_50;
    char pad_54[0x18];
    unsigned int f_6c;
};

extern "C" {
extern void sub_24F298(void *, float);
extern void sub_250048(float, float);
extern void sub_250658(float, float);
extern void sub_250858(void *, float);
extern void sub_251038(float, float);
extern void sub_2515C8(void);
extern void sub_251798(void);
extern void sub_251BA8(float, float);
extern void sub_253138(float, float);
}

extern "C" void sub_3CD968(struct sub_3CD968_s0 *p0)
{
    sub_2515C8();
    char *q0 = (char *)p0 + 0x20;
    sub_24F298(q0, 0.0f);
    char *q1 = (char *)p0 + 0x30;
    sub_250858(q1, 0.0f);
    sub_253138(p0->f_40, 0.0f);
    sub_251BA8(p0->f_44, 0.0f);
    sub_250048(p0->f_48, 0.0f);
    sub_251038(p0->f_4c, 0.0f);
    sub_250658(p0->f_50, 0.0f);
    sub_251798();
    sub_3CD7C0((char *)p0);
    p0->f_6c = 0;
}
