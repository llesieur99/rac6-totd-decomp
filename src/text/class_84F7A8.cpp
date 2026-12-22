/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x0084F7A8: `method_309A78`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_84F7A813method_309A78Ev`
 * Address  : 0x003424D0
 * Extent   : 0x003424D0 .. 0x003424F4 (36 bytes, 9 instructions)
 * Symbol   : `_ZN12class_84F7A8D1Ev`, the destructor of the complete object
 * Address  : 0x00342758
 * Extent   : 0x00342758 .. 0x003427AC (84 bytes, 21 instructions)
 * Symbol   : `_ZN12class_84F7A8D0Ev`, the deleting destructor
 * Address  : 0x003427B0
 * Extent   : 0x003427B0 .. 0x00342810 (96 bytes, 24 instructions)
 * Callee   : `sub_309A78`, at 0x00309A78 (disc)
 * Callee   : `_ZdlPv`, at 0x002521D8 (disc)
 * Callee   : `_ZN13object_6A11E8D1Ev`, at 0x0024F368 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A1264, 0x008A1268, 0x008A126C (disc),
 *            the slots of the TOC entries they read
 * Global   : `_ZTV12class_84F7A8`, at 0x0084F7A8 (disc)
 * Global   : `_ZTV12class_84E958`, at 0x0084E958 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 216 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_84F7A8.cpp
 *     disc: match: 36 bytes at 0x3424D0, and its TOC entries at 0x8A1264,
 *       0x8A1268, 0x8A126C
 *     disc: match: 84 bytes at 0x342758, and its TOC entries at 0x8A1264,
 *       0x8A1268, 0x8A126C
 *     disc: match: 96 bytes at 0x3427B0, and its TOC entries at 0x8A1264,
 *       0x8A1268, 0x8A126C
 *
 * What the code does
 * ------------------
 * `method_309A78` is the first function the class's vtable names after
 * the destructors, where `class_84E958`'s has another: an override.
 *
 * It calls one routine, `sub_309A78`, and passes it its one argument as
 * they came.  Its first argument is the object, which the body keeps as
 * `a0`.
 *
 * The class derives from `class_84E958`.  The destructor and those above
 * it, inline in it, each store their class's vtable pointer.  With two
 * classes or more between it and the root, the compiler leaves two
 * pointers of the classes above at the start of the object: the parent's,
 * stored through the object pointer, and the root's, `class_841820`,
 * through a copy of it the compiler zero-extends (docs/COMPILER.md, the
 * classes above a class).  The class's own store is kept: a call follows
 * it, and the routine called may read the object.
 *
 * The class has a member with a destructor: the member at 0x5C, whose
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
 * The class's vtable is at 0x0084F7A8 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 18 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x3424D5).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_84F7A8` and the other classes are named after the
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
 * * The types.  The code shows that one integer register is handed on
 *   untouched, not what it holds: `int` is written, and a pointer gives
 *   the same bytes.  A floating point argument after it would not show.
 * * The return.  `void` is written.  Handing on the callee's `int` or
 *   pointer result makes the function four bytes longer - the compiler
 *   extends it - so the function does not return one; a 64-bit result
 *   handed on gives the same bytes, and is not ruled out.
 * * The declarations.  The classes' layouts are unknown beyond the vtable
 *   pointer and the members that have a destructor: what lies between is
 *   padding.  A method's prototype is the code's when a file gives the
 *   evidence, and `void ()` otherwise (classes.h).  The class's other
 *   methods are not declared, and the vtable the file emits, which holds
 *   only what the declarations give, is not compared.
 * * The other vtables.  `class_84E958` is declared with a key function:
 *   its vtable and destructors come from other files, not from this one.
 *   `class_841820` and `class_84E958_base` have no virtual function but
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

extern "C" {
void sub_309A78(char *);
}

void class_84F7A8::method_309A78()
{
    char *a0 = (char *)this;
    sub_309A78(a0);
}
