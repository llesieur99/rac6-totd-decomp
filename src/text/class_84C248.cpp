/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The destructors of the class whose vtable is at 0x0084C248: the
 * destructor of the complete object, and the deleting destructor, which
 * does the same and frees the object.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_84C248D1Ev`, the destructor of the complete object
 * Address  : 0x002562B0
 * Extent   : 0x002562B0 .. 0x00256390 (224 bytes, 56 instructions)
 * Symbol   : `_ZN12class_84C248D0Ev`, the deleting destructor
 * Address  : 0x002561A0
 * Extent   : 0x002561A0 .. 0x002562B0 (272 bytes, 68 instructions)
 * Callee   : `_ZdlPv`, at 0x002521D8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008980F8 (disc), the TOC entry they read
 * Global   : `_ZTV12class_8567F0`, at 0x008567F0 (disc)
 * Global   : `_ZN12class_8567F013method_65C868Ev`, at 0x0087D2F0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 496 bytes of
 *            the two functions are reproduced at their addresses, and the
 *            linked TOC entry holds what the disc's holds at its slot.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_84C248.cpp
 *     disc: match: 224 bytes at 0x2562B0, and its TOC entries at 0x8980F8
 *     disc: match: 272 bytes at 0x2561A0, and its TOC entries at 0x8980F8
 *
 * What the code does
 * ------------------
 * The class derives from `class_8567F0`.  The destructor and those above
 * it, inline in it, each store their class's vtable pointer; the root's
 * comes last, and the compiler drops the ones before it.
 *
 * The class has 13 members with a destructor: the 13 members at 0x6C,
 * 0x118, 0x1C4, 0x270, 0x31C, 0x3C8, 0x474, 0x520, 0x5CC, 0x678, 0x724,
 * 0x7D0 and 0x83C, of a class whose inline destructor stores the vtable
 * pointer of `class_8567F0`.  A class destroys its members from the last
 * to the first, then its base.
 *
 * The deleting destructor does the same as the other, then hands the
 * object to `operator delete`, at 0x005A6678, through the stub at
 * 0x002521D8: `operator delete` has a TOC of its own, and `r2` is
 * restored after the call.
 *
 * The extent
 * ----------
 * Each start is in the module descriptor and in the class's vtable; each
 * extent ends with the function's last instruction, and every byte of it
 * is compared.
 *
 * The class
 * ---------
 * The class's vtable is at 0x0084C248 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 14 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x2562CC).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_84C248` and the other classes are named after the
 *   addresses of their vtables on the disc; a name ending in `_base` or
 *   `_base2` stands for a class only the code's form shows, `_member` or
 *   `_held` for the class of a member, `object_` and an address for a
 *   class known by its destructor, `method_` and an address names the
 *   method whose code is there.  They are aliases, and the symbols the
 *   gate places are their mangled forms.
 * * The declarations.  The classes' layouts are unknown beyond the vtable
 *   pointer and the members that have a destructor: what lies between is
 *   padding.  A method's prototype is the code's when a file gives the
 *   evidence, and `void ()` otherwise (classes.h).  The class's other
 *   methods are not declared, and the vtable the file emits, which holds
 *   only what the declarations give, is not compared.
 * * The other vtables.  `class_8567F0`, `class_8567F0_member` and
 *   `class_8567F0_holder6C` are declared with a key function: their
 *   vtables and destructors come from other files, not from this one.
 * * The other destructor.  The compiler also emits the destructor of the
 *   base object, the same code as the complete object's under another
 *   symbol; the disc keeps one copy, and only the complete object's is
 *   claimed.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

#include "classes.h"

class class_84C248 : public class_8567F0 {
public:
    virtual ~class_84C248();
    char pad_4[0x68];
    class_8567F0_member m_6c;
    char pad_70[0xa8];
    class_8567F0_member m_118;
    char pad_11c[0xa8];
    class_8567F0_member m_1c4;
    char pad_1c8[0xa8];
    class_8567F0_member m_270;
    char pad_274[0xa8];
    class_8567F0_member m_31c;
    char pad_320[0xa8];
    class_8567F0_member m_3c8;
    char pad_3cc[0xa8];
    class_8567F0_member m_474;
    char pad_478[0xa8];
    class_8567F0_member m_520;
    char pad_524[0xa8];
    class_8567F0_member m_5cc;
    char pad_5d0[0xa8];
    class_8567F0_member m_678;
    char pad_67c[0xa8];
    class_8567F0_member m_724;
    char pad_728[0xa8];
    class_8567F0_holder6C m_7d0;
};

class_84C248::~class_84C248()
{
}
