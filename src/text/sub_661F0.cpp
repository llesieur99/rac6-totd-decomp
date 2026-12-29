/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN12class_661F00D0Ev`
 * Address  : 0x00066220 (disc)
 * Extent   : 0x00066220 .. 0x00066260 (64 bytes, 16 instructions)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Global   : `_ZTV12class_842720`, at 0x00842720 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A880, 0x0088A884 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_661F0.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

class class_841820 {
public:
    virtual ~class_841820() {}
};

class class_661F00_b1 : public class_841820 {
public:
    virtual ~class_661F00_b1() {}
};

class class_842720 : public class_661F00_b1 {
public:
    virtual ~class_842720() {}
};

class class_661F00 : public class_842720 {
public:
    virtual ~class_661F00();
};

class_661F00::~class_661F00()
{
}
