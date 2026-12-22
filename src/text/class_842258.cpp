/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x00842258: `method_4D8F0`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_84225812method_4D8F0Ev`
 * Address  : 0x0004D8F0
 * Extent   : 0x0004D8F0 .. 0x0004D8F4 (4 bytes, 1 instruction)
 * Symbol   : `_ZN12class_842258D1Ev`, the destructor of the complete object
 * Address  : 0x00056F50
 * Extent   : 0x00056F50 .. 0x00057004 (180 bytes, 45 instructions)
 * Symbol   : `_ZN12class_842258D0Ev`, the deleting destructor
 * Address  : 0x00056E90
 * Extent   : 0x00056E90 .. 0x00056F50 (192 bytes, 48 instructions)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Callee   : `_ZN13object_63FFF0D1Ev`, at 0x00010A10 (disc)
 * Callee   : `_ZN13object_6A11E8D1Ev`, at 0x00013DC0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x0088A14C, 0x0088A150, 0x0088A1C4, 0x0088A23C,
 *            0x0088A240 (disc),
 *            the slots of the TOC entries they read
 * Global   : `_ZTV12class_842258`, at 0x00842258 (disc)
 * Global   : `_ZTV12class_8421D8`, at 0x008421D8 (disc)
 * Global   : `_ZTV12class_8569F8`, at 0x008569F8 (disc)
 * Global   : `_ZTV12class_8420B8`, at 0x008420B8 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Global   : `_ZN12class_8420B812method_3A558Ev`, at 0x0085AD48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 376 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_842258.cpp
 *     disc: match: 4 bytes at 0x4D8F0, and its TOC entries at 0x88A14C,
 *       0x88A150, 0x88A1C4, 0x88A23C, 0x88A240
 *     disc: match: 180 bytes at 0x56F50, and its TOC entries at 0x88A14C,
 *       0x88A150, 0x88A1C4, 0x88A23C, 0x88A240
 *     disc: match: 192 bytes at 0x56E90, and its TOC entries at 0x88A14C,
 *       0x88A150, 0x88A1C4, 0x88A23C, 0x88A240
 *
 * What the code does
 * ------------------
 * `method_4D8F0` is the fourth function the class's vtable names after
 * the destructors, where `class_8420B8`'s has another: an override.
 *
 * It returns at once: its one instruction is the return.
 *
 * The class derives from `class_8420B8`.  The destructor and those above
 * it, inline in it, each store their class's vtable pointer.  With two
 * classes or more between it and the root, the compiler leaves two
 * pointers of the classes above at the start of the object: the parent's,
 * stored through the object pointer, and the root's, `class_841820`,
 * through a copy of it the compiler zero-extends (docs/COMPILER.md, the
 * classes above a class).  The class's own store is kept: a call follows
 * it, and the routine called may read the object.
 *
 * The class has five members with a destructor: the member at 0x370, of a
 * class whose inline destructor stores the vtable pointer of
 * `class_8569F8`; the member at 0x5D0, of a class whose inline destructor
 * stores the vtable pointer of `class_8421D8`; the three members at
 * 0x5A0, 0x5AC and 0x5B8, whose destructor is the routine at 0x006A11E8,
 * called.  A class destroys its members from the last to the first, then
 * its base.  The form is measured: with each member of a class one below
 * that one, the draft does not match (difference at 0x56EDD).
 *
 * The deleting destructor does the same as the other, then hands the
 * object to `operator delete`, at 0x005A6678, through the stub at
 * 0x00013D20: `operator delete` has a TOC of its own, and `r2` is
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
 * The class's vtable is at 0x00842258 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 21 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x56F50).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_842258` and the other classes are named after the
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
 * * The other vtables.  `class_8420B8`, `class_8569F8`,
 *   `class_8569F8_member`, `class_8569F8_member2`, `class_8421D8` and
 *   `class_8421D8_member` are declared with a key function: their vtables
 *   and destructors come from other files, not from this one.
 *   `class_841820` and `class_8420B8_base` have no virtual function but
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

/* vtable at 0x00842258; its key function is `method_4D8F0`, which its file defines */
class class_842258 : public class_8420B8 {
public:
    virtual ~class_842258() {}
    virtual void method_4D8F0();
    char pad_4[0x36c];
    class_8569F8_member2 m_370;
    char pad_424[0x17c];
    object_6A11E8 m_5a0;
    char pad_5a1[0xb];
    object_6A11E8 m_5ac;
    char pad_5ad[0xb];
    object_6A11E8 m_5b8;
    char pad_5b9[0x17];
    class_8421D8_member m_5d0;
};

void class_842258::method_4D8F0()
{
}
