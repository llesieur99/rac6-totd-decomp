/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x0084D100: `method_2DEDD0`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_84D10013method_2DEDD0Ev`
 * Address  : 0x002DEDD0
 * Extent   : 0x002DEDD0 .. 0x002DEDD4 (4 bytes, 1 instruction)
 * Symbol   : `_ZN12class_84D100D1Ev`, the destructor of the complete object
 * Address  : 0x002E01F0
 * Extent   : 0x002E01F0 .. 0x002E020C (28 bytes, 7 instructions)
 * Symbol   : `_ZN12class_84D100D0Ev`, the deleting destructor
 * Address  : 0x002E01A8
 * Extent   : 0x002E01A8 .. 0x002E01EC (68 bytes, 17 instructions)
 * Callee   : `_ZdlPv`, at 0x002521D8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x0089F51C, 0x0089F520 (disc),
 *            the slots of the TOC entries they read
 * Global   : `_ZTV12class_8421D8`, at 0x008421D8 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 100 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_84D100.cpp
 *     disc: match: 4 bytes at 0x2DEDD0, and its TOC entries at 0x89F51C,
 *       0x89F520
 *     disc: match: 28 bytes at 0x2E01F0, and its TOC entries at 0x89F51C,
 *       0x89F520
 *     disc: match: 68 bytes at 0x2E01A8, and its TOC entries at 0x89F51C,
 *       0x89F520
 *
 * What the code does
 * ------------------
 * `method_2DEDD0` is the third function the class's vtable names after
 * the destructors, past the end of `class_841820`'s: a method of the
 * class's own.
 *
 * It returns at once: its one instruction is the return.
 *
 * The class derives from `class_841820` through another class,
 * `class_84D100_base`, whose pointer the destructor does not store: the
 * code does not say which it is.  The destructor and those above it,
 * inline in it, each store their class's vtable pointer; the root's comes
 * last, and the compiler drops the ones before it.
 *
 * The class has a member with a destructor: the member at 0x20, of a
 * class whose inline destructor stores the vtable pointer of
 * `class_8421D8`.  A class destroys its members from the last to the
 * first, then its base.  The form is measured: with no classes of its own
 * above the class, the draft does not match (difference at 0x2E01F4).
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
 * The class's vtable is at 0x0084D100 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 16 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x2E01F0).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_84D100` and the other classes are named after the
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
 * * The form and the types.  An empty body shows neither: `void (void)`
 *   is written, and a function that takes arguments and ignores them
 *   gives the same bytes.  Which function of the sources it is - a method
 *   with nothing to do, an empty destructor, a hook - the code does not
 *   say; 463 of the accepted bodies are this one instruction.
 * * The declarations.  The classes' layouts are unknown beyond the vtable
 *   pointer and the members that have a destructor: what lies between is
 *   padding.  A method's prototype is the code's when a file gives the
 *   evidence, and `void ()` otherwise (classes.h).  The class's other
 *   methods are not declared, and the vtable the file emits, which holds
 *   only what the declarations give, is not compared.
 * * The other vtables.  `class_8421D8` and `class_8421D8_member` are
 *   declared with a key function: their vtables and destructors come from
 *   other files, not from this one.  `class_841820` and
 *   `class_84D100_base` have no virtual function but their destructors,
 *   so no key function: the file emits their vtables and destructors too,
 *   as every file that needs them does, and claims neither; the linker
 *   keeps one copy.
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

/* a base of class_84D100, whose own store is dropped */
class class_84D100_base : public class_841820 {
public:
    virtual ~class_84D100_base() {}
};

/* vtable at 0x0084D100; its key function is `method_2DEDD0`, which its file defines */
class class_84D100 : public class_84D100_base {
public:
    virtual ~class_84D100() {}
    virtual void method_2DEDD0();
    char pad_4[0x1c];
    class_8421D8_member m_20;
};

void class_84D100::method_2DEDD0()
{
}
