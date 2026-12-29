/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_4F9060`
 * Address  : 0x004F9060
 * Extent   : 0x004F9060 .. 0x004F90D0 (112 bytes, 28 instructions)
 * Global   : `g_1061A3B0`, at 0x1061A3B0 (disc)
 * Global   : `g_1061A3C0`, at 0x1061A3C0 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A7338, 0x008A7354, 0x008A7358 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_4F9060.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Vec {
    float x, y, z, w;
};

extern Vec g_1061A3B0, g_1061A3C0;

static inline void add(Vec &v, float x, float y, float z, float w)
{
    v.x += x;
    v.y += y;
    v.z += z;
    v.w += w;
}

extern "C" void sub_4F9060(float x, float y)
{
    add(g_1061A3B0, x, y, 0.0f, 0.0f);
    add(g_1061A3C0, x, y, 0.0f, 0.0f);
}
