/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 1 callee.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN13object_203598D0Ev`
 * Address  : 0x002035C8 (disc)
 * Extent   : 0x002035C8 .. 0x00203608 (64 bytes, 16 instructions)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00895F24, 0x00895F28 (disc)
 * Global   : `_ZTV12class_84BED8`, at 0x0084BED8 (disc)
 * Global   : `_ZTV12class_8562F0`, at 0x008562F0 (disc)
 * Global   : `_ZN12class_84BED83keyEv`, at 0x00868EE0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti -fno-exceptions -ffunction-sections
 *
 * Ratchet & Clank Future: Tools of Destruction (PS3, EU BCES00052)
 * Deleting destructor storing parent and root vtable pointers and freeing
 * the object via operator delete.
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

class class_8562F0 {
public:
    virtual ~class_8562F0() {}
    virtual void key();
};

class class_84BED8_base : public class_8562F0 {
public:
    virtual ~class_84BED8_base() {}
    virtual void key();
};

class class_84BED8 : public class_84BED8_base {
public:
    virtual ~class_84BED8() {}
    virtual void key();
};

class object_203598 : public class_84BED8 {
public:
    virtual ~object_203598();
};

object_203598::~object_203598()
{
}
