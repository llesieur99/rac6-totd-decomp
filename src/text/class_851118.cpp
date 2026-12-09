/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The destructors of the class whose vtable is at 0x00851118: the
 * destructor of the complete object stores the vtable pointer of the
 * class's root, `class_8562F0`, and the deleting destructor does the same
 * and frees the object.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_851118D1Ev`, the destructor of the complete object
 * Address  : 0x00389670
 * Extent   : 0x00389670 .. 0x0038967C (12 bytes, 3 instructions)
 * Symbol   : `_ZN12class_851118D0Ev`, the deleting destructor
 * Address  : 0x00389680
 * Extent   : 0x00389680 .. 0x003896B4 (52 bytes, 13 instructions)
 * Callee   : `_ZdlPv`, at 0x002521D8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A23D0 (disc), the TOC entry the destructors read
 * Global   : `_ZTV12class_8562F0`, at 0x008562F0 (disc)
 * Global   : `_ZN12class_8562F013method_61B6D0EiP6source`, at 0x0087B578 (disc)
 * Global   : `_ZN12class_8562F013method_61B6E8Ev`, at 0x0087B580 (disc)
 * Global   : `_ZN12class_8562F013method_61B6F0Ev`, at 0x0087B588 (disc)
 * Global   : `_ZN12class_8562F013method_61B6F8Ev`, at 0x0087B590 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 64 bytes of the
 *            two functions are reproduced at their addresses, and the
 *            linked TOC entry holds what the disc's holds at 0x008A23D0.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries from the slot and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_851118.cpp
 *     disc: match: 12 bytes at 0x389670, and its TOC entries at 0x8A23D0
 *     disc: match: 52 bytes at 0x389680, and its TOC entries at 0x8A23D0
 *
 * What the code does
 * ------------------
 * The class derives from `class_8562F0` through a class of its own,
 * `class_851118_base`, whose destructor is inline too.  Nothing else
 * shows that class: its store is dropped like the class's own, and no
 * code reads its vtable.  The form is measured: with the class directly
 * below the root, the draft does not match (difference at 0x389671); with
 * two classes between them, the draft's code does not fit its extent: its
 * sections overlap at the link.
 *
 * The deleting destructor does the same, then hands the object to
 * `operator delete`, at 0x005A6678, through the stub at 0x002521D8:
 * `operator delete` has a TOC of its own, and `r2` is restored after the
 * call.
 *
 * The extent
 * ----------
 * Each start is in the module descriptor and in the class's vtable; each
 * extent ends at the function's return, and every byte of it is compared.
 *
 * The class
 * ---------
 * The class's vtable is at 0x00851118 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 10 more.  The
 * destructors read the vtable pointer from the TOC: the entry at
 * 0x008A23D0 holds 0x008562F8, 8 bytes past the start of `class_8562F0`'s
 * vtable.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x38968D).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_851118` and the other classes are named after the
 *   addresses of their vtables on the disc; a name ending in `_base` or
 *   `_base2` stands for a class only the code's form shows; `method_` and
 *   an address names the method whose code is there.  They are aliases,
 *   and the symbols the gate places are their mangled forms.
 * * The declarations.  The destructors touch no field, so the classes'
 *   layouts are unknown beyond the vtable pointer.  The methods the
 *   classes declare give them their key functions; a prototype is `void
 *   ()` unless a file shows the code's (classes.h).  The class's other
 *   methods are not declared, and the vtable the file emits, which holds
 *   only what the declarations give, is not compared.
 * * The bases' vtables.  `class_8562F0` is declared with a key function,
 *   its first method: its vtable and its own destructors come from the
 *   file that defines it, not from this one.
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

class class_851118_base : public class_8562F0 {
public:
    virtual ~class_851118_base() {}
};

class class_851118 : public class_851118_base {
public:
    virtual ~class_851118();
};

class_851118::~class_851118()
{
}
