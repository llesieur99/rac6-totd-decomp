/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_18F838`
 * Address  : 0x0018F838 (disc)
 * Extent   : 0x0018F838 .. 0x0018F8C8 (144 bytes, 36 instructions)
 * Callee   : `sub_134D0`, at 0x000134D0 (disc)
 * Callee   : `sub_BBD40`, at 0x000BBD40 (disc)
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00893A40 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_18F838.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

typedef struct { char pad[288]; char data[1936]; unsigned flags; } Object;
extern struct { char pad[3420]; float scale; char gap[36]; unsigned count; } g_101B9EE8;
extern "C" float sub_134D0(int);
extern "C" void sub_BBD40(void *,float,int);
extern "C" void sub_18F838(Object *p)
{
    p->flags |= 4096;
    float v=sub_134D0(7);
    sub_BBD40(p->data,v*g_101B9EE8.scale,(int)(v*g_101B9EE8.count));
}
