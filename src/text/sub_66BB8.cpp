/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of nine calls and three branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN5Actor12method_66BB8Ev`
 * Address  : 0x00066BB8 (disc)
 * Extent   : 0x00066BB8 .. 0x00066CD0 (280 bytes, 70 instructions)
 * Callee   : `sub_61D78`, at 0x00061D78 (disc)
 * Callee   : `sub_13B10`, at 0x00013B10 (disc)
 * Callee   : `sub_BBD40`, at 0x000BBD40 (disc)
 * Callee   : `sub_13870`, at 0x00013870 (disc)
 * Callee   : `sub_14180`, at 0x00014180 (disc)
 * Callee   : `sub_13D30`, at 0x00013D30 (disc)
 * Callee   : `sub_13770`, at 0x00013770 (disc)
 * Global   : `g_100292B4`, at 0x100292B4 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A904 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_66BB8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct Entry {
    char pad_0[0xC8];
    void *f_c8;
};

struct Health {
    char pad_0[0x2C];
    unsigned int f_2c;
};

struct Actor {
    char pad_0[0x14];
    Entry *moby;
    char pad_18[0x0C];
    char f_24[0x3C];
    Health health;
    char pad_90[0x90];
    int f_120;
    char pad_124[0x14];
    unsigned char f_138;

    void method_66BB8();
};

extern "C" {
extern const unsigned int g_100292B4;
extern void sub_61D78(Actor *);
extern void sub_13B10(char *);
extern void sub_BBD40(Health *, float, int);
extern void sub_13870(void *, unsigned long long, int);
extern void *sub_14180(void *);
extern void *sub_13D30(void *, int);
extern void sub_13770(void *, int);
}

static inline void setup_c8(Entry *m, unsigned int tag)
{
    if (m->f_c8)
        sub_13870(m->f_c8, tag, 0);
    if (sub_14180(m->f_c8) && !sub_13D30(sub_14180(m->f_c8), 0))
        sub_13770(sub_14180(m->f_c8), -1);
}

void Actor::method_66BB8()
{
    sub_61D78(this);
    sub_13B10(f_24);
    Health *h = (Health *)((char *)this + 0x60);
    sub_BBD40(h, 1.0f, 0);
    health.f_2c = -1;
    h->f_2c &= ~2u;
    setup_c8(moby, g_100292B4);
    f_138 = 1;
    f_120 = 0;
}
