/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x0084B680: `method_230AD8`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_84B68013method_230AD8Ev`
 * Address  : 0x00230AD8
 * Extent   : 0x00230AD8 .. 0x00230B6C (148 bytes, 37 instructions)
 * Symbol   : `_ZN12class_84B680D1Ev`, the destructor of the complete object
 * Address  : 0x002314D0
 * Extent   : 0x002314D0 .. 0x00231544 (116 bytes, 29 instructions)
 * Symbol   : `_ZN12class_84B680D0Ev`, the deleting destructor
 * Address  : 0x00231548
 * Extent   : 0x00231548 .. 0x002315C8 (128 bytes, 32 instructions)
 * Callee   : `sub_10550`, at 0x00010550 (disc)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Callee   : `_ZN13object_63FFF0D1Ev`, at 0x00010A10 (disc)
 * Callee   : `_ZN13object_6A11E8D1Ev`, at 0x00013DC0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x0089744C, 0x00897450, 0x00897454, 0x00897458 (disc),
 *            the slots of the TOC entries they read
 * Global   : `_ZTV12class_84B680`, at 0x0084B680 (disc)
 * Global   : `_ZTV12class_8569F8`, at 0x008569F8 (disc)
 * Global   : `_ZTV12class_84A320`, at 0x0084A320 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Global   : `_ZN12class_85678013method_658D10Ev`, at 0x0087D108 (disc)
 * Global   : `_ZN12class_84A32013method_6901F8Ev`, at 0x00865E40 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 392 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_84B680.cpp
 *     disc: match: 148 bytes at 0x230AD8, and its TOC entries at 0x89744C,
 *       0x897450, 0x897454, 0x897458
 *     disc: match: 116 bytes at 0x2314D0, and its TOC entries at 0x89744C,
 *       0x897450, 0x897454, 0x897458
 *     disc: match: 128 bytes at 0x231548, and its TOC entries at 0x89744C,
 *       0x897450, 0x897454, 0x897458
 *
 * What the code does
 * ------------------
 * `method_230AD8` is the second function the class's vtable names after
 * the destructors, where `class_84A320`'s has another: an override.
 *
 * It calls `sub_10550` and passes it the address 0x2C bytes into its
 * first argument. It then calls the function whose pointer is the 32-bit
 * field at 0x1C of the object pointed to by the pointer at 0x0 of the
 * object the first call returns, and passes it the result of the first
 * call. It then calls `sub_10550` and passes it the address 0x2C bytes
 * into its first argument. It then calls the function whose pointer is
 * the 32-bit field at 0x10 of the object pointed to by the pointer at 0x0
 * of the object the third call returns, and passes it the result of the
 * third call.  Its first argument is the object, which the body keeps as
 * `p0`.
 *
 * The class derives from `class_84A320`.  The destructor and those above
 * it, inline in it, each store their class's vtable pointer.  With two
 * classes or more between it and the root, the compiler leaves two
 * pointers of the classes above at the start of the object: the parent's,
 * stored through the object pointer, and the root's, `class_841820`,
 * through a copy of it the compiler zero-extends (docs/COMPILER.md, the
 * classes above a class).  The class's own store is kept: a call follows
 * it, and the routine called may read the object.
 *
 * The class has a member with a destructor: the member at 0x40, of a
 * class whose inline destructor stores the vtable pointer of
 * `class_8569F8`.  A class destroys its members from the last to the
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
 * The class's vtable is at 0x0084B680 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 18 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x230AD8).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_84B680` and the other classes are named after the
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
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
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
 * * The other vtables.  `class_856780`, `class_84A320`, `class_8569F8`
 *   and `class_8569F8_member` are declared with a key function: their
 *   vtables and destructors come from other files, not from this one.
 *   `class_841820` and `class_856780_base` have no virtual function but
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

/* vtable at 0x0084B680; its key function is `method_230AD8`, which its file defines */
class class_84B680 : public class_84A320 {
public:
    virtual ~class_84B680() {}
    virtual void method_230AD8();
    char pad_4[0x3c];
    class_8569F8_member m_40;
};

extern "C" {
char *sub_10550(char *);
}

void class_84B680::method_230AD8()
{
    char *p0 = (char *)this;
    char *q0 = p0 + 0x2C;
    char *r0 = sub_10550(q0);
    char *v0 = *(char *const *)r0;
    char *v1 = *(char *const *)(v0 + 0x1C);
    ((void (*)(char *))v1)(r0);
    char *r2 = sub_10550(q0);
    char *v2 = *(char *const *)r2;
    char *v3 = *(char *const *)(v2 + 0x10);
    ((void (*)(char *))v3)(r2);
}
