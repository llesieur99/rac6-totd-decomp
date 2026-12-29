/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The destructors of the class whose vtable is at 0x00843B90: both store
 * the vtable pointer of the root class, and the deleting one frees the
 * object.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN12class_843B90D1Ev`
 * Address  : 0x0007ACD8 (disc)
 * Extent   : 0x0007ACD8 .. 0x0007ACE4 (12 bytes, 3 instructions)
 * Symbol   : `_ZN12class_843B90D0Ev`
 * Address  : 0x0007AD00 (disc)
 * Extent   : 0x0007AD00 .. 0x0007AD34 (52 bytes, 13 instructions)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088B06C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only class_843B90.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

class class_841820 {
public:
    virtual ~class_841820() {}
};

/* a base of class_843B90, whose own store is dropped */
class class_843B90_base : public class_841820 {
public:
    virtual ~class_843B90_base() {}
};

class class_843B90 : public class_843B90_base {
public:
    virtual ~class_843B90();
};

class_843B90::~class_843B90()
{
}
