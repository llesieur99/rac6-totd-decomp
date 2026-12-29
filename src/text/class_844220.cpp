/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one file.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN12class_844220D1Ev`
 * Address  : 0x000CBBA8
 * Extent   : 0x000CBBA8 .. 0x000CBBB4 (12 bytes, 3 instructions)
 * Symbol   : `_ZN12class_844220D0Ev`
 * Address  : 0x000CBBB8
 * Extent   : 0x000CBBB8 .. 0x000CBBEC (52 bytes, 13 instructions)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008903F4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only class_844220.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

class class_841820 {
public:
    virtual ~class_841820() {}
};

/* a base of class_844220, whose own store is dropped */
class class_844220_base : public class_841820 {
public:
    virtual ~class_844220_base() {}
};

class class_844220 : public class_844220_base {
public:
    virtual ~class_844220();
};

class_844220::~class_844220()
{
}
