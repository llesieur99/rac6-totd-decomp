/*
 * Target   : EU (BCES00052)
 * Address  : 0x0014CF00 (disc)
 * Extent   : 0x0014CF00 .. 0x0014CF90 (144 bytes, 36 instructions)
 * Callee   : `sub_12C60`, at 0x00012C60 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
struct Obj {
    char pad_0[0x14];
    void *moby;
    char pad_18[0x43C - 0x18];
    int f_43c;
};
struct Self {
    char pad_0[0x14];
    int kind;
    char pad_18[8];
    struct Obj *obj;
    char pad_24[0x4A - 0x24];
    unsigned short pending;
};
extern unsigned char sub_12C60(void *);

void sub_14CF00(struct Self *self)
{
    if (self->kind == 5) {
        _Bool ready = self->pending || sub_12C60(self->obj->moby);
        if (ready) {
            self->pending = 0;
            self->obj->f_43c = 1;
        }
    }
}
