/*
 * Target   : EU (BCES00052)
 * Address  : 0x0005C8A8 (disc)
 * Extent   : 0x0005C8A8 .. 0x0005C968 (192 bytes, 48 instructions)
 * Includes the assembler alignment nop at 0x0005C964.
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A4C8, 0x0088A4CC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
struct Entry { unsigned id; float limit; };
struct S { char pad[36]; struct Entry *entries; char gap[120]; unsigned count; };
extern unsigned g_106755B0;

unsigned sub_5C8A8(struct S *s)
{
    unsigned r = g_106755B0 * 214013u + 2531011u;
    g_106755B0 = r >> 1;
    float x = (r >> 8) * 0x1p-24f;
    unsigned i;
    for (i=0;i<s->count;i++) {
        struct Entry *entry = &s->entries[i];
        if (x <= entry->limit) return entry->id;
    }
    return 7;
}
