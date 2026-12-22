/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x00855C30: `method_483758`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_855C3013method_483758Ev`
 * Address  : 0x00483758
 * Extent   : 0x00483758 .. 0x00483774 (28 bytes, 7 instructions)
 * Symbol   : `_ZN12class_855C30D1Ev`, the destructor of the complete object
 * Address  : 0x004879B0
 * Extent   : 0x004879B0 .. 0x004879D8 (40 bytes, 10 instructions)
 * Symbol   : `_ZN12class_855C30D0Ev`, the deleting destructor
 * Address  : 0x004879D8
 * Extent   : 0x004879D8 .. 0x00487A28 (80 bytes, 20 instructions)
 * Callee   : `_ZdlPv`, at 0x002521D8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A670C, 0x008A6710, 0x008A678C (disc),
 *            the slots of the TOC entries they read
 * Global   : `_ZTV12class_8421D8`, at 0x008421D8 (disc)
 * Global   : `_ZTV12class_855130`, at 0x00855130 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Global   : `_ZN12class_85513013method_46ADB8Ev`, at 0x00874D50 (disc)
 * Global   : `_ZN12class_85513013method_46AF58Ev`, at 0x00874D60 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 148 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_855C30.cpp
 *     disc: match: 28 bytes at 0x483758, and its TOC entries at 0x8A670C,
 *       0x8A6710, 0x8A678C
 *     disc: match: 40 bytes at 0x4879B0, and its TOC entries at 0x8A670C,
 *       0x8A6710, 0x8A678C
 *     disc: match: 80 bytes at 0x4879D8, and its TOC entries at 0x8A670C,
 *       0x8A6710, 0x8A678C
 *
 * What the code does
 * ------------------
 * `method_483758` is the 29th function the class's vtable names after the
 * destructors, past the end of `class_855130`'s: a method of the class's
 * own.
 *
 * It tests `*(const unsigned int *)(p0 + 0xD8) != 0`: when it holds, it
 * returns `1`; otherwise it returns `0`. It returns an `int`.  Its first
 * argument is the object, which the body keeps as `p0`.
 *
 * The class derives from `class_855130`.  The destructor and those above
 * it, inline in it, each store their class's vtable pointer.  With two
 * classes or more between it and the root, the compiler leaves two
 * pointers of the classes above at the start of the object: the parent's,
 * stored through the object pointer, and the root's, `class_841820`,
 * through a copy of it the compiler zero-extends (docs/COMPILER.md, the
 * classes above a class).
 *
 * The class has a member with a destructor: the member at 0x1140, of a
 * class whose inline destructor stores the vtable pointer of
 * `class_8421D8`.  A class destroys its members from the last to the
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
 * The class's vtable is at 0x00855C30 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 33 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x4879B0).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_855C30` and the other classes are named after the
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
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The declarations.  The classes' layouts are unknown beyond the vtable
 *   pointer and the members that have a destructor: what lies between is
 *   padding.  A method's prototype is the code's when a file gives the
 *   evidence, and `void ()` otherwise (classes.h).  The class's other
 *   methods are not declared, and the vtable the file emits, which holds
 *   only what the declarations give, is not compared.
 * * The other vtables.  `class_855130`, `class_8421D8` and
 *   `class_8421D8_member` are declared with a key function: their vtables
 *   and destructors come from other files, not from this one.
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

/* vtable at 0x00855C30; its key function is `method_483758`, which its file defines */
class class_855C30 : public class_855130 {
public:
    virtual ~class_855C30() {}
    virtual int method_483758();
    char pad_4[0x113c];
    class_8421D8_member m_1140;
};

int class_855C30::method_483758()
{
    char *p0 = (char *)this;
    if (*(const unsigned int *)(p0 + 0xD8) != 0) {
        return 1;
    } else {
        return 0;
    }
}
