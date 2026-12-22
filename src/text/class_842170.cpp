/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x00842170: `method_3E640`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_84217012method_3E640Ev`
 * Address  : 0x0003E640
 * Extent   : 0x0003E640 .. 0x0003E684 (68 bytes, 17 instructions)
 * Symbol   : `_ZN12class_842170D1Ev`, the destructor of the complete object
 * Address  : 0x00043EF0
 * Extent   : 0x00043EF0 .. 0x00043F18 (40 bytes, 10 instructions)
 * Symbol   : `_ZN12class_842170D0Ev`, the deleting destructor
 * Address  : 0x00043EA0
 * Extent   : 0x00043EA0 .. 0x00043EF0 (80 bytes, 20 instructions)
 * Callee   : `sub_13AE0`, at 0x00013AE0 (disc)
 * Callee   : `sub_68070`, at 0x00068070 (disc)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00889F18, 0x00889F1C, 0x00889F20 (disc),
 *            the slots of the TOC entries they read
 * Global   : `_ZTV12class_8421D8`, at 0x008421D8 (disc)
 * Global   : `_ZTV12class_8420B8`, at 0x008420B8 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Global   : `_ZN12class_8420B812method_3A558Ev`, at 0x0085AD48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 188 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_842170.cpp
 *     disc: match: 68 bytes at 0x3E640, and its TOC entries at 0x889F18,
 *       0x889F1C, 0x889F20
 *     disc: match: 40 bytes at 0x43EF0, and its TOC entries at 0x889F18,
 *       0x889F1C, 0x889F20
 *     disc: match: 80 bytes at 0x43EA0, and its TOC entries at 0x889F18,
 *       0x889F1C, 0x889F20
 *
 * What the code does
 * ------------------
 * `method_3E640` is the fifth function the class's vtable names after the
 * destructors, where `class_8420B8`'s has another: an override.
 *
 * It calls `sub_68070` and passes it the address 0x3E0 bytes into its
 * first argument. It then calls `sub_13AE0` and passes it its first
 * argument.  Its first argument is the object, which the body keeps as
 * `p0`.
 *
 * The class derives from `class_8420B8`.  The destructor and those above
 * it, inline in it, each store their class's vtable pointer.  With two
 * classes or more between it and the root, the compiler leaves two
 * pointers of the classes above at the start of the object: the parent's,
 * stored through the object pointer, and the root's, `class_841820`,
 * through a copy of it the compiler zero-extends (docs/COMPILER.md, the
 * classes above a class).
 *
 * The class has a member with a destructor: the member at 0x3E0, of a
 * class whose inline destructor stores the vtable pointer of
 * `class_8421D8`.  A class destroys its members from the last to the
 * first, then its base.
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
 * The class's vtable is at 0x00842170 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 21 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x3E645).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_842170` and the other classes are named after the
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The declarations.  The classes' layouts are unknown beyond the vtable
 *   pointer and the members that have a destructor: what lies between is
 *   padding.  A method's prototype is the code's when a file gives the
 *   evidence, and `void ()` otherwise (classes.h).  The class's other
 *   methods are not declared, and the vtable the file emits, which holds
 *   only what the declarations give, is not compared.
 * * The other vtables.  `class_8420B8`, `class_8421D8` and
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

/* vtable at 0x00842170; its key function is `method_3E640`, which its file defines */
class class_842170 : public class_8420B8 {
public:
    virtual ~class_842170() {}
    virtual void method_3E640();
    char pad_4[0x3dc];
    class_8421D8_member m_3e0;
};

extern "C" {
void sub_13AE0(char *);
void sub_68070(char *);
}

void class_842170::method_3E640()
{
    char *p0 = (char *)this;
    char *q0 = p0 + 0x3E0;
    sub_68070(q0);
    sub_13AE0(p0);
}
