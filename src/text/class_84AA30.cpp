/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x0084AA30: `method_207CD0`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_84AA3013method_207CD0Ev`
 * Address  : 0x00207CD0
 * Extent   : 0x00207CD0 .. 0x00207D1C (76 bytes, 19 instructions)
 * Symbol   : `_ZN12class_84AA30D1Ev`, the destructor of the complete object
 * Address  : 0x002085F0
 * Extent   : 0x002085F0 .. 0x00208608 (24 bytes, 6 instructions)
 * Symbol   : `_ZN12class_84AA30D0Ev`, the deleting destructor
 * Address  : 0x002085B0
 * Extent   : 0x002085B0 .. 0x002085F0 (64 bytes, 16 instructions)
 * Callee   : `sub_135D0`, at 0x000135D0 (disc)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00896144, 0x00896148, 0x008961B0 (disc),
 *            the slots of the TOC entries they read
 * Global   : `g_10063B30`, at 0x10063B30 (disc)
 * Global   : `_ZTV12class_84A8A8`, at 0x0084A8A8 (disc)
 * Global   : `_ZTV12class_8562F0`, at 0x008562F0 (disc)
 * Global   : `_ZN12class_84A8A813method_61B6D0EiP6source`, at 0x00866D40 (disc)
 * Global   : `_ZN12class_8562F013method_61B6E8Ev`, at 0x0087B580 (disc)
 * Global   : `_ZN12class_8562F013method_61B6F0Ev`, at 0x0087B588 (disc)
 * Global   : `_ZN12class_8562F013method_61B6F8Ev`, at 0x0087B590 (disc)
 * Global   : `_ZN12class_84BED813method_2414B8Ev`, at 0x00868E48 (disc)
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_84AA30.cpp
 *     disc: match: 76 bytes at 0x207CD0, and its TOC entries at 0x896144,
 *       0x896148, 0x8961B0
 *     disc: match: 24 bytes at 0x2085F0, and its TOC entries at 0x896144,
 *       0x896148, 0x8961B0
 *     disc: match: 64 bytes at 0x2085B0, and its TOC entries at 0x896144,
 *       0x896148, 0x8961B0
 *
 * What the code does
 * ------------------
 * `method_207CD0` is the seventh function the class's vtable names after
 * the destructors, where `class_84A8A8`'s has another: an override.
 *
 * It calls `sub_135D0` and passes it its first argument. It writes 1 into
 * the byte at 0x0 of the global `g_10063B30`; it writes -1 into the
 * 32-bit field at 0x1F60 of the object pointed to by the pointer at 0x64
 * of its first argument.  Its first argument is the object, which the
 * body keeps as `p0`.
 *
 * The class derives from `class_84A8A8`.  The destructor and those above
 * it, inline in it, each store their class's vtable pointer.  With two
 * classes or more between it and the root, the compiler leaves two
 * pointers of the classes above at the start of the object: the parent's,
 * stored through the object pointer, and the root's, `class_8562F0`,
 * through a copy of it the compiler zero-extends (docs/COMPILER.md, the
 * classes above a class).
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
 * The class's vtable is at 0x0084AA30 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 12 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x207CD5).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_84AA30` and the other classes are named after the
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The declarations.  The classes' layouts are unknown beyond the vtable
 *   pointer: what lies between is padding.  A method's prototype is the
 *   code's when a file gives the evidence, and `void ()` otherwise
 *   (classes.h).  The class's other methods are not declared, and the
 *   vtable the file emits, which holds only what the declarations give,
 *   is not compared.
 * * The other vtables.  `class_8562F0`, `class_84BED8_base`,
 *   `class_84BED8` and `class_84A8A8` are declared with a key function:
 *   their vtables and destructors come from other files, not from this
 *   one.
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
extern char g_10063B30[];
void sub_135D0(char *);
}

void class_84AA30::method_207CD0()
{
    char *p0 = (char *)this;
    sub_135D0(p0);
    char *v0 = *(char *const *)(p0 + 0x64);
    *(unsigned int *)(v0 + 0x1F60) = -1;
    *(unsigned char *)g_10063B30 = 1;
}
