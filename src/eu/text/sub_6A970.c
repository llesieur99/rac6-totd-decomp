/*
 * Target   : EU (BCES00052)
 * Symbol   : sub_6A970
 * Address  : 0x0006A970 (disc)
 * Extent   : 0x0006A970 .. 0x0006AA20 (176 bytes, 44 instructions)
 * Callee   : `sub_10620`, at 0x00010620 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *
 * Takes two floats and a position from the record, another position from
 * the matrix passed, then calls the virtual at 0x40.
 * -fno-strict-aliasing and -frename-registers: without the former the loads
 * of the record are scheduled otherwise (16 words differ).
 */

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Matrix {
    struct Vec4 r0, r1, r2, pos;
};

struct Record {
    char pad_00[8];
    struct Matrix *matrix;
    char pad_0c[0x50];
    float f_5c;
    float f_60;
};

struct Object {
    void **vtable;
    char pad_04[0x70];
    float f_74;
    float f_78;
    char pad_7c[4];
    struct Vec4 f_80;
    struct Vec4 f_90;
};

extern struct Record *sub_10620(struct Object *);

void sub_6A970(struct Object *p0, struct Matrix *p1)
{
    struct Record *r = sub_10620(p0);
    p0->f_74 = r->f_5c;
    p0->f_78 = r->f_60;
    p0->f_80 = r->matrix->pos;
    p0->f_90 = p1->pos;
    ((void (*)(struct Object *, struct Matrix *))p0->vtable[0x40 / 4])(p0, p1);
}
