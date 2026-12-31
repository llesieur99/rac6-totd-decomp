/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 3 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_2022D8`
 * Address  : 0x002022D8 (disc)
 * Extent   : 0x002022D8 .. 0x00202390 (184 bytes, 46 instructions)
 * Callee   : `sub_134C0`, at 0x000134C0 (disc)
 * Callee   : `sub_10420`, at 0x00010420 (disc)
 * Callee   : `sub_10390`, at 0x00010390 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
struct Sub1fc0 {
    char pad_0[0x54];
    int f_54;
    int f_58;
};

struct Inner {
    char pad_0[0x1df1];
    unsigned char f_1df1;
    char pad_1df2[0x1fc0 - 0x1df2];
    struct Sub1fc0 f_1fc0;
};

struct Obj {
    char pad_0[0x14];
    struct Inner *f_14;
};

extern void *sub_134C0(struct Inner *);
extern int sub_10420(void *);
extern void sub_10390(void *, int, int);

void sub_2022D8(struct Obj *p0)
{
    void *c = sub_134C0(p0->f_14);
    if (sub_10420(c) == 12) {
        struct Sub1fc0 *s;
        sub_10390(c, 12, 0);
        s = &p0->f_14->f_1fc0;
        s->f_54 = 0;
        s->f_58 = 2;
    }
    p0->f_14->f_1df1 = 1;
}
}
