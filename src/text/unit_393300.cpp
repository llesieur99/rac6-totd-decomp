/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_393300`
 * Address  : 0x00393300
 * Extent   : 0x00393300 .. 0x0039333C (60 bytes, 15 instructions)
 * Callee   : `sub_398ED0`, at 0x00398ED0 (disc)
 * Global   : `g_10060530`, at 0x10060530 (disc)
 * Global   : `g_10362640`, at 0x10362640 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A2754, 0x008A2758 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_393300.cpp
 *
 * The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

extern unsigned char g_10060530;
extern unsigned char g_10362640;

extern "C" void sub_398ED0(int, int);

extern "C" void sub_393300(int id)
{
    g_10362640 = 0;
    g_10060530 = 0;
    sub_398ED0(id, 0);
}
