/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x00849730: `method_1CD8E8`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_84973013method_1CD8E8Ei`
 * Address  : 0x001CD8E8
 * Extent   : 0x001CD8E8 .. 0x001CD958 (112 bytes, 28 instructions)
 * Symbol   : `_ZN12class_849730D1Ev`, the destructor of the complete object
 * Address  : 0x001CF6B8
 * Extent   : 0x001CF6B8 .. 0x001CF72C (116 bytes, 29 instructions)
 * Symbol   : `_ZN12class_849730D0Ev`, the deleting destructor
 * Address  : 0x001CF638
 * Extent   : 0x001CF638 .. 0x001CF6B8 (128 bytes, 32 instructions)
 * Callee   : `sub_BE958`, at 0x000BE958 (disc)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Callee   : `_ZN13object_63FFF0D1Ev`, at 0x00010A10 (disc)
 * Callee   : `_ZN13object_6A11E8D1Ev`, at 0x00013DC0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00894DC4, 0x00894DDC, 0x00894E6C, 0x00894E70 (disc),
 *            the slots of the TOC entries they read
 * Global   : `_ZTV12class_849730`, at 0x00849730 (disc)
 * Global   : `_ZTV12class_8569F8`, at 0x008569F8 (disc)
 * Global   : `_ZTV12class_843FA8`, at 0x00843FA8 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Global   : `_ZN12class_843FA812method_BF178Ev`, at 0x0085EC98 (disc)
 * Global   : `_ZN12class_843FA812method_BFE70Ev`, at 0x0085ECD0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 356 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_849730.cpp
 *     disc: match: 112 bytes at 0x1CD8E8, and its TOC entries at 0x894DC4,
 *       0x894DDC, 0x894E6C, 0x894E70
 *     disc: match: 116 bytes at 0x1CF6B8, and its TOC entries at 0x894DC4,
 *       0x894DDC, 0x894E6C, 0x894E70
 *     disc: match: 128 bytes at 0x1CF638, and its TOC entries at 0x894DC4,
 *       0x894DDC, 0x894E6C, 0x894E70
 *
 * What the code does
 * ------------------
 * `method_1CD8E8` is the eighth function the class's vtable names after
 * the destructors, where `class_843FA8`'s has another: an override.
 *
 * It tests a condition: when it holds, it returns `q0`; otherwise it
 * calls `sub_BE958` and returns `r0`. It returns a `char *`.  Its first
 * argument is the object, which the body keeps as `p0`.
 *
 * The class derives from `class_843FA8`.  The destructor and those above
 * it, inline in it, each store their class's vtable pointer.  With two
 * classes or more between it and the root, the compiler leaves two
 * pointers of the classes above at the start of the object: the parent's,
 * stored through the object pointer, and the root's, `class_841820`,
 * through a copy of it the compiler zero-extends (docs/COMPILER.md, the
 * classes above a class).  The class's own store is kept: a call follows
 * it, and the routine called may read the object.
 *
 * The class has a member with a destructor: the member at 0x5D0, of a
 * class whose inline destructor stores the vtable pointer of
 * `class_8569F8`.  A class destroys its members from the last to the
 * first, then its base.  The form is measured: with each member of a
 * class one below that one, the draft does not match (difference at
 * 0x1CF6B8).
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
 * The class's vtable is at 0x00849730 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 42 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x1CD911).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_849730` and the other classes are named after the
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
 * * The arguments of `sub_BE958`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The declarations.  The classes' layouts are unknown beyond the vtable
 *   pointer and the members that have a destructor: what lies between is
 *   padding.  A method's prototype is the code's when a file gives the
 *   evidence, and `void ()` otherwise (classes.h).  The class's other
 *   methods are not declared, and the vtable the file emits, which holds
 *   only what the declarations give, is not compared.
 * * The other vtables.  `class_843FA8`, `class_8569F8`,
 *   `class_8569F8_member` and `class_8569F8_member2` are declared with a
 *   key function: their vtables and destructors come from other files,
 *   not from this one.  `class_841820` and `class_843FA8_base` have no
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

/* vtable at 0x00849730; its key function is `method_1CD8E8`, which its file defines */
class class_849730 : public class_843FA8 {
public:
    virtual ~class_849730() {}
    virtual char *method_1CD8E8(int);
    char pad_4[0x5cc];
    class_8569F8_member2 m_5d0;
};

extern "C" {
char *sub_BE958(char *, char *);
}

char *class_849730::method_1CD8E8(int p1)
{
    char *p0 = (char *)this;
    if (p1 == 0x300 && *(const unsigned int *)(p0 + 0x80C) != -1
            && *(const unsigned int *)(p0 + 0x810) != -1) {
        char *q0 = p0 + 0x800;
        return q0;
    } else {
        char *r0 = sub_BE958(p0, (char *)p1);
        return r0;
    }
}
