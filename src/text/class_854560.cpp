/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x00854560: `method_447B08`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_85456013method_447B08Ev`
 * Address  : 0x00447B08
 * Extent   : 0x00447B08 .. 0x00447B2C (36 bytes, 9 instructions)
 * Symbol   : `_ZN12class_854560D1Ev`, the destructor of the complete object
 * Address  : 0x00447D10
 * Extent   : 0x00447D10 .. 0x00447D28 (24 bytes, 6 instructions)
 * Symbol   : `_ZN12class_854560D0Ev`, the deleting destructor
 * Address  : 0x00447D28
 * Extent   : 0x00447D28 .. 0x00447D68 (64 bytes, 16 instructions)
 * Callee   : `sub_3C3118`, at 0x003C3118 (disc)
 * Callee   : `_ZdlPv`, at 0x002521D8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A5748, 0x008A574C (disc),
 *            the slots of the TOC entries they read
 * Global   : `_ZTV12class_852048`, at 0x00852048 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Global   : `_ZN12class_85204813method_3C30D0Ei`, at 0x00872170 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 124 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_854560.cpp
 *     disc: match: 36 bytes at 0x447B08, and its TOC entries at 0x8A5748,
 *       0x8A574C
 *     disc: match: 24 bytes at 0x447D10, and its TOC entries at 0x8A5748,
 *       0x8A574C
 *     disc: match: 64 bytes at 0x447D28, and its TOC entries at 0x8A5748,
 *       0x8A574C
 *
 * What the code does
 * ------------------
 * `method_447B08` is the first function the class's vtable names after
 * the destructors, where `class_852048`'s has another: an override.
 *
 * It calls one routine, `sub_3C3118`, and passes it its one argument as
 * they came.  Its first argument is the object, which the body keeps as
 * `a0`.
 *
 * The class derives from `class_852048`.  The destructor and those above
 * it, inline in it, each store their class's vtable pointer.  With two
 * classes or more between it and the root, the compiler leaves two
 * pointers of the classes above at the start of the object: the parent's,
 * stored through the object pointer, and the root's, `class_841820`,
 * through a copy of it the compiler zero-extends (docs/COMPILER.md, the
 * classes above a class).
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
 * The class's vtable is at 0x00854560 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 16 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x447B0D).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_854560` and the other classes are named after the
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
 *   pointer: what lies between is padding.  A method's prototype is the
 *   code's when a file gives the evidence, and `void ()` otherwise
 *   (classes.h).  The class's other methods are not declared, and the
 *   vtable the file emits, which holds only what the declarations give,
 *   is not compared.
 * * The other vtables.  `class_852048` is declared with a key function:
 *   its vtable and destructors come from other files, not from this one.
 *   `class_841820` and `class_852048_base` have no virtual function but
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

/* vtable at 0x00854560; its key function is `method_447B08`, which its file defines */
class class_854560 : public class_852048 {
public:
    virtual ~class_854560() {}
    virtual void method_447B08();
};

extern "C" {
void sub_3C3118(char *);
}

void class_854560::method_447B08()
{
    char *a0 = (char *)this;
    sub_3C3118(a0);
}
