/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 1 callee.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN13object_208E60D0Ev`
 * Address  : 0x00208E90 (disc)
 * Extent   : 0x00208E90 .. 0x00208ED0 (64 bytes, 16 instructions)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00896220, 0x00896224 (disc)
 * Global   : `_ZTV12class_84AA30`, at 0x0084AA30 (disc)
 * Global   : `_ZTV12class_8562F0`, at 0x008562F0 (disc)
 * Global   : `_ZN12class_84AA303keyEv`, at 0x00866F80 (disc)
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

class class_84AA30_base3 : public class_8562F0 {
public:
    virtual ~class_84AA30_base3() {}
    virtual void key();
};

class class_84AA30_base2 : public class_84AA30_base3 {
public:
    virtual ~class_84AA30_base2() {}
    virtual void key();
};

class class_84AA30_base : public class_84AA30_base2 {
public:
    virtual ~class_84AA30_base() {}
    virtual void key();
};

class class_84AA30 : public class_84AA30_base {
public:
    virtual ~class_84AA30() {}
    virtual void key();
};

class object_208E60 : public class_84AA30 {
public:
    virtual ~object_208E60();
};

object_208E60::~object_208E60()
{
}
