/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: one calls the other as a routine of
 * its own file, and the compiler makes the call so only when it has both.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1A6E20`
 * Address  : 0x001A6E20 (disc)
 * Extent   : 0x001A6E20 .. 0x001A6E98 (120 bytes, 30 instructions)
 * Symbol   : `sub_1A6E98`
 * Address  : 0x001A6E98 (disc)
 * Extent   : 0x001A6E98 .. 0x001A6FB0 (280 bytes, 70 instructions)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_116A0`, at 0x000116A0 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_C1158`, at 0x000C1158 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * `sub_1A6E98` was matched on the European disc, BCES00052 v01.00, and has
 * the disc's address here.  `sub_1A6E20` matched the disc in a file of its
 * own; the two were matched together on the European disc, and the gate
 * has not been run on this file on the US disc.
 * The names, the types and the layouts are inferences.
 */

typedef struct {
    char pad[0x79];
    unsigned char flags;
} Node;

typedef struct {
    char pad[0x50];
    unsigned short f_50;
    char pad52[0x80 - 0x52];
    Node *p1;
    char pad84[4];
    Node *p2;
} Inner;

typedef struct {
    char pad[0x14];
    Inner *inner;
    char pad18[0x898 - 0x18];
    unsigned int f_898;
    char pad89c[0x8c6 - 0x89c];
    unsigned short active;
} Obj;

struct sub_1A6E20_l0 {
    unsigned int f_0;
    char pad_4[12];
};
struct sub_1A6E20_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f[1];
};

extern "C" {
extern void sub_11070(struct sub_1A6E20_l0 *, void *);
extern void sub_137E0(void *, int);
}

extern "C" void sub_1A6E20(Obj *s)
{
    struct sub_1A6E20_l0 l0;
    struct sub_1A6E20_l1 l1;
    sub_137E0(&l1, 0x3E);
    l1.f_7e = 1;
    l1.f_0 = (unsigned int)s->inner;
    l1.f_64 = 1;
    sub_11070(&l0, &l1);
    s->f_898 = l0.f_0;
}

extern "C" {

extern void sub_10350(Node *, Node *);
extern void sub_116A0(Inner *, int);
extern void sub_C1158(Obj *);

void sub_1A6E98(Obj *s)
{
    if (s->active) {
        if (s->inner->f_50 != 0xffff) {
            Node *p1 = s->inner->p1;
            Node *p2 = s->inner->p2;
            sub_10350(p1, p2);
            if (p1)
                p1->flags &= ~8;
            if (p2)
                p2->flags &= ~8;
        }
        sub_116A0(s->inner, 0);
        return;
    }
    sub_C1158(s);
    sub_1A6E20(s);
}
}
