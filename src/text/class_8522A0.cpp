/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The destructors of the class whose vtable is at 0x008522A0: the
 * destructor of the complete object, and the deleting destructor, which
 * does the same and frees the object.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_8522A0D1Ev`, the destructor of the complete object
 * Address  : 0x003C9D68
 * Extent   : 0x003C9D68 .. 0x003C9DC0 (88 bytes, 22 instructions)
 * Symbol   : `_ZN12class_8522A0D0Ev`, the deleting destructor
 * Address  : 0x003C9D00
 * Extent   : 0x003C9D00 .. 0x003C9D64 (100 bytes, 25 instructions)
 * Callee   : `_ZdlPv`, at 0x002521D8 (disc)
 * Callee   : `_ZN13object_6A11E8D1Ev`, at 0x0024F368 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A3A00, 0x008A3A04, 0x008A3A08 (disc),
 *            the slots of the TOC entries they read
 * Global   : `_ZTV12class_8522A0`, at 0x008522A0 (disc)
 * Global   : `_ZTV12class_8421D8`, at 0x008421D8 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 188 bytes of
 *            the two functions are reproduced at their addresses, and the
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_8522A0.cpp
 *     disc: match: 88 bytes at 0x3C9D68, and its TOC entries at 0x8A3A00,
 *       0x8A3A04, 0x8A3A08
 *     disc: match: 100 bytes at 0x3C9D00, and its TOC entries at 0x8A3A00,
 *       0x8A3A04, 0x8A3A08
 *
 * What the code does
 * ------------------
 * The class derives from `class_841820` through another class,
 * `class_8522A0_base`, whose pointer the destructor does not store: the
 * code does not say which it is.  The destructor and those above it,
 * inline in it, each store their class's vtable pointer; the root's comes
 * last.  The class's own store is kept too: a call follows it, and the
 * routine called may read the object.
 *
 * The class has two members with a destructor: the member at 0x140, of a
 * class whose inline destructor stores the vtable pointer of
 * `class_8421D8`; the member at 0x134, whose destructor is the routine at
 * 0x006A11E8, called.  A class destroys its members from the last to the
 * first, then its base.  The form is measured: with no classes of its own
 * above the class, the draft does not match (difference at 0x3C9D85).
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
 * The class's vtable is at 0x008522A0 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 12 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x3C9D68).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_8522A0` and the other classes are named after the
 *   addresses of their vtables on the disc; a name ending in `_base` or
 *   `_base2` stands for a class only the code's form shows, `_member` or
 *   `_held` for the class of a member, `object_` and an address for a
 *   class known by its destructor, `method_` and an address names the
 *   method whose code is there.  They are aliases, and the symbols the
 *   gate places are their mangled forms.
 * * The declarations.  The classes' layouts are unknown beyond the vtable
 *   pointer and the members that have a destructor: what lies between is
 *   padding.  A method's prototype is the code's when a file gives the
 *   evidence, and `void ()` otherwise (classes.h).  The class's other
 *   methods are not declared, and the vtable the file emits, which holds
 *   only what the declarations give, is not compared.
 * * The other vtables.  `class_8421D8` and `class_8421D8_member` are
 *   declared with a key function: their vtables and destructors come from
 *   other files, not from this one.  `class_841820` and
 *   `class_8522A0_base` have no virtual function but their destructors,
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

/* a base of class_8522A0, whose own store is dropped */
class class_8522A0_base : public class_841820 {
public:
    virtual ~class_8522A0_base() {}
};

class class_8522A0 : public class_8522A0_base {
public:
    virtual ~class_8522A0();
    char pad_4[0x130];
    object_6A11E8 m_134;
    char pad_135[0xb];
    class_8421D8_member m_140;
};

class_8522A0::~class_8522A0()
{
}
