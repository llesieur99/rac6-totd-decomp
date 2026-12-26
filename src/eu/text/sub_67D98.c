/*
 * Target   : EU (BCES00052)
 * Address  : 0x00067D98 (disc)
 * Extent   : 0x00067D98 .. 0x00067E78 (224 bytes, 56 instructions)
 * Callee   : `sub_13E00`, at 0x00013E00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A990, 0x0088A994 (disc)
 * Global   : `g_10723AE4`, at 0x10723AE4 (disc)
 * Global   : `g_10723AE8`, at 0x10723AE8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
struct Entry {
    char pad[64];
    void *object;
    char gap[16];
    void *value;
    char rest[56];
};
extern unsigned g_10723AE4;
extern struct Entry *g_10723AE8;
extern unsigned char sub_13E00(void *,int);

void *sub_67D98(void)
{
    unsigned i;
    for (i=0; i<g_10723AE4; ++i) {
        struct Entry *entry = &g_10723AE8[i];
        if (entry->object && sub_13E00(entry->object,547))
            return entry->value;
    }
    return 0;
}
