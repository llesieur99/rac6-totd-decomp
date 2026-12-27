/*
 * Target   : EU (BCES00052)
 * Address  : 0x00181FD0 (disc)
 * Extent   : 0x00181FD0 .. 0x001820B8 (232 bytes, 58 instructions)
 * Callee   : `sub_C1128`, at 0x000C1128 (disc)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

struct Part {
    char pad_0[0x79];
    unsigned char f_79;
};
struct Moby {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2E];
    struct Part *f_80;
    char pad_84[4];
    struct Part *f_88;
};
struct Actor {
    char pad_0[0x14];
    struct Moby *moby;
    char pad_18[0x880 - 0x18];
    _Bool f_880;
};

extern void sub_C1128(struct Actor *);
extern void sub_10350(struct Part *, struct Part *);
extern void sub_116A0(struct Moby *, int);

void sub_181FD0(struct Actor *a)
{
    sub_C1128(a);
    if (a->f_880) {
        struct Moby *m = a->moby;
        if (m->f_50 != 0xFFFF) {
            struct Part *p = m->f_80;
            struct Part *q = m->f_88;
            sub_10350(p, q);
            if (p != 0) {
                p->f_79 &= 0xF7;
            }
            if (q != 0) {
                q->f_79 &= 0xF7;
            }
        }
        sub_116A0(a->moby, 0);
    }
}
