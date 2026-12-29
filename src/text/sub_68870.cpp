/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN12class_8433B0C1Eii`
 * Address  : 0x000688A0 (disc)
 * Extent   : 0x000688A0 .. 0x000688D4 (52 bytes, 13 instructions)
 * Callee   : `sub_10B90`, at 0x00010B90 (disc)
 * Global   : `_ZTV12class_8433B0`, at 0x008433B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A9E4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_68870.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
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
