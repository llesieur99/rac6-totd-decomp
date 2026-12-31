/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 3 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_Z10sub_1FADC8P11Self_1FADC8`
 * Address  : 0x001FADC8 (disc)
 * Extent   : 0x001FADC8 .. 0x001FAEB8 (240 bytes, 60 instructions)
 * Callee   : `sub_10A50`, at 0x00010A50 (disc)
 * Callee   : `sub_13B70`, at 0x00013B70 (disc)
 * Callee   : `sub_1F15F0`, at 0x001F15F0 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_101D56C0`, at 0x101D56C0 (disc)
 * Global   : `g_10060898`, at 0x10060898 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00895BE8, 0x00895BFC, 0x00895C00, 0x00895C04 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

struct Camera_1FADC8 {
    char pad_0[0xB4];
    float f_b4;
};
struct Found_1FADC8 {
    char pad_0[0xC];
    unsigned char f_c;
};
struct Part_1FADC8 {
    char pad_0[0x1004];
    unsigned int f_1004;
    char pad_1008[0x104C - 0x1008];
    char f_104c[4];
};
struct State_1FADC8 {
    char pad_0[0x2C];
    struct Part_1FADC8 part;
};
struct Self_1FADC8 {
    char pad_0[0x14];
    struct State_1FADC8 *f_14;
    char pad_18[0x10F8 - 0x18];
    float f_10f8;
    char pad_10fc[0x9140 - 0x10FC];
    unsigned int f_9140;
};

extern "C" {
extern struct Camera_1FADC8 g_10731D00;
extern float g_101D56C0;
extern float g_10060898;
extern struct Found_1FADC8 *sub_10A50(unsigned int);
extern unsigned char sub_13B70(char *, unsigned int, int);

extern void sub_1F15F0(struct State_1FADC8 *, int);

}

int sub_1FADC8(struct Self_1FADC8 *self)
{
    struct Found_1FADC8 *found = sub_10A50(self->f_9140);
    if (!(self->f_10f8 <= 0.0f) && found->f_c) {
        if (!((double)g_10731D00.f_b4 - (double)g_101D56C0 >= (double)g_10060898))
            return 0;
        struct Part_1FADC8 *part = &self->f_14->part;
        if (!sub_13B70(part->f_104c, part->f_1004, 6))
            return 0;
    }
    sub_1F15F0(self->f_14, 1);
    return 1;
}
