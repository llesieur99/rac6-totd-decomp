/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x00851B40: `method_3AABF8`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_851B4013method_3AABF8Ev`
 * Address  : 0x003AABF8
 * Extent   : 0x003AABF8 .. 0x003AAC3C (68 bytes, 17 instructions)
 * Symbol   : `_ZN12class_851B40D1Ev`, the destructor of the complete object
 * Address  : 0x003ABEC8
 * Extent   : 0x003ABEC8 .. 0x003ABEE4 (28 bytes, 7 instructions)
 * Symbol   : `_ZN12class_851B40D0Ev`, the deleting destructor
 * Address  : 0x003ABEE8
 * Extent   : 0x003ABEE8 .. 0x003ABF2C (68 bytes, 17 instructions)
 * Callee   : `sub_252768`, at 0x00252768 (disc)
 * Callee   : `sub_252F58`, at 0x00252F58 (disc)
 * Callee   : `_ZdlPv`, at 0x002521D8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A31CC, 0x008A31D0 (disc),
 *            the slots of the TOC entries they read
 * Global   : `_ZTV12class_8421D8`, at 0x008421D8 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 164 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_851B40.cpp
 *     disc: match: 68 bytes at 0x3AABF8, and its TOC entries at 0x8A31CC,
 *       0x8A31D0
 *     disc: match: 28 bytes at 0x3ABEC8, and its TOC entries at 0x8A31CC,
 *       0x8A31D0
 *     disc: match: 68 bytes at 0x3ABEE8, and its TOC entries at 0x8A31CC,
 *       0x8A31D0
 *
 * What the code does
 * ------------------
 * `method_3AABF8` is the fifth function the class's vtable names after
 * the destructors, past the end of `class_841820`'s: a method of the
 * class's own.
 *
 * It calls `sub_252768` and passes it the address 0x40 bytes into its
 * first argument. It then calls `sub_252F58` and passes it its first
 * argument.  Its first argument is the object, which the body keeps as
 * `p0`.
 *
 * The class derives from `class_841820` through another class,
 * `class_851B40_base`, whose pointer the destructor does not store: the
 * code does not say which it is.  The destructor and those above it,
 * inline in it, each store their class's vtable pointer; the root's comes
 * last, and the compiler drops the ones before it.
 *
 * The class has a member with a destructor: the member at 0x40, of a
 * class whose inline destructor stores the vtable pointer of
 * `class_8421D8`.  A class destroys its members from the last to the
 * first, then its base.  The form is measured: with no classes of its own
 * above the class, the draft does not match (difference at 0x3ABECC).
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
 * The class's vtable is at 0x00851B40 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 16 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x3AABFD).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_851B40` and the other classes are named after the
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
 * * The other vtables.  `class_8421D8` and `class_8421D8_member` are
 *   declared with a key function: their vtables and destructors come from
 *   other files, not from this one.  `class_841820` and
 *   `class_851B40_base` have no virtual function but their destructors,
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

/* a base of class_851B40, whose own store is dropped */
class class_851B40_base : public class_841820 {
public:
    virtual ~class_851B40_base() {}
};

/* vtable at 0x00851B40; its key function is `method_3AABF8`, which its file defines */
class class_851B40 : public class_851B40_base {
public:
    virtual ~class_851B40() {}
    virtual void method_3AABF8();
    char pad_4[0x3c];
    class_8421D8_member m_40;
};

extern "C" {
void sub_252768(char *);
void sub_252F58(char *);
}

void class_851B40::method_3AABF8()
{
    char *p0 = (char *)this;
    char *q0 = p0 + 0x40;
    sub_252768(q0);
    sub_252F58(p0);
}
