/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_191028`
 * Address  : 0x00191028 (disc)
 * Extent   : 0x00191028 .. 0x00191120 (248 bytes, 62 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_1E8BE0`, at 0x001E8BE0 (disc)
 * Global   : `g_10027BF0`, at 0x10027BF0 (disc)
 * Global   : `g_10027BD0`, at 0x10027BD0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893A4C, 0x00893A50, 0x00893A54 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */

extern "C" {
#include "actor.h"
}

static inline Entry *resolve(const HandleRef &h)
{
    Word id = (h.v & g_10027BF0) >> g_10027BD0;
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
void sub_1E8BE0(Entry *,Entry *);
}
extern "C"
void sub_191028(Owner *p)
{
    HandleRef *handle=reinterpret_cast<HandleRef *>(p->ref);
    if (p->active) {
        if (sub_11190(handle))
            sub_1E8BE0(resolve(*handle),p->entry);
        p->active=0;
    }
}
