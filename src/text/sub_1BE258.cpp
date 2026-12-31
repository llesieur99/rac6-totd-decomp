/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Fills a table of five emissions the first time it is called, and returns
 * the entry asked for, counted from one.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1BE258`
 * Address  : 0x001BE258 (disc)
 * Extent   : 0x001BE258 .. 0x001BE354 (252 bytes, 63 instructions)
 * BSS      : `g_101D4F10`, at 0x101D4F10 (disc), 192 bytes
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00894930, 0x00894940, 0x00894944, 0x00894948, 0x0089494C, 0x00894950, 0x00894954, 0x00894958, 0x0089495C, 0x00894960, 0x00894964, 0x00894968, 0x0089496C, 0x00894970, 0x00894974 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, taken from the distance between the
 * two builds; the gate has not been run on the US disc.  The names, the
 * types and the layouts are inferences.
 */

struct Emission {
    int kind;
    float f_4, f_8;
    float f_c, f_10, f_14, f_18, f_1c, f_20;
};
struct Table {
    unsigned long long ready;
    Emission item[5];
};
Table g_101D4F10;

static inline void set(Emission &e, int kind, float a, float b, float c, float d, float f, float x, float y, float z)
{
    e.kind = kind;
    e.f_4 = a;
    e.f_8 = b;
    e.f_c = c;
    e.f_10 = d;
    e.f_14 = f;
    e.f_18 = x;
    e.f_1c = y;
    e.f_20 = z;
}

static inline void set(Emission &e, int kind, float a)
{
    e.kind = kind;
    e.f_4 = a;
}

extern "C"
Emission *sub_1BE258(void *self, int n)
{
    if (!*(bool *)&g_101D4F10.ready) {
        set(g_101D4F10.item[0], 17, -1.0f);
        set(g_101D4F10.item[1], 6, 0.0f, 0.0f, 5.5f, 11.0f, 60.0f, 2.0f, 0.5f, -30.0f);
        set(g_101D4F10.item[2], 7, 0.0f, 0.0f, 4.5f, 8.0f, 79.0f, 3.0f, 0.5f, -30.0f);
        set(g_101D4F10.item[3], 17, -1.0f);
        set(g_101D4F10.item[4], 16, 2.0f, 2.0f, 6.0f, 14.0f, 21.0f, 3.0f, 0.5f, -30.0f);
        *(bool *)&g_101D4F10.ready = 1;
    }
    return &g_101D4F10.item[n - 1];
}
