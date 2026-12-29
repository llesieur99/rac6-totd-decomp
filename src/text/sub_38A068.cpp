/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_250D48`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_38A068`
 * Address  : 0x0038A068
 * Extent   : 0x0038A068 .. 0x0038A154 (236 bytes, 59 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_250D48`, at 0x00250D48 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A244C (disc), the first of the two TOC entries it reads
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 236 bytes at
 *            0x0038A068 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A244C.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entries at the slot and the TOC base at the
 * disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_38A068.cpp
 *     disc: match: 236 bytes at 0x38A068, and its TOC entries at 0x8A244C
 *
 * What the code does
 * ------------------
 * It calls `sub_250D48` and passes it three arguments: the address of the
 * global `g_10731DA0`; the float field at 0x20 of the member 0x590 bytes
 * into the object pointed to by the pointer at 0x10 of its first argument;
 * and the float constant 1.0. It writes a value into the 16-byte field at
 * 0x0 of the member 0x590 bytes into the object pointed to by the pointer
 * at 0x10 of its first argument.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.  `sub_250D48` is not a function of
 * the game but a TOC-adjusting stub the linker put between the functions:
 * the call goes through it, and the link step writes the TOC restore
 * after the call, as the disc has it (docs/ABI.md, the stub groups and
 * the import stubs).
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r3,0x252C(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds a constant is the constant itself, so the literal
 * of the source is checked bit for bit.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The language.  The file is C++, as the game's own files are where
 *   this function lies: classes and their destructors are found all
 *   around it, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_38A068_vec4` stands for what a pointer points to: only
 *   the fields the code reaches are written, at their offsets, named by
 *   them, with padding between them; the rest of the layout is unknown.
 *   The code reaches the fields through the structure because the
 *   compiler then keeps each field's offset in the load or store that
 *   uses it, as the disc does; a byte pointer plus an offset makes it
 *   compute the address apart when the code reaches the same field twice.
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_38A068` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_38A068_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_38A068_vec4 sub_38A068_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_38A068_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

extern "C" {
extern char g_10731DA0[];
extern float sub_250D48(void *, float, float);
}

extern "C" void sub_38A068(char *p0)
{
    char *v0 = *(char *const *)(p0 + 0x10);
    char *v1 = *(char *const *)(p0 + 0x4);
    char *q0 = v0 + 0x590;
    float r0 = sub_250D48(g_10731DA0, *(const float *)(q0 + 0x20), 1.0f);
    char *q1 = v0 + 0x5A0;
    char *q2 = v1 + 0x30;
    *(struct sub_38A068_vec4 *)q0 =
        sub_38A068_vec4(((r0 * *(const float *)q1)
                + *(const float *)q2), ((r0 * *(const float *)(q1 + 0x4))
                        + *(const float *)(q2 + 0x4)), ((r0
                                * *(const float *)(q1 + 0x8))
                                        + *(const float *)(q2 + 0x8)), ((r0
                                                * *(const float *)(q1 + 0xC))
                                                        + *(const float *)(q2
                                                                + 0xC)));
}
