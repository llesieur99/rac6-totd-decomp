/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN12class_651380D0Ev`
 * Address  : 0x00065168 (disc)
 * Extent   : 0x00065168 .. 0x000651A8 (64 bytes, 16 instructions)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Global   : `_ZTV12class_842720`, at 0x00842720 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A7FC, 0x0088A800 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_65138.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

class class_841820 {
public:
    virtual ~class_841820() {}
};

class class_651380_b1 : public class_841820 {
public:
    virtual ~class_651380_b1() {}
};

class class_842720 : public class_651380_b1 {
public:
    virtual ~class_842720() {}
};

class class_651380 : public class_842720 {
public:
    virtual ~class_651380();
};

class_651380::~class_651380()
{
}
