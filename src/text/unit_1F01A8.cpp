/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: one calls the other as a routine of
 * its own file, and the compiler makes the call so only when it has both.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1F01A8`
 * Address  : 0x001F01A8 (disc)
 * Extent   : 0x001F01A8 .. 0x001F0244 (156 bytes, 39 instructions)
 * Symbol   : `sub_1F0248`
 * Address  : 0x001F0248 (disc)
 * Extent   : 0x001F0248 .. 0x001F02B8 (112 bytes, 28 instructions)
 * Callee   : `sub_114E0`, at 0x000114E0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * The two were matched on the European disc, BCES00052 v01.00, and have
 * the disc's addresses here; the gate has not been run on them on the
 * US disc.
 * The names, the types and the layouts are inferences.
 */

extern "C" {
typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

struct Data {
    unsigned int f_0;
    unsigned int f_4;
};

struct Src {
    char pad_0[0x10];
    struct Data *f_10;
    float f_14;
    float f_18;
    Vec4 f_20;
};

struct Dst {
    Vec4 f_0;
    Vec4 f_10;
    unsigned int f_20;
    float f_24;
    float f_28;
    Vec4 f_30;
    struct Data *f_40;
};

extern Vec4 sub_114E0(struct Data *, float, int);

void sub_1F01A8(struct Src *src, struct Dst *dst)
{
    dst->f_0 = sub_114E0(src->f_10, src->f_14, 0);
    dst->f_20 = 0;
    dst->f_10 = dst->f_0;
    dst->f_24 = (float)(unsigned int)(src->f_10->f_4 - 1);
    dst->f_28 = src->f_18;
}
}

extern "C" {


void sub_1F0248(struct Src *src, struct Dst *dst)
{
    sub_1F01A8(src, dst);
    dst->f_40 = src->f_10;
    dst->f_30 = src->f_20;
}
}
