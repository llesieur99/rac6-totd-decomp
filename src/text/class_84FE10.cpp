/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x0084FE10: `method_35E710`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_84FE1013method_35E710Ev`
 * Address  : 0x0035E710
 * Extent   : 0x0035E710 .. 0x0035E760 (80 bytes, 20 instructions)
 * Symbol   : `_ZN12class_84FE10D1Ev`, the destructor of the complete object
 * Address  : 0x0035EA78
 * Extent   : 0x0035EA78 .. 0x0035EAB0 (56 bytes, 14 instructions)
 * Symbol   : `_ZN12class_84FE10D0Ev`, the deleting destructor
 * Address  : 0x0035EAB0
 * Extent   : 0x0035EAB0 .. 0x0035EAFC (76 bytes, 19 instructions)
 * Callee   : `sub_250758`, at 0x00250758 (disc)
 * Callee   : `sub_252428`, at 0x00252428 (disc)
 * Callee   : `_ZdlPv`, at 0x002521D8 (disc)
 * Callee   : `_ZN13object_5A7738D1Ev`, at 0x00251168 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A195C, 0x008A1984 (disc),
 *            the slots of the TOC entries they read
 * Global   : `g_101EFB20`, at 0x101EFB20 (disc)
 * Global   : `_ZTV12class_856A50`, at 0x00856A50 (disc)
 * Global   : `_ZN12class_856A5013method_694D28Ev`, at 0x0087EBF0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 212 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_84FE10.cpp
 *     disc: match: 80 bytes at 0x35E710, and its TOC entries at 0x8A195C,
 *       0x8A1984
 *     disc: match: 56 bytes at 0x35EA78, and its TOC entries at 0x8A195C,
 *       0x8A1984
 *     disc: match: 76 bytes at 0x35EAB0, and its TOC entries at 0x8A195C,
 *       0x8A1984
 *
 * What the code does
 * ------------------
 * `method_35E710` is the third function the class's vtable names after
 * the destructors, where `class_856A50`'s has another: an override.
 *
 * It calls `sub_250758` and passes it nothing. It then calls `sub_252428`
 * and passes it three arguments: a value computed from the address
 * 0x20000 bytes into its first argument; the address of the global
 * `g_101EFB20`; and 0x906F0.  Its first argument is the object, which the
 * body keeps as `p0`.
 *
 * The class derives from `class_856A50`.  The destructor and those above
 * it, inline in it, each store their class's vtable pointer; the root's
 * comes last, and the compiler drops the ones before it.
 *
 * The members of the classes above are destroyed after: `class_856A50`
 * has the member at 0x48, whose destructor is the routine at 0x005A7738,
 * called.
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
 * The class's vtable is at 0x0084FE10 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 9 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x35E715).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_84FE10` and the other classes are named after the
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
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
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
 * * The other vtables.  `class_856A50` is declared with a key function:
 *   its vtable and destructors come from other files, not from this one.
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

/* vtable at 0x0084FE10; its key function is `method_35E710`, which its file defines */
class class_84FE10 : public class_856A50 {
public:
    virtual ~class_84FE10() {}
    virtual void method_35E710();
};

extern "C" {
extern char g_101EFB20[];
void sub_250758(void);
void sub_252428(char *, char *, int);
}

void class_84FE10::method_35E710()
{
    char *p0 = (char *)this;
    sub_250758();
    sub_252428((char *)((p0 + 0x20000) - 0x2F8), g_101EFB20, 0x906F0);
}
