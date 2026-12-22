/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x0084C798: `method_264FA8`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_84C79813method_264FA8Ev`
 * Address  : 0x00264FA8
 * Extent   : 0x00264FA8 .. 0x00264FC4 (28 bytes, 7 instructions)
 * Symbol   : `_ZN12class_84C798D1Ev`, the destructor of the complete object
 * Address  : 0x002653E0
 * Extent   : 0x002653E0 .. 0x002653F8 (24 bytes, 6 instructions)
 * Symbol   : `_ZN12class_84C798D0Ev`, the deleting destructor
 * Address  : 0x002653F8
 * Extent   : 0x002653F8 .. 0x00265438 (64 bytes, 16 instructions)
 * Callee   : `_ZdlPv`, at 0x002521D8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x0089879C, 0x008987CC (disc),
 *            the slots of the TOC entries they read
 * Global   : `_ZTV12class_8567F0`, at 0x008567F0 (disc)
 * Global   : `_ZN12class_8567F013method_65C868Ev`, at 0x0087D2F0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 116 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_84C798.cpp
 *     disc: match: 28 bytes at 0x264FA8, and its TOC entries at 0x89879C,
 *       0x8987CC
 *     disc: match: 24 bytes at 0x2653E0, and its TOC entries at 0x89879C,
 *       0x8987CC
 *     disc: match: 64 bytes at 0x2653F8, and its TOC entries at 0x89879C,
 *       0x8987CC
 *
 * What the code does
 * ------------------
 * `method_264FA8` is the fifth function the class's vtable names after
 * the destructors, where `class_8567F0`'s has another: an override.
 *
 * It writes 0 into the 32-bit field at 0x118 of the object its first
 * argument points to; it writes the float constant 6.0 into the float
 * field at 0x11C of the object its first argument points to; it writes 1
 * into the byte at 0x120 of the object its first argument points to.  Its
 * first argument is the object, which the body keeps as `p0`.
 *
 * The class derives from `class_8567F0`.  The destructor and those above
 * it, inline in it, each store their class's vtable pointer; the root's
 * comes last, and the compiler drops the ones before it.
 *
 * The class has a member with a destructor: the member at 0x6C, of a
 * class whose inline destructor stores the vtable pointer of
 * `class_8567F0`.  A class destroys its members from the last to the
 * first, then its base.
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
 * The class's vtable is at 0x0084C798 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 15 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x264FA8).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_84C798` and the other classes are named after the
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The declarations.  The classes' layouts are unknown beyond the vtable
 *   pointer and the members that have a destructor: what lies between is
 *   padding.  A method's prototype is the code's when a file gives the
 *   evidence, and `void ()` otherwise (classes.h).  The class's other
 *   methods are not declared, and the vtable the file emits, which holds
 *   only what the declarations give, is not compared.
 * * The other vtables.  `class_8567F0` and `class_8567F0_member` are
 *   declared with a key function: their vtables and destructors come from
 *   other files, not from this one.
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

/* vtable at 0x0084C798; its key function is `method_264FA8`, which its file defines */
class class_84C798 : public class_8567F0 {
public:
    virtual ~class_84C798() {}
    virtual void method_264FA8();
    char pad_4[0x68];
    class_8567F0_member m_6c;
};

void class_84C798::method_264FA8()
{
    char *p0 = (char *)this;
    *(float *)(p0 + 0x11C) = 6.0f;
    *(unsigned int *)(p0 + 0x118) = 0;
    *(unsigned char *)(p0 + 0x120) = 1;
}
