/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Puts the saved settings back.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_7CD88`
 * Address  : 0x0007CD88 (disc)
 * Extent   : 0x0007CD88 .. 0x0007CEB0 (296 bytes, 74 instructions)
 * Callee   : `sub_10280`, at 0x00010280 (disc)
 * Callee   : `sub_10AB0`, at 0x00010AB0 (disc)
 * Callee   : `sub_11740`, at 0x00011740 (disc)
 * Callee   : `sub_14320`, at 0x00014320 (disc)
 * Global   : `g_1064FB00`, at 0x1064FB00 (disc)
 * Global   : `g_1065A480`, at 0x1065A480 (disc)
 * Global   : `g_10674E40`, at 0x10674E40 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B138, 0x0088B13C, 0x0088B17C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_7CD88.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct Camera { char pad_0[0x74]; float f_74; };
struct Fog {
    char pad_0[0x44];
    int f_44;
    char pad_48[0x23];
    unsigned char f_6b;
    char pad_6c[4];
    float f_70, f_74, f_78, f_7c, f_80;
    int f_84;
};
struct Saved {
    char pad_0[0x78];
    int f_78, f_7c;
    char pad_80[4];
    float f_84;
    int f_88;
    unsigned char f_8c;
    char pad_8d[3];
    float f_90, f_94, f_98;
    int f_9c;
    float f_a0, f_a4;
    float f_a8, f_ac, f_b0;
    float f_b4, f_b8, f_bc;
};

extern "C" void sub_10280(int);
extern "C" void sub_10AB0(int);
extern "C" void sub_11740(float, float, float);
extern "C" void sub_14320(float, float, float);
extern Camera g_1064FB00;
extern Fog g_1065A480;
extern int g_10674E40;
extern "C" void sub_7CD88(Saved *);

extern "C" void sub_7CD88(Saved *p0)
{
    if (!p0->f_78) {
        sub_10280(0);
        p0->f_78 = !p0->f_78;
    }
    if (!p0->f_7c) {
        sub_10AB0(0);
        p0->f_7c = !p0->f_7c;
    }
    g_1064FB00.f_74 = p0->f_84;
    g_1065A480.f_44 = p0->f_88;
    g_1065A480.f_6b = p0->f_8c;
    g_1065A480.f_70 = p0->f_90;
    g_1065A480.f_74 = p0->f_94;
    g_1065A480.f_80 = p0->f_98;
    g_1065A480.f_84 = p0->f_9c;
    g_1065A480.f_78 = p0->f_a0;
    g_1065A480.f_7c = p0->f_a4;
    sub_11740(p0->f_a8, p0->f_ac, p0->f_b0);
    sub_14320(p0->f_b4, p0->f_b8, p0->f_bc);
    g_10674E40 = 0;
}
