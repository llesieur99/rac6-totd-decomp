/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine and one branch.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_5D5340`
 * Address  : 0x005D5340
 * Extent   : 0x005D5340 .. 0x005D5420 (224 bytes, 56 instructions)
 * TOC      : 0x008AFE5C (disc)
 * Slots    : 0x008A87AC, 0x008A87B0, 0x008A87B4, 0x008A87B8,
 *            0x008A87BC, 0x008A87C0, 0x008A87C4, 0x008A87C8,
 *            0x008A87CC, 0x008A87D0, 0x008A87D4, 0x008A87D8,
 *            0x008A87DC, 0x008A87E0, 0x008A87E4, 0x008A87E8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_5D5340.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

extern "C" const char *sub_5D5340(int kind)
{
    switch (kind) {
    case 0:
        return "Package";
    case 1:
        return "Quads";
    case 2:
        return "Lites";
    case 3:
        return "Decal";
    case 4:
        return "Function";
    case 5:
        return "Emt-CamFacing-TurbAccel";
    case 6:
        return "Emt-Beam-TurbAccel";
    case 7:
        return "Emt-Streak-TurbAccel";
    case 8:
        return "Emt-MoveFacing-TurbAccel";
    case 9:
        return "Emt-Smoke-TurbAccel";
    case 10:
        return "Emt-Flame-TurbAccel";
    case 11:
        return "Emt-Distort-TurbAccel";
    case 12:
        return "Emt-Trail-TurbAccel";
    case 13:
        return "Emt-Swipe-TurbAccel";
    default:
        return "UNKNOWN";
    }
}
