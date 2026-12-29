/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one file.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN12class_8441D8D1Ev`
 * Address  : 0x000CB478
 * Extent   : 0x000CB478 .. 0x000CB484 (12 bytes, 3 instructions)
 * Symbol   : `_ZN12class_8441D8D0Ev`
 * Address  : 0x000CB488
 * Extent   : 0x000CB488 .. 0x000CB4BC (52 bytes, 13 instructions)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008903DC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only class_8441D8.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

class class_841820 {
public:
    virtual ~class_841820() {}
};

/* a base of class_8441D8, whose own store is dropped */
class class_8441D8_base : public class_841820 {
public:
    virtual ~class_8441D8_base() {}
};

class class_8441D8 : public class_8441D8_base {
public:
    virtual ~class_8441D8();
};

class_8441D8::~class_8441D8()
{
}
