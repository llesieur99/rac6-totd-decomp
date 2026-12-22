/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x00855830: `method_47A2A0`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_85583013method_47A2A0Ev`
 * Address  : 0x0047A2A0
 * Extent   : 0x0047A2A0 .. 0x0047A2A4 (4 bytes, 1 instruction)
 * Symbol   : `_ZN12class_855830D1Ev`, the destructor of the complete object
 * Address  : 0x0047CC50
 * Extent   : 0x0047CC50 .. 0x0047CCA4 (84 bytes, 21 instructions)
 * Symbol   : `_ZN12class_855830D0Ev`, the deleting destructor
 * Address  : 0x0047CCA8
 * Extent   : 0x0047CCA8 .. 0x0047CD08 (96 bytes, 24 instructions)
 * Callee   : `_ZdlPv`, at 0x002521D8 (disc)
 * Callee   : `_ZN13object_6A11E8D1Ev`, at 0x0024F368 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A6434, 0x008A6438, 0x008A643C (disc),
 *            the slots of the TOC entries they read
 * Global   : `_ZTV12class_855830`, at 0x00855830 (disc)
 * Global   : `_ZTV12class_855130`, at 0x00855130 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Global   : `_ZN12class_85513013method_46ADB8Ev`, at 0x00874D50 (disc)
 * Global   : `_ZN12class_85513013method_46AF58Ev`, at 0x00874D60 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 184 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_855830.cpp
 *     disc: match: 4 bytes at 0x47A2A0, and its TOC entries at 0x8A6434,
 *       0x8A6438, 0x8A643C
 *     disc: match: 84 bytes at 0x47CC50, and its TOC entries at 0x8A6434,
 *       0x8A6438, 0x8A643C
 *     disc: match: 96 bytes at 0x47CCA8, and its TOC entries at 0x8A6434,
 *       0x8A6438, 0x8A643C
 *
 * What the code does
 * ------------------
 * `method_47A2A0` is the fourth function the class's vtable names after
 * the destructors, where `class_855130`'s has another: an override.
 *
 * It returns at once.
 *
 * The class derives from `class_855130`.  The destructor and those above
 * it, inline in it, each store their class's vtable pointer.  With two
 * classes or more between it and the root, the compiler leaves two
 * pointers of the classes above at the start of the object: the parent's,
 * stored through the object pointer, and the root's, `class_841820`,
 * through a copy of it the compiler zero-extends (docs/COMPILER.md, the
 * classes above a class).  The class's own store is kept: a call follows
 * it, and the routine called may read the object.
 *
 * The class has a member with a destructor: the member at 0x17C, whose
 * destructor is the routine at 0x006A11E8, called.  A class destroys its
 * members from the last to the first, then its base.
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
 * The class's vtable is at 0x00855830 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 27 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x47CC55).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_855830` and the other classes are named after the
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
 *   say.
 * * The declarations.  The classes' layouts are unknown beyond the vtable
 *   pointer and the members that have a destructor: what lies between is
 *   padding.  A method's prototype is the code's when a file gives the
 *   evidence, and `void ()` otherwise (classes.h).  The class's other
 *   methods are not declared, and the vtable the file emits, which holds
 *   only what the declarations give, is not compared.
 * * The other vtables.  `class_855130` is declared with a key function:
 *   its vtable and destructors come from other files, not from this one.
 *   `class_841820` and `class_855130_base` have no virtual function but
 *   their destructors, so no key function: the file emits their vtables
 *   and destructors too, as every file that needs them does, and claims
 *   neither; the linker keeps one copy.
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

/* vtable at 0x00855830; its key function is `method_47A2A0`, which its file defines */
class class_855830 : public class_855130 {
public:
    virtual ~class_855830() {}
    virtual void method_47A2A0();
    char pad_4[0x178];
    object_6A11E8 m_17c;
};

void class_855830::method_47A2A0()
{
}
