/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x00856680: `method_641E30`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_85668013method_641E30Ev`
 * Address  : 0x00641E30
 * Extent   : 0x00641E30 .. 0x00641E3C (12 bytes, 3 instructions)
 * Symbol   : `_ZN12class_856680D1Ev`, the destructor of the complete object
 * Address  : 0x00641EB0
 * Extent   : 0x00641EB0 .. 0x00641F28 (120 bytes, 30 instructions)
 * Symbol   : `_ZN12class_856680D0Ev`, the deleting destructor
 * Address  : 0x00641F28
 * Extent   : 0x00641F28 .. 0x00641FAC (132 bytes, 33 instructions)
 * Callee   : `_ZdlPv`, at 0x005A6678 (disc)
 * Callee   : `_ZN13object_6AAE68D1Ev`, at 0x006AAE68 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A99B4, 0x008A99B8, 0x008A99BC (disc),
 *            the slots of the TOC entries they read
 * Global   : `_ZTV12class_856680`, at 0x00856680 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 264 bytes of
 *            the three functions are reproduced at their addresses, and
 *            the linked TOC entries hold what the disc's hold at their
 *            slots.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_856680.cpp
 *     disc: match: 12 bytes at 0x641E30, and its TOC entries at 0x8A99B4,
 *       0x8A99B8, 0x8A99BC
 *     disc: match: 120 bytes at 0x641EB0, and its TOC entries at 0x8A99B4,
 *       0x8A99B8, 0x8A99BC
 *     disc: match: 132 bytes at 0x641F28, and its TOC entries at 0x8A99B4,
 *       0x8A99B8, 0x8A99BC
 *
 * What the code does
 * ------------------
 * `method_641E30` is the first function the class's vtable names after
 * the destructors, past the end of `class_841820`'s: a method of the
 * class's own.
 *
 * It writes the float constant 100000.0 into the float field at 0xC of
 * the object its first argument points to.  Its first argument is the
 * object, which the body keeps as `p0`.
 *
 * The class derives from `class_841820` through another class,
 * `class_856680_base`, whose pointer the destructor does not store: the
 * code does not say which it is.  The destructor and those above it,
 * inline in it, each store their class's vtable pointer; the root's comes
 * last.  The class's own store is kept too: a call follows it, and the
 * routine called may read the object.
 *
 * The class has four members with a destructor: the four members at 0x14,
 * 0x34, 0x54 and 0x74, whose destructor is the routine at 0x006AAE68,
 * called.  A class destroys its members from the last to the first, then
 * its base.  The form is measured: with no classes of its own above the
 * class, the draft does not match (difference at 0x641EB5).
 *
 * The deleting destructor does the same as the other, then hands the
 * object to `operator delete`, at 0x005A6678, in the same TOC group, so
 * the call is followed by a `nop`.
 *
 * The extent
 * ----------
 * Each start is in the module descriptor and in the class's vtable; each
 * extent ends with the function's last instruction, and every byte of it
 * is compared.
 *
 * The class
 * ---------
 * The class's vtable is at 0x00856680 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 12 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x641EB4).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_856680` and the other classes are named after the
 *   addresses of their vtables on the disc; a name ending in `_base` or
 *   `_base2` stands for a class only the code's form shows, `_member` or
 *   `_held` for the class of a member, `object_` and an address for a
 *   class known by its destructor, `method_` and an address names the
 *   method whose code is there.  They are aliases, and the symbols the
 *   gate places are their mangled forms.
 * * The method.  The file that defines a class's key function - its first
 *   virtual function that is not inline - emits the class's vtable and
 *   its inline destructors.  Which of the class's methods that is, the
 *   code does not say: this one is declared first.
 * * The types.  The widths of the loads and stores are the code's; `char
 *   *` is written for the pointers, and a pointer and a 32-bit integer
 *   often give the same bytes.  The objects' layouts are unknown, so the
 *   fields are reached by their offsets.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The declarations.  The classes' layouts are unknown beyond the vtable
 *   pointer and the members that have a destructor: what lies between is
 *   padding.  A method's prototype is the code's when a file gives the
 *   evidence, and `void ()` otherwise (classes.h).  The class's other
 *   methods are not declared, and the vtable the file emits, which holds
 *   only what the declarations give, is not compared.
 * * The other vtables.  `class_841820` and `class_856680_base` have no
 *   virtual function but their destructors, so no key function: the file
 *   emits their vtables and destructors too, as every file that needs
 *   them does, and claims neither; the linker keeps one copy.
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

/* a base of class_856680, whose own store is dropped */
class class_856680_base : public class_841820 {
public:
    virtual ~class_856680_base() {}
};

/* vtable at 0x00856680; its key function is `method_641E30`, which its file defines */
class class_856680 : public class_856680_base {
public:
    virtual ~class_856680() {}
    virtual void method_641E30();
    char pad_4[0x10];
    object_6AAE68 m_14;
    char pad_15[0x1f];
    object_6AAE68 m_34;
    char pad_35[0x1f];
    object_6AAE68 m_54;
    char pad_55[0x1f];
    object_6AAE68 m_74;
};

void class_856680::method_641E30()
{
    char *p0 = (char *)this;
    *(float *)(p0 + 0xC) = 100000.0f;
}
