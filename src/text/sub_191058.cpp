/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_191058`
 * Address  : 0x00191058 (disc)
 * Extent   : 0x00191058 .. 0x00191150 (248 bytes, 62 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_1E8C10`, at 0x001E8C10 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893A4C, 0x00893A50, 0x00893A54 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_191058.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

extern "C" {
#include "actor.h"
}

static inline Entry *resolve(const HandleRef &h)
{
    Word id = (h.v & g_10027BE0) >> g_10027BC0;
    Word index = id & 0xffff;
    if (index <= g_1064FC80.last) {
        Entry *entry = &g_1064FC80.entries[index];
        Word v = entry->id;
        int different = (int)((v - id) | (id - v)) >> 31;
        return (Entry *)((Word)entry & ~different);
    }
    return 0;
}

struct Owner { char pad[20]; Entry *entry; char pad18[576]; char ref[8]; char pad260[1652]; int active; };
extern "C" {
unsigned char sub_11190(HandleRef *);
void sub_1E8C10(Entry *,Entry *);
}
extern "C"
void sub_191058(Owner *p)
{
    HandleRef *handle=reinterpret_cast<HandleRef *>(p->ref);
    if (p->active) {
        if (sub_11190(handle))
            sub_1E8C10(resolve(*handle),p->entry);
        p->active=0;
    }
}
