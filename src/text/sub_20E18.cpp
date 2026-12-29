/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one file.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `_ZN12class_020E18D0Ev`
 * Address  : 0x00020E18 (disc)
 * Extent   : 0x00020E18 .. 0x00020E74 (92 bytes, 23 instructions)
 * Symbol   : `_ZN12class_020E18D1Ev`
 * Address  : 0x00020E78 (disc)
 * Extent   : 0x00020E78 .. 0x00020EC8 (80 bytes, 20 instructions)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Callee   : `_ZN13object_010A10D1Ev`, at 0x00010A10 (disc)
 * Callee   : `_ZN13object_013DC0D1Ev`, at 0x00013DC0 (disc)
 * Global   : `_ZTV12class_8569F8`, at 0x008569F8 (disc)
 * Global   : `_ZN12class_8569F813method_87E858Ev`, at 0x0087E858 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x008883CC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_20E18.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

struct object_010A10 { ~object_010A10(); };
struct object_013DC0 { ~object_013DC0(); };
struct class_8569F8 {
    virtual ~class_8569F8() {}
    virtual void method_87E858();
    char pad[40];
    object_010A10 m_2c;
    char gap[131];
    object_013DC0 m_b0;
};
struct class_020E18 : class_8569F8 {
    virtual ~class_020E18();
};
class_020E18::~class_020E18() {}
