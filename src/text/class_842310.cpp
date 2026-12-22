/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x00842310: `method_57428`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_84231012method_57428Ev`
 * Address  : 0x00057428
 * Extent   : 0x00057428 .. 0x00057470 (72 bytes, 18 instructions)
 * Symbol   : `_ZN12class_842310D1Ev`, the destructor of the complete object
 * Address  : 0x00057CC0
 * Extent   : 0x00057CC0 .. 0x00057D28 (104 bytes, 26 instructions)
 * Symbol   : `_ZN12class_842310D0Ev`, the deleting destructor
 * Address  : 0x00057C48
 * Extent   : 0x00057C48 .. 0x00057CBC (116 bytes, 29 instructions)
 * Callee   : `sub_10700`, at 0x00010700 (disc)
 * Callee   : `sub_142B0`, at 0x000142B0 (disc)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Callee   : `_ZN13object_63FFF0D1Ev`, at 0x00010A10 (disc)
 * Callee   : `_ZN13object_6A11E8D1Ev`, at 0x00013DC0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x0088A2BC, 0x0088A2C8, 0x0088A300 (disc),
 *            the slots of the TOC entries they read
 * Global   : `_ZTV12class_842310`, at 0x00842310 (disc)
 * Global   : `_ZTV12class_8569F8`, at 0x008569F8 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 292 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_842310.cpp
 *     disc: match: 72 bytes at 0x57428, and its TOC entries at 0x88A2BC,
 *       0x88A2C8, 0x88A300
 *     disc: match: 104 bytes at 0x57CC0, and its TOC entries at 0x88A2BC,
 *       0x88A2C8, 0x88A300
 *     disc: match: 116 bytes at 0x57C48, and its TOC entries at 0x88A2BC,
 *       0x88A2C8, 0x88A300
 *
 * What the code does
 * ------------------
 * `method_57428` is the second function the class's vtable names after
 * the destructors, past the end of `class_841820`'s: a method of the
 * class's own.
 *
 * It calls `sub_142B0` and `sub_10700`.  Its first argument is the
 * object, which the body keeps as `p0`.
 *
 * The class derives from `class_841820` through another class,
 * `class_842310_base`, whose pointer the destructor does not store: the
 * code does not say which it is.  The destructor and those above it,
 * inline in it, each store their class's vtable pointer; the root's comes
 * last.  The class's own store is kept too: a call follows it, and the
 * routine called may read the object.
 *
 * The class has a member with a destructor: the member at 0x20, of a
 * class whose inline destructor stores the vtable pointer of
 * `class_8569F8`.  A class destroys its members from the last to the
 * first, then its base.  The form is measured: with each member of a
 * class one below that one, the draft does not match (difference at
 * 0x57CC5); with no classes of its own above the class, the draft does
 * not match (difference at 0x57CDD).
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
 * The class's vtable is at 0x00842310 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 16 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x5742D).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_842310` and the other classes are named after the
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
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.  `struct
 *   sub_57428_s0` stands for what a pointer points to: only the fields
 *   the code reaches are written, at their offsets, named by them, with
 *   padding between them; the rest of the layout is unknown.  The code
 *   reaches the fields through the structure because the compiler then
 *   keeps each field's offset in the load or store that uses it, as the
 *   disc does; a byte pointer plus an offset makes it compute the address
 *   apart when the code reaches the same field twice.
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
 * * The other vtables.  `class_8569F8`, `class_8569F8_member` and
 *   `class_8569F8_member2` are declared with a key function: their
 *   vtables and destructors come from other files, not from this one.
 *   `class_841820` and `class_842310_base` have no virtual function but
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

/* a base of class_842310, whose own store is dropped */
class class_842310_base : public class_841820 {
public:
    virtual ~class_842310_base() {}
};

/* vtable at 0x00842310; its key function is `method_57428`, which its file defines */
class class_842310 : public class_842310_base {
public:
    virtual ~class_842310() {}
    virtual void method_57428();
    char pad_4[0x1c];
    class_8569F8_member2 m_20;
};

extern "C" {
struct sub_57428_s0;
struct sub_57428_s0 {
    char pad_0[0x14];
    unsigned int f_14;
};

void sub_10700(unsigned int);
void sub_142B0(char *, unsigned int);
}

void class_842310::method_57428()
{
    struct sub_57428_s0 *p0 = (struct sub_57428_s0 *)this;
    char *q0 = (char *)p0 + 0x250;
    sub_142B0(q0, p0->f_14);
    sub_10700(p0->f_14);
}
