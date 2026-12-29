/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 1 callee.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN13object_1D69C0D1Ev`
 * Address  : 0x001D69F0 (disc)
 * Extent   : 0x001D69F0 .. 0x001D6A08 (24 bytes, 6 instructions)
 * Symbol   : `_ZN13object_1D69C0D0Ev`
 * Address  : 0x001D6A20 (disc)
 * Extent   : 0x001D6A20 .. 0x001D6A60 (64 bytes, 16 instructions)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Global   : `_ZTV12class_84E958`, at 0x0084E958 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Global   : `_ZN12class_84E95813method_309A48Ev`, at 0x0086E300 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00895038, 0x00895100 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */
/* no virtual function but its destructors */
class class_841820 {
public:
    virtual ~class_841820() {}
};

/* a base of class_84E958, whose own store is dropped */
class class_84E958_base : public class_841820 {
public:
    virtual ~class_84E958_base() {}
};

class class_84E958 : public class_84E958_base {
public:
    virtual ~class_84E958() {}
    virtual void method_309A48();
};

/* the class is known by its destructors */
class object_1D69C0 : public class_84E958 {
public:
    virtual ~object_1D69C0();
};

object_1D69C0::~object_1D69C0()
{
}
