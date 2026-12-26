/*
 * Target   : EU (BCES00052)
 * Symbol   : `_ZN12class_8433B0C1Eii`
 * Address  : 0x00068870 (disc)
 * Extent   : 0x00068870 .. 0x000688A4 (52 bytes, 13 instructions)
 * Callee   : `sub_10B90`, at 0x00010B90 (disc)
 * Global   : `_ZTV12class_8433B0`, at 0x008433B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A9E4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */
extern "C" void sub_10B90(void *, int, int);

class class_8433B0_base {
public:
    virtual void v() {}
    void init(int a, int b) { sub_10B90(this, a, b); }
};

class class_8433B0 : public class_8433B0_base {
public:
    virtual void v();
    class_8433B0(int a, int b);
};

class_8433B0::class_8433B0(int a, int b)
{
    init(a, b);
}
