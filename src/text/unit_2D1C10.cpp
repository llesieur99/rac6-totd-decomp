/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_2D1C10`: a leaf routine and one branch.
 * * `sub_2D1C48`: a leaf routine and one branch.
 * * `sub_2D1EF8`: a routine of three calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_2D1C10`
 * Address  : 0x002D1C10
 * Extent   : 0x002D1C10 .. 0x002D1C44 (52 bytes, 13 instructions)
 * Symbol   : `sub_2D1C48`
 * Address  : 0x002D1C48
 * Extent   : 0x002D1C48 .. 0x002D1C88 (64 bytes, 16 instructions)
 * Symbol   : `sub_2D1EF8`
 * Address  : 0x002D1EF8
 * Extent   : 0x002D1EF8 .. 0x002D1FA8 (176 bytes, 44 instructions)
 * Callee   : `sub_463190`, at 0x00463190 (disc)
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x0089F1B8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_2D1C10.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Entry {
    int f_0, f_4, f_8;
    unsigned int flags;
    unsigned char enabled;
};

struct Table {
    Entry entries[1];
};

extern Table g_101EFB20;

extern "C" int sub_2D1C10(int index)
{
    if (g_101EFB20.entries[index].enabled)
        return 1;
    return 0;
}

extern "C" int sub_2D1C48(int index, unsigned int bit)
{
    if ((1 << bit) & g_101EFB20.entries[index].flags)
        return 1;
    return 0;
}

struct Info {
    char pad_0[0x6A4];
    unsigned int count;
};

struct Item {
    char pad_0[0x48];
    Info *info;
};

extern "C" Item *sub_463190(int);

extern "C" int sub_2D1EF8(int index, unsigned int bit)
{
    if (sub_463190(index)->info->count <= bit)
        return 0;
    if (sub_2D1C10(index) == 0)
        return 0;
    if (sub_2D1C48(index, bit) == 0)
        return 1;
    return 0;
}
