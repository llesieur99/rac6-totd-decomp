/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_5D428`
 * Address  : 0x0005D428 (disc)
 * Extent   : 0x0005D428 .. 0x0005D500 (216 bytes, 54 instructions)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Callee   : `sub_3AC08`, at 0x0003AC08 (disc)
 * Callee   : `sub_3C7B0`, at 0x0003C7B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A4C8, 0x0088A4CC, 0x0088A504, 0x0088A508,
 *            0x0088A50C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_5D428.cpp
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

struct Data { char pad[12]; float value; };
struct S { char pad[16]; void *owner; char gap[12]; struct Data *data; };
extern unsigned g_106755B0;
extern "C" unsigned char sub_3AC08(void *);
extern "C" unsigned char sub_3C7B0(void *,unsigned,int);

extern "C" int sub_5D428(struct S *s,float x)
{
    if (x < 7.f) {
        s->data->value += 1.5f;
        unsigned r = g_106755B0 * 214013u + 2531011u;
        g_106755B0 = r >> 1;
        float value = (r >> 8) * 0x1p-24f;
        unsigned choice = value < .4f || sub_3AC08(s->owner) ? 5 : 6;
        return sub_3C7B0(s->owner,choice,1);
    }
    return 0;
}
