/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A wrapper: it calls `sub_11180`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_1EF6B0`
 * Address  : 0x001EF6B0
 * Extent   : 0x001EF6B0 .. 0x001EF718 (104 bytes, 26 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11180`, at 0x00011180 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 104 bytes at
 *            0x001EF6B0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_1EF6B0.cpp
 *     disc: match: 104 bytes at 0x1EF6B0
 *
 * What the code does
 * ------------------
 * It calls `sub_11180` and passes it a value computed from the float
 * field at 0x8 of its second argument, a value, the float field at 0x0 of
 * its second argument and the float field at 0x4 of its second argument.
 * It returns the result of the first call.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callee is placed at the address the disc's own `bl` names, and the link
 * step applies the SDK's call rule.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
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
 *   `struct sub_1EF6B0_vec4` stands for what a pointer points to: only
 *   the fields the code reaches are written, at their offsets, named by
 *   them, with padding between them; the rest of the layout is unknown.
 *   The code reaches the fields through the structure because the
 *   compiler then keeps each field's offset in the load or store that
 *   uses it, as the disc does; a byte pointer plus an offset makes it
 *   compute the address apart when the code reaches the same field twice.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_1EF6B0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_1EF6B0_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

extern "C" {
extern unsigned long long sub_11180(float);
}

extern "C" unsigned long long sub_1EF6B0(char *p0, char *p1)
{
    char *v0 = *(char *const *)(p0 + 0x14);
    struct sub_1EF6B0_vec4 s0 = *(struct sub_1EF6B0_vec4 const *)(v0 + 0x20);
    unsigned long long r0 =
        sub_11180(((*(const float *)(p1 + 0x8) * s0.z)
                + ((*(const float *)p1 * s0.x)
                        + (*(const float *)(p1 + 0x4) * s0.y))));
    return r0;
}
