/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 1 callee.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1F01A8`
 * Address  : 0x001F01A8 (disc)
 * Extent   : 0x001F01A8 .. 0x001F0244 (156 bytes, 39 instructions)
 * Callee   : `sub_114E0`, at 0x000114E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4_1F0178;

struct Data_1F0178 {
    unsigned int f_0;
    unsigned int f_4;
};

struct Src_1F0178 {
    char pad_0[0x10];
    struct Data_1F0178 *f_10;
    float f_14;
    float f_18;
};

struct Dst_1F0178 {
    Vec4_1F0178 f_0;
    Vec4_1F0178 f_10;
    unsigned int f_20;
    float f_24;
    float f_28;
};

extern Vec4_1F0178 sub_114E0(struct Data_1F0178 *, float, int);

void sub_1F01A8(struct Src_1F0178 *src, struct Dst_1F0178 *dst)
{
    dst->f_0 = sub_114E0(src->f_10, src->f_14, 0);
    dst->f_20 = 0;
    dst->f_10 = dst->f_0;
    dst->f_24 = (float)(unsigned int)(src->f_10->f_4 - 1);
    dst->f_28 = src->f_18;
}
}
