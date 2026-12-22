/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf: it writes one field and returns a structure.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00383638
 * Extent   : 0x00383638 .. 0x00383720 (232 bytes, 58 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 232 bytes at
 *            0x00383638 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address, and compared with the
 * retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_383638.c
 *     disc: match: 232 bytes at 0x383638
 *
 * What the code does
 * ------------------
 * It writes a value into the 16-byte field at 0x0 of the structure it
 * returns.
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
 * * The returned structure.  The function returns
 *   `struct sub_383638_vec4`: GCC passes the address the caller receives
 *   it at as a hidden first argument, in `r3`, and gives that place to
 *   the local every `return` names.  It extends the address first and
 *   copies it back last, as the disc does; it extends one the function
 *   takes and returns last (docs/COMPILER.md, a structure returned in
 *   memory).  Its fields' types are those the code writes; its name is
 *   not known.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The name.  `sub_383638` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_383638_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_383638_vec4 sub_383638_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_383638_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_383638_vec4 sub_383638(char *p1)
{
    struct sub_383638_vec4 out;
    char *v0 = *(char *const *)(p1 + 0x14);
    char *q0 = p1 + 0x90;
    out = sub_383638_vec4(((*(const float *)(q0 + 0xC) * *(const float *)(v0 +
        0x30)) + ((*(const float *)(q0 + 0x8) * *(const float *)(v0 + 0x20)) +
        ((*(const float *)q0 * *(const float *)v0) + (*(const float *)(q0 +
        0x4) * *(const float *)(v0 + 0x10))))), ((*(const float *)(q0 + 0xC) *
        *(const float *)(v0 + 0x34)) + ((*(const float *)(q0 + 0x8) * *(const
        float *)(v0 + 0x24)) + ((*(const float *)q0 * *(const float *)(v0 +
        0x4)) + (*(const float *)(q0 + 0x4) * *(const float *)(v0 + 0x14))))),
        ((*(const float *)(q0 + 0xC) * *(const float *)(v0 + 0x38)) + ((*(
        const float *)(q0 + 0x8) * *(const float *)(v0 + 0x28)) + ((*(const
        float *)q0 * *(const float *)(v0 + 0x8)) + (*(const float *)(q0 + 0x4)
        * *(const float *)(v0 + 0x18))))), ((*(const float *)(q0 + 0xC) * *(
        const float *)(v0 + 0x3C)) + ((*(const float *)(q0 + 0x8) * *(const
        float *)(v0 + 0x2C)) + ((*(const float *)q0 * *(const float *)(v0 +
        0xC)) + (*(const float *)(q0 + 0x4) * *(const float *)(v0 + 0x1C))))));
    return out;
}
