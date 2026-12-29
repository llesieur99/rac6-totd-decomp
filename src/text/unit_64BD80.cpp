/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_64BD80`
 * Address  : 0x0064BD80
 * Extent   : 0x0064BD80 .. 0x0064BDD4 (84 bytes, 21 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_64BD80.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_64BD80_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_64BD80_vec4 sub_64BD80_vec4(float x, float y, float z, float w)
{
    struct sub_64BD80_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_64BD80_v0 {
    char pad_0[0x10];
    struct sub_64BD80_vec4 f_10;
};

struct sub_64BD80_s0;

struct sub_64BD80_s0 {
    struct sub_64BD80_vec4 f_0;
    struct sub_64BD80_vec4 f_10;
    float f_20;
};

extern "C" void sub_64BD80(struct sub_64BD80_s0 *p0)
{
    p0->f_0 = sub_64BD80_vec4(0.0f, 0.0f, 0.0f, 0.0f);
    p0->f_10 = sub_64BD80_vec4(0.0f, 0.0f, 0.0f, 0.0f);
    p0->f_20 = 0.0f;
}
