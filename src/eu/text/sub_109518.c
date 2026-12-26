/*
 * Target   : EU (BCES00052)
 * Address  : 0x00109518 (disc)
 * Extent   : 0x00109518 .. 0x001095BC (164 bytes, 41 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

struct Vtable {
    char pad_0[0x58];
    char *f_58;
};
struct Owner {
    struct Vtable *f_0;
};
struct Object {
    char pad_0[4];
    char *f_4;
    char pad_8[8];
    struct Owner *f_10;
    unsigned char f_14;
};

extern unsigned char sub_11330(char *);
extern unsigned char sub_BEE18(struct Owner *, int, int);

int sub_109518(struct Object *p0)
{
    unsigned char r = 0;

    if (sub_11330(p0->f_4)) {
        int a = ((int (*)(struct Owner *, unsigned int))p0->f_10->f_0->f_58)(
            p0->f_10, p0->f_14 ? 19 : 16);
        r = sub_BEE18(p0->f_10, a, 1);
    }
    return r;
}
