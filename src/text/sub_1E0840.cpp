/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine that calls nothing.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1E0840`
 * Address  : 0x001E0840 (disc)
 * Extent   : 0x001E0840 .. 0x001E08A0 (96 bytes, 24 instructions)
 * Global   : `g_101D5C30`, at 0x101D5C30 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00895474 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions -fno-rtti -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

struct Screen {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void update();
    char pad4[0x15a2];
    unsigned char active;
};

struct Root {
    char pad0[0x58];
    char *data;
};

extern "C" Root g_101D5C30;

extern "C"
void sub_1E0840(void)
{
    Screen *s = (Screen *)(g_101D5C30.data + 0x8d5c);
    if (s->active)
        s->update();
}
