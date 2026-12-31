/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: one calls the other as a routine of
 * its own file, and the compiler makes the call so only when it has both.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1FAB80`
 * Address  : 0x001FAB80 (disc)
 * Extent   : 0x001FAB80 .. 0x001FAC7C (252 bytes, 63 instructions)
 * Symbol   : `sub_1FAC80`
 * Address  : 0x001FAC80 (disc)
 * Extent   : 0x001FAC80 .. 0x001FAC84 (4 bytes, 1 instructions)
 * Callee   : `sub_10340`, at 0x00010340 (disc)
 * Callee   : `sub_10500`, at 0x00010500 (disc)
 * Callee   : `sub_10A40`, at 0x00010A40 (disc)
 * Callee   : `sub_10DB0`, at 0x00010DB0 (disc)
 * Callee   : `sub_12F00`, at 0x00012F00 (disc)
 * Callee   : `sub_13850`, at 0x00013850 (disc)
 * Callee   : `sub_13C40`, at 0x00013C40 (disc)
 * Global   : `g_106EE894`, at 0x106EE894 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00895BD8, 0x00895BDC, 0x00895BE0, 0x00895BE4, 0x00895BE8 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * The two were matched on the European disc, BCES00052 v01.00, and have
 * the disc's addresses here; the gate has not been run on them on the
 * US disc.
 * The names, the types and the layouts are inferences.
 */

extern "C" {
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec_1FAB80;

struct Self {
    char pad_0[0xA0];
    Vec_1FAB80 from;
    Vec_1FAB80 to;
};

extern char g_106EE894[];
extern void sub_13C40(void);
extern void sub_10500(unsigned int);
extern void sub_10A40(int);
extern char *sub_13850(char *, short);
extern void sub_10340(char *);
extern void sub_12F00(Vec_1FAB80 *, Vec_1FAB80 *, float, float, int);
extern void sub_10DB0(Vec_1FAB80 *, float, float, float);

void sub_1FAB80(struct Self *self)
{
    sub_13C40();
    Vec_1FAB80 from = self->from;
    Vec_1FAB80 to = self->to;
    sub_10500(0xAF0000FF);
    sub_10A40(9);
    sub_10340(sub_13850(g_106EE894, 51));
    sub_12F00(&from, &to, 0.05f, 0.015f, 0);
    sub_10500(0xFFFFFFFF);
    sub_10340(sub_13850(g_106EE894, 1));
    sub_10DB0(&self->to, 0.0f, 0.3f, 0.3f);
}
}

extern "C" {
void sub_1FAC80(struct Self *self)
{
    sub_1FAB80(self);
}
}
