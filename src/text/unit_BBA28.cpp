/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of three calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN3ObjC1Ev`
 * Address  : 0x000BBAE8
 * Extent   : 0x000BBAE8 .. 0x000BBB78 (144 bytes, 36 instructions)
 * Callee   : `_ZN6Field8C1Ev`, at 0x00012EF0 (disc)
 * Global   : `g_10650288`, at 0x10650288 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008900E8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_BBA28.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct Field8 {
    unsigned long long v;
    Field8();
};

extern "C" unsigned long long g_10650288;

struct Obj {
    Field8 f_00;
    Field8 f_08;
    Field8 f_10;
    float f_18;
    int f_1c;
    int f_20;
    int f_24;
    float f_28;
    Obj();
};

Obj::Obj()
{
    f_00.v = g_10650288;
    f_08.v = g_10650288;
    f_10.v = g_10650288;
    f_18 = 0.0f;
    f_1c = 0;
    f_24 = 0;
    f_20 = 1;
    f_28 = 0.0f;
}
