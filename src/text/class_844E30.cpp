/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one file.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN12class_844E30D1Ev`
 * Address  : 0x000E9948 (disc)
 * Extent   : 0x000E9948 .. 0x000E9954 (12 bytes, 3 instructions)
 * Symbol   : `_ZN12class_844E30D0Ev`
 * Address  : 0x000E9958 (disc)
 * Extent   : 0x000E9958 .. 0x000E998C (52 bytes, 13 instructions)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Global   : `_ZTV12class_8562F0`, at 0x008562F0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890AE4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only class_844E30.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

class class_8562F0 {
public:
    virtual ~class_8562F0() {}
};

/* a base of class_844E30, whose own store is dropped */
class class_844E30_base : public class_8562F0 {
public:
    virtual ~class_844E30_base() {}
};

class class_844E30 : public class_844E30_base {
public:
    virtual ~class_844E30();
};

class_844E30::~class_844E30()
{
}
