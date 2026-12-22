/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x00844B18: `method_61B6F0`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_844B1813method_61B6F0Ev`
 * Address  : 0x000DE6A8
 * Extent   : 0x000DE6A8 .. 0x000DE6E4 (60 bytes, 15 instructions)
 * Symbol   : `_ZN12class_844B18D1Ev`, the destructor of the complete object
 * Address  : 0x000DF7D8
 * Extent   : 0x000DF7D8 .. 0x000DF7E4 (12 bytes, 3 instructions)
 * Symbol   : `_ZN12class_844B18D0Ev`, the deleting destructor
 * Address  : 0x000DF7E8
 * Extent   : 0x000DF7E8 .. 0x000DF81C (52 bytes, 13 instructions)
 * Callee   : `sub_CCF38`, at 0x000CCF38 (disc)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008908CC (disc), the TOC entry they read
 * Global   : `_ZTV12class_8562F0`, at 0x008562F0 (disc)
 * Global   : `_ZN12class_8562F013method_61B6D0EiP6source`, at 0x0087B578 (disc)
 * Global   : `_ZN12class_8562F013method_61B6E8Ev`, at 0x0087B580 (disc)
 * Global   : `_ZN12class_8562F013method_61B6F0Ev`, at 0x0087B588 (disc)
 * Global   : `_ZN12class_8562F013method_61B6F8Ev`, at 0x0087B590 (disc)
 * Global   : `_ZN12class_844B1813method_61B6D0EiP6source`, at 0x0085ED48 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 124 bytes of
 *            the three functions are reproduced at their addresses, and
 *            the linked TOC entry holds what the disc's holds at its
 *            slot.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_844B18.cpp
 *     disc: match: 60 bytes at 0xDE6A8, and its TOC entries at 0x8908CC
 *     disc: match: 12 bytes at 0xDF7D8, and its TOC entries at 0x8908CC
 *     disc: match: 52 bytes at 0xDF7E8, and its TOC entries at 0x8908CC
 *
 * What the code does
 * ------------------
 * `method_61B6F0` is the third function the class's vtable names after
 * the destructors, where `class_8562F0`'s has another: an override.
 *
 * It copies the 64-bit field at 0x258 of the object pointed to by the
 * pointer at 0x10 of its first argument to the 64-bit field at 0x28 of
 * the member 0x18 bytes into its first argument. It calls `sub_CCF38` and
 * passes it the address 0x18 bytes into its first argument.  Its first
 * argument is the object, which the body keeps as `p0`.
 *
 * The class derives from `class_8562F0` through another class,
 * `class_844B18_base`, whose pointer the destructor does not store: the
 * code does not say which it is.  The destructor and those above it,
 * inline in it, each store their class's vtable pointer; the root's comes
 * last, and the compiler drops the ones before it.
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
 * The class's vtable is at 0x00844B18 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 7 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0xDE6AD).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_844B18` and the other classes are named after the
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
 * * The arguments of `sub_CCF38`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r5`, `r9` is its own.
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
 *   pointer: what lies between is padding.  A method's prototype is the
 *   code's when a file gives the evidence, and `void ()` otherwise
 *   (classes.h).  The class's other methods are not declared, and the
 *   vtable the file emits, which holds only what the declarations give,
 *   is not compared.
 * * The other vtables.  `class_8562F0` is declared with a key function:
 *   its vtable and destructors come from other files, not from this one.
 *   `class_844B18_base` has no virtual function but its destructors, so
 *   no key function: the file emits its vtable and destructors too, as
 *   every file that needs them does, and claims neither; the linker keeps
 *   one copy.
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
void sub_CCF38(char *);
}

void class_844B18::method_61B6F0()
{
    char *p0 = (char *)this;
    char *v0 = *(char *const *)(p0 + 0x10);
    char *q0 = p0 + 0x18;
    *(unsigned long long *)(q0 + 0x28) =
        *(const unsigned long long *)(v0 + 0x258);
    sub_CCF38(q0);
}
