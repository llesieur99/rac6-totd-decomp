/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The destructors of the class whose vtable is at 0x0084D150: the
 * destructor of the complete object stores two vtable pointers, its
 * base's, `class_84CFA0`, and the root's, `class_841820`; the deleting
 * destructor does the same and frees the object.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_84D150D1Ev`, the destructor of the complete object
 * Address  : 0x002E0190
 * Extent   : 0x002E0190 .. 0x002E01A8 (24 bytes, 6 instructions)
 * Symbol   : `_ZN12class_84D150D0Ev`, the deleting destructor
 * Address  : 0x002E0150
 * Extent   : 0x002E0150 .. 0x002E0190 (64 bytes, 16 instructions)
 * Callee   : `_ZdlPv`, at 0x002521D8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x0089F520, 0x0089F594 (disc), the slots of
 *            the TOC entries the destructors read
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Global   : `_ZTV12class_84CFA0`, at 0x0084CFA0 (disc)
 * Global   : `_ZN12class_84CFA013method_2DD710Ev`, at 0x0086CDC0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 88 bytes of the
 *            two functions are reproduced at their addresses, and the
 *            linked TOC entries hold what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_84D150.cpp
 *     disc: match: 24 bytes at 0x2E0190, and its TOC entries at 0x89F520,
 *       0x89F594
 *     disc: match: 64 bytes at 0x2E0150, and its TOC entries at 0x89F520,
 *       0x89F594
 *
 * What the code does
 * ------------------
 * The class derives from `class_84CFA0`, and `class_84CFA0` from
 * `class_841820` through a class whose store is dropped,
 * `class_84CFA0_base`.  The destructor stores `class_84CFA0`'s pointer
 * through the object pointer and the root's through a copy of it the
 * compiler zero-extends (`clrldi`), so neither store is dropped.  The
 * draft with two classes between `class_84CFA0` and the root, declared
 * without a key function matches too: the code does not tell the forms
 * apart, and the file takes the one with fewer classes.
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
 * The class's vtable is at 0x0084D150 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 17 more.  The
 * destructors read the vtable pointers from the TOC: the entry at
 * 0x0089F520 holds 0x00841828, 8 bytes past the start of `class_841820`'s
 * vtable; the entry at 0x0089F594 holds 0x0084CFA8, 8 bytes past the
 * start of `class_84CFA0`'s vtable.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x2E0165).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_84D150` and the other classes are named after the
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
 * * The bases' vtables.  `class_841820` has no virtual function but its
 *   destructors, so no key function: the file emits its vtable and its
 *   destructors too, as every file that needs them does, and claims
 *   neither; the linker keeps one copy.  `class_84CFA0` is declared with
 *   one, its first method of its own, and its destructors are elsewhere
 *   on the disc.
 * * The file.  The TOC entries the destructors read do not follow each
 *   other: the compiler writes a file's entries in the order of their
 *   first use, and other functions of the game's file read first the
 *   entries that lie between them.  They are not written here; the gate
 *   places each entry at the slot whose entry holds the same value on the
 *   disc.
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

class class_84D150 : public class_84CFA0 {
public:
    virtual ~class_84D150();
};

class_84D150::~class_84D150()
{
}
