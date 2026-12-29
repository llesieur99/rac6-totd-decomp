/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 1 callee.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN13object_1D1B48D1Ev`
 * Address  : 0x001D1B78 (disc)
 * Extent   : 0x001D1B78 .. 0x001D1B90 (24 bytes, 6 instructions)
 * Symbol   : `_ZN13object_1D1B48D0Ev`
 * Address  : 0x001D1BA8 (disc)
 * Extent   : 0x001D1BA8 .. 0x001D1BE8 (64 bytes, 16 instructions)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Global   : `_ZTV12class_855130`, at 0x00855130 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Global   : `_ZN12class_85513013method_46AD00Ev`, at 0x00874D60 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00894F14, 0x00894F44 (disc)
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

/* a base of class_855130, whose own store is dropped */
class class_855130_base : public class_841820 {
public:
    virtual ~class_855130_base() {}
};

class class_855130 : public class_855130_base {
public:
    virtual ~class_855130() {}
    virtual void method_46AD00();
};

/* the class is known by its destructors */
class object_1D1B48 : public class_855130 {
public:
    virtual ~object_1D1B48();
};

object_1D1B48::~object_1D1B48()
{
}
