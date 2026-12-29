/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of eight calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_18170`
 * Address  : 0x00018170
 * Extent   : 0x00018170 .. 0x00018380 (528 bytes, 132 instructions)
 * Callee   : `sub_15A28`, at 0x00015A28 (disc)
 * Callee   : `sub_16128`, at 0x00016128 (disc)
 * Callee   : `sub_D0B58`, at 0x000D0B58 (disc)
 * Callee   : `sub_D11C8`, at 0x000D11C8 (disc)
 * Callee   : `sub_14A48`, at 0x00014A48 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008880B4, 0x008880B8, 0x008880BC, 0x008880C0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_18170.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct sub_18170_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_18170_self_vt {
    char pad_0[0x1C];
    char *f_1c;
};

struct sub_18170_owner_vt {
    char pad_0[0x5C];
    char *f_5c;
};

struct sub_18170_owner {
    struct sub_18170_owner_vt *f_0;
    char pad_4[0x10];
    char *f_14;
    char pad_18[0x370];
    char *f_388;
};

struct sub_18170_sub {
    char pad_0[0x20];
    struct sub_18170_vec4 f_20;
    char pad_30[0x18];
    float f_48;
    float f_4c;
};

struct sub_18170_self {
    struct sub_18170_self_vt *f_0;
    char *f_4;
    char pad_8[0x8];
    struct sub_18170_owner *f_10;
    char pad_14[0xC];
    struct sub_18170_sub f_20;
};

extern "C" struct sub_18170_vec4 sub_15A28(char *);
extern "C" char *sub_16128(char *, struct sub_18170_vec4 *, int);
extern "C" void sub_D0B58(struct sub_18170_sub *, char *, float, float, float);
extern "C" void sub_D11C8(struct sub_18170_sub *);
extern "C" int sub_14A48(struct sub_18170_owner *, int);
extern "C" void sub_11230(char *, char *, float, float, float);

extern "C" void sub_18170(struct sub_18170_self *p0)
{
    struct sub_18170_vec4 l1 = sub_15A28((char *)p0->f_10 + 0x70);
    char *r = sub_16128((char *)p0->f_10 + 0x90, &l1, 1);
    struct sub_18170_vec4 *src =
        (r != 0) ? (struct sub_18170_vec4 *)(r + 0x30)
                 : (struct sub_18170_vec4 *)(p0->f_4 + 0x30);
    struct sub_18170_vec4 pos = *src;
    float v = ((float (*)(struct sub_18170_owner *, int))p0->f_10->f_0->f_5c)(
        p0->f_10, 4);
    float v2 = v * 2.0f;
    float *f = (float *)(p0->f_10->f_388 + 0x1C4);
    f[0] = v2;
    f[1] = v2;
    f[2] = v;
    struct sub_18170_sub *sub = &p0->f_20;
    sub_D0B58(sub, p0->f_10->f_388, 0.0f, 1.0f, 0.05f);
    sub->f_4c = 0.1f;
    sub->f_48 = v;
    sub->f_20 = pos;
    sub_D11C8(sub);
    if (((unsigned char (*)(struct sub_18170_self *))p0->f_0->f_1c)(p0) == 0) {
        struct sub_18170_owner *v0 = p0->f_10;
        int idx = sub_14A48(v0, 4);
        if (idx != -1) {
            char *v1 = v0->f_14;
            char *v2p = *(char *const *)(v1 + 0x54);
            sub_11230(v1,
                      (char *)((idx << 5) + *(const unsigned int *)(v2p + 0x40)),
                      0.0f,
                      1.0f,
                      0.05f);
        }
    }
}
