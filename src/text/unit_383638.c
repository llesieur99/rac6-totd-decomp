/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: `sub_383720` calls `sub_383638`, a
 * routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_383638`
 * Address  : 0x00383638
 * Extent   : 0x00383638 .. 0x00383720 (232 bytes, 58 instructions)
 * Symbol   : `sub_383720`
 * Address  : 0x00383720
 * Extent   : 0x00383720 .. 0x00383788 (104 bytes, 26 instructions)
 * Callee   : `sub_2530E8`, at 0x002530E8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 336 bytes of
 *            the two functions are reproduced at their addresses.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs; each function is compared with the
 * disc's bytes:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_383638.c
 *     disc: match: 232 bytes at 0x383638
 *     disc: match: 104 bytes at 0x383720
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
 * * `sub_383638`.  It writes a value into the 16-byte field at 0x0 of the
 *   structure it returns.
 * * `sub_383720`.  It tests `p0->f_a8 != 0`: when it holds, it calls
 *   `sub_383638` and `sub_2530E8`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (both its functions differ).
 * * The language.  The file is in C, though the game's own files are C++
 *   where these functions lie: the same statements in C++ give other
 *   bytes, and no C++ form that gives the disc's is known
 *   (docs/COMPILER.md, the language of the game's files).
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

struct sub_383720_s0;
struct sub_383638_vec4;
struct sub_383638_vec4 sub_383638(char *p1);
void sub_383720(struct sub_383720_s0 *p0);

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
    char *v0 = *(char *const *)((char *)p1 + 0x14);
    char *q0 = (char *)p1 + 0x90;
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

struct sub_383720_s0 {
    char pad_0[0xA8];
    unsigned char f_a8;
};

extern void sub_2530E8(char *, struct sub_383638_vec4 *, int);

void sub_383720(struct sub_383720_s0 *p0)
{
    struct sub_383638_vec4 l0;
    if (p0->f_a8 != 0) {
        struct sub_383638_vec4 r0 = sub_383638((char *)p0);
        char *q0 = (char *)p0 + 0xA0;
        l0 = r0;
        sub_2530E8(q0, &l0, 0);
    }
}
