/*
 * Target   : EU (BCES00052)
 * Address  : 0x001697F0 (disc)
 * Extent   : 0x001697F0 .. 0x00169A38 (584 bytes, 146 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00892C74 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec;

struct Frame {
    Vec row[3];
};

struct Object {
    char pad_0[4];
    struct Frame *f_4;
};

static inline Vec negate(Vec v)
{
    Vec r;
    r.x = -v.x;
    r.y = -v.y;
    r.z = -v.z;
    r.w = -v.w;
    return r;
}

Vec sub_1697F0(struct Object *p0, int kind)
{
    switch (kind) {
    case 98:
        return p0->f_4->row[2];
    case 99:
        return negate(p0->f_4->row[2]);
    case 96:
        return p0->f_4->row[0];
    case 97:
        return negate(p0->f_4->row[0]);
    case 94:
        return p0->f_4->row[1];
    case 95:
        return negate(p0->f_4->row[1]);
    default:
        return p0->f_4->row[2];
    }
}
