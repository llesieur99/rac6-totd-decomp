/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a switch: it calls `sub_CFAA8`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_11B1A8`
 * Address  : 0x0011B1A8
 * Extent   : 0x0011B1A8 .. 0x0011B278 (208 bytes, 52 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_CFAA8`, at 0x000CFAA8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 208 bytes at
 *            0x0011B1A8 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_11B1A8.cpp
 *     disc: match: 208 bytes at 0x11B1A8
 *
 * What the code does
 * ------------------
 * It switches on `p0->f_a0`: two values have a case each. It returns an
 * `int`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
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
 *   `struct sub_11B1A8_s0`, `struct sub_11B1A8_s1`,
 *   `struct sub_11B1A8_s2` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_11B1A8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_11B1A8_s0;
struct sub_11B1A8_s1;
struct sub_11B1A8_s2;
struct sub_11B1A8_s0 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_11B1A8_s1 {
    float f_0;
    float f_4;
    float f_8;
};
struct sub_11B1A8_s2 {
    char pad_0[0x4];
    char *f_4;
    char pad_8[0x98];
    unsigned int f_a0;
};

extern "C" {
extern unsigned char sub_CFAA8(void *, double);
}

extern "C" int sub_11B1A8(struct sub_11B1A8_s2 *p0, double f0)
{
    unsigned char z = 0;
    struct sub_11B1A8_s1 *q0 = (struct sub_11B1A8_s1 *)((char *)p0 + 0xD0);
    switch (p0->f_a0) {
    case 3: {
        char *v0 = p0->f_4;
        struct sub_11B1A8_s0 *q2 = (struct sub_11B1A8_s0 *)(v0 + 0x30);
        z =
            (f0 > __builtin_sqrt((((q0->f_8 - q2->f_8) * (q0->f_8 - q2->f_8))
                    + (((q0->f_0 - q2->f_0) * (q0->f_0 - q2->f_0))
                            + ((q0->f_4 - q2->f_4) * (q0->f_4 - q2->f_4))))));
        break;
    }
    case 4: {
        char *q1 = (char *)p0 + 0x20;
        unsigned char r0 = sub_CFAA8(q1, f0);
        z = (unsigned char)r0;
        break;
    }
    }
    return z;
}
