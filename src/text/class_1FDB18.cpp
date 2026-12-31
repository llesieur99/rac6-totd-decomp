/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 1 callee.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN12class_1FDB18D0Ev`
 * Address  : 0x001FDB18 (disc)
 * Extent   : 0x001FDB18 .. 0x001FDB58 (64 bytes, 16 instructions)
 * Symbol   : `_ZN12class_1FDB18D1Ev`
 * Address  : 0x001FDB58 (disc)
 * Extent   : 0x001FDB58 .. 0x001FDB70 (24 bytes, 6 instructions)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Global   : `_ZTV12class_84A480`, at 0x0084A480 (disc)
 * Global   : `_ZTV12class_8562F0`, at 0x008562F0 (disc)
 * Global   : `_ZN12class_84A48010key_84A480Ev`, at 0x00866500 (disc)
 * Global   : `_ZN12class_8562F010key_8562F0Ev`, at 0x0087B580 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00895CC8, 0x00895CCC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

class class_8562F0 {
public:
    virtual ~class_8562F0() {}
    virtual void key_8562F0();
};

class class_84A480_base : public class_8562F0 {
public:
    virtual ~class_84A480_base() {}
};

class class_84A480 : public class_84A480_base {
public:
    virtual ~class_84A480() {}
    virtual void key_84A480();
};

class class_1FDB18 : public class_84A480 {
public:
    virtual ~class_1FDB18();
};

class_1FDB18::~class_1FDB18()
{
}
