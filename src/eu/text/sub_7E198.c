/*
 * Target   : EU (BCES00052)
 * Address  : 0x0007E198 (disc)
 * Extent   : 0x0007E198 .. 0x0007E248 (176 bytes, 44 instructions)
 * Callee   : `sub_129C0`, at 0x000129C0 (disc)
 * Callee   : `sub_7DB40`, at 0x0007DB40 (disc)
 * Callee   : `sub_827CB8`, at 0x00827CB8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088B1D4, 0x0088B1D8, 0x0088B1DC (disc)
 * Global   : `g_1036BBFC`, at 0x1036BBFC (disc)
 * Function : `sub_7E8C8`, at 0x0007E8C8 (disc), its descriptor at 0x0085CBF8
 * Function : `sub_7E980`, at 0x0007E980 (disc), its descriptor at 0x0085CC08
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

struct sub_7E198_l0 {
    unsigned int f_0;
    void (*f_4)(void);
    unsigned int f_8;
    void (*f_c)(void);
    char pad_10[16];
    unsigned int f_20;
    unsigned int f_24;
    char pad_28[8];
};

extern unsigned int g_1036BBFC;
extern void sub_7E980(void);
extern void sub_7E8C8(void);
extern __attribute__((visibility("hidden"))) void sub_7DB40(void *);
extern int sub_129C0(void *);
extern void *sub_827CB8(void *, int, int);

void sub_7E198(void *p)
{
    struct sub_7E198_l0 l0;
    if (g_1036BBFC == 9) {
        sub_7DB40(p);
        return;
    }
    sub_827CB8(&l0, 0, 0x30);
    l0.f_20 = 9;
    l0.f_24 = 2;
    l0.f_4 = sub_7E980;
    l0.f_c = sub_7E8C8;
    l0.f_8 = 0;
    l0.f_0 = 0;
    sub_129C0(&l0);
}
