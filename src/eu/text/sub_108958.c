/*
 * Target   : EU (BCES00052)
 * Address  : 0x00108958 (disc)
 * Extent   : 0x00108958 .. 0x00108A64 (268 bytes, 67 instructions)
 * Callee   : `sub_1867E8`, at 0x001867E8 (disc)
 * Callee   : `sub_108620`, at 0x00108620 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089130C, 0x00891314, 0x00891318 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct {
    float x, y, z, w;
} __attribute__((aligned(16))) Vec4;

struct ReqResult {
    unsigned int f_0;
    char pad_4[12];
};

struct Req {
    unsigned int f_0;
    char pad_4[0x60];
    unsigned int f_64;
    char pad_68[0x10];
    unsigned short f_78;
    char pad_7a[4];
    unsigned char f_7e;
    char pad_7f[1];
};

struct Rng {
    unsigned int f_0;
};

struct Target {
    char pad_0[0x20];
    Vec4 f_20;
};

struct Owner {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x7d8];
    unsigned int f_7f0;
};

struct Action {
    char pad_0[0x4];
    struct Target *f_4;
    char pad_8[0x8];
    struct Owner *f_10;
    unsigned int f_14;
    float f_18;
    char pad_1c[0x4];
    Vec4 f_20;
    unsigned int f_30;
};

extern struct Rng g_106755B0[];
extern unsigned int sub_1867E8(struct Owner *);
extern void sub_108620(struct Action *) __attribute__((visibility("hidden")));
extern void sub_137E0(struct Req *, int);
extern void sub_11070(struct ReqResult *, struct Req *);

void sub_108958(struct Action *p0)
{
    struct ReqResult res;
    struct Req req;
    struct Owner *u = p0->f_10;
    unsigned int r;

    p0->f_14 = sub_1867E8(u);
    r = g_106755B0->f_0 * 0x343FDu + 0x269EC3u;
    g_106755B0->f_0 = r >> 1;
    p0->f_18 = ((float)(r >> 8) * 5.9604645e-08f) * 4.0f + 4.0f;
    p0->f_20 = p0->f_4->f_20;
    sub_108620(p0);
    sub_137E0(&req, 75);
    req.f_7e = 1;
    req.f_78 = u->f_7f0;
    req.f_0 = p0->f_10->f_14;
    req.f_64 = 1;
    sub_11070(&res, &req);
    p0->f_30 = res.f_0;
}
