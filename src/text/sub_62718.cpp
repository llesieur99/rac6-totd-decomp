/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A leaf routine.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN12class_627180D1Ev`
 * Address  : 0x00062748 (disc)
 * Extent   : 0x00062748 .. 0x00062754 (12 bytes, 3 instructions)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A678 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_62718.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

class class_841820 {
public:
    virtual ~class_841820() {}
};

class class_627180_base : public class_841820 {
public:
    virtual ~class_627180_base() {}
};

class class_627180 : public class_627180_base {
public:
    virtual ~class_627180();
};

class_627180::~class_627180()
{
}
