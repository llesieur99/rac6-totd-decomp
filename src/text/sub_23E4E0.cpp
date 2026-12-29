/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf: it writes four fields and returns a structure.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_23E4E0`
 * Address  : 0x0023E4E0
 * Extent   : 0x0023E4E0 .. 0x0023E53C (92 bytes, 23 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 92 bytes at
 *            0x0023E4E0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_23E4E0.cpp
 *     disc: match: 92 bytes at 0x23E4E0
 *
 * What the code does
 * ------------------
 * It writes a value computed from the float field at 0x0 of the member
 * 0x1210 bytes into its first argument and the float field at 0x0 of the
 * member 0x11E0 bytes into its first argument into the float field at 0x0
 * of the structure it returns; it writes a value computed from the float
 * field at 0x4 of the member 0x1210 bytes into its first argument and the
 * float field at 0x4 of the member 0x11E0 bytes into its first argument
 * into the float field at 0x4 of the structure it returns; it writes a
 * value computed from the float field at 0x8 of the member 0x1210 bytes
 * into its first argument and the float field at 0x8 of the member 0x11E0
 * bytes into its first argument into the float field at 0x8 of the
 * structure it returns; it writes a value computed from the float field
 * at 0xC of the member 0x1210 bytes into its first argument and the float
 * field at 0xC of the member 0x11E0 bytes into its first argument into
 * the float field at 0xC of the structure it returns.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends at the return,
 * and every byte of it is compared.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the leaf's values sit
 *   in the registers the renaming pass gives them, and the same source
 *   without the flag fails (docs/COMPILER.md, the link register).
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
 * * The returned structure.  The function returns
 *   `struct sub_23E4E0_vec4`: GCC passes the address the caller receives
 *   it at as a hidden first argument, in `r3` (docs/COMPILER.md, a
 *   structure returned in memory).  It is returned as a routine the
 *   compiler put in line builds it from the values of its fields; in C++,
 *   a local whose fields are stored one by one, in their order, gives
 *   other bytes.  Its fields' types are those the code writes; its name,
 *   and what builds it, are not known.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The name.  `sub_23E4E0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_23E4E0_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_23E4E0_vec4 sub_23E4E0_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_23E4E0_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

extern "C" struct sub_23E4E0_vec4 sub_23E4E0(char *p1)
{
    char *q0 = p1 + 0x1210;
    char *q1 = p1 + 0x11E0;
    return sub_23E4E0_vec4((*(const float *)q0
            + *(const float *)q1), (*(const float *)(q0 + 0x4)
                    + *(const float *)(q1 + 0x4)), (*(const float *)(q0 + 0x8)
                            + *(const float *)(q1
                                    + 0x8)), (*(const float *)(q0 + 0xC)
                                            + *(const float *)(q1 + 0xC)));
}
