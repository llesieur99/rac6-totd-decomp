/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_18AC68`
 * Address  : 0x0018AC68 (disc)
 * Extent   : 0x0018AC68 .. 0x0018ACCC (100 bytes, 25 instructions)
 * BSS      : `g_101D3C50`, at 0x101D3C50 (disc), 48 bytes
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893810, 0x00893814, 0x00893818, 0x0089381C, 0x00893820,
 *            0x00893824, 0x00893828 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_18AC68.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct Spec {
    int f_0;
    float f_4, f_8, f_c, f_10, f_14, f_18, f_1c, f_20;
};
struct Table {
    unsigned long long ready;
    Spec spec;
    unsigned int pad;
};
Table g_101D3C50;
extern "C"
extern "C" Spec *sub_18AC68(void)
{
    if (!*(unsigned char *)&g_101D3C50.ready) {
        g_101D3C50.spec.f_0 = 16;
        g_101D3C50.spec.f_4 = 0.0f;
        g_101D3C50.spec.f_8 = 1.0f;
        g_101D3C50.spec.f_c = 4.0f;
        g_101D3C50.spec.f_10 = 7.0f;
        g_101D3C50.spec.f_14 = 20.0f;
        g_101D3C50.spec.f_18 = 3.0f;
        g_101D3C50.spec.f_1c = 1.0f;
        g_101D3C50.spec.f_20 = -40.0f;
        *(unsigned char *)&g_101D3C50.ready = 1;
    }
    return &g_101D3C50.spec;
}
