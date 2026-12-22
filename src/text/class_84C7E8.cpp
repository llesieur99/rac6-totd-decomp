/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x0084C7E8: `method_2654D8`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_84C7E813method_2654D8Ev`
 * Address  : 0x002654D8
 * Extent   : 0x002654D8 .. 0x00265528 (80 bytes, 20 instructions)
 * Symbol   : `_ZN12class_84C7E8D1Ev`, the destructor of the complete object
 * Address  : 0x00265E60
 * Extent   : 0x00265E60 .. 0x00265EA8 (72 bytes, 18 instructions)
 * Symbol   : `_ZN12class_84C7E8D0Ev`, the deleting destructor
 * Address  : 0x00265DF0
 * Extent   : 0x00265DF0 .. 0x00265E60 (112 bytes, 28 instructions)
 * Callee   : `sub_24F998`, at 0x0024F998 (disc)
 * Callee   : `_ZdlPv`, at 0x002521D8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x0089882C (disc), the TOC entry they read
 * Global   : `_ZTV12class_8567F0`, at 0x008567F0 (disc)
 * Global   : `_ZN12class_8567F013method_65C868Ev`, at 0x0087D2F0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 264 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_84C7E8.cpp
 *     disc: match: 80 bytes at 0x2654D8, and its TOC entries at 0x89882C
 *     disc: match: 72 bytes at 0x265E60, and its TOC entries at 0x89882C
 *     disc: match: 112 bytes at 0x265DF0, and its TOC entries at 0x89882C
 *
 * What the code does
 * ------------------
 * `method_2654D8` is the 19th function the class's vtable names after the
 * destructors, past the end of `class_8567F0`'s: a method of the class's
 * own.
 *
 * It tests `p0->f_4d0 != 2 && p0->f_4d0 != 0`: when it holds, it writes
 * two fields. It calls `sub_24F998`.  Its first argument is the object,
 * which the body keeps as `p0`.
 *
 * The class derives from `class_8567F0`.  The destructor and those above
 * it, inline in it, each store their class's vtable pointer; the root's
 * comes last, and the compiler drops the ones before it.
 *
 * The class has five members with a destructor: the five members at 0x6C,
 * 0x118, 0x1C4, 0x270 and 0x31C, of a class whose inline destructor
 * stores the vtable pointer of `class_8567F0`.  A class destroys its
 * members from the last to the first, then its base.  The form is
 * measured: with each member of a class one below that one, the draft
 * does not match (difference at 0x265E61); with each member of a class
 * two below that one, the draft does not match (difference at 0x265E61);
 * with each member of the class whose pointer is stored, the draft does
 * not match (size: the linked body is 32 bytes, the claim says 72).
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
 * The class's vtable is at 0x0084C7E8 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 20 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x2654DD).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_84C7E8` and the other classes are named after the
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
 *   sub_2654D8_s0` stands for what a pointer points to: only the fields
 *   the code reaches are written, at their offsets, named by them, with
 *   padding between them; the rest of the layout is unknown.  The code
 *   reaches the fields through the structure because the compiler then
 *   keeps each field's offset in the load or store that uses it, as the
 *   disc does; a byte pointer plus an offset makes it compute the address
 *   apart when the code reaches the same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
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
 *   pointer and the members that have a destructor: what lies between is
 *   padding.  A method's prototype is the code's when a file gives the
 *   evidence, and `void ()` otherwise (classes.h).  The class's other
 *   methods are not declared, and the vtable the file emits, which holds
 *   only what the declarations give, is not compared.
 * * The other vtables.  `class_8567F0` and `class_8567F0_member` are
 *   declared with a key function: their vtables and destructors come from
 *   other files, not from this one.  `class_8567F0_held` has no virtual
 *   function but its destructors, so no key function: the file emits its
 *   vtable and destructors too, as every file that needs them does, and
 *   claims neither; the linker keeps one copy.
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

/* vtable at 0x0084C7E8; its key function is `method_2654D8`, which its file defines */
class class_84C7E8 : public class_8567F0 {
public:
    virtual ~class_84C7E8() {}
    virtual void method_2654D8();
    char pad_4[0x68];
    class_8567F0_member m_6c;
    char pad_70[0xa8];
    class_8567F0_member m_118;
    char pad_11c[0xa8];
    class_8567F0_member m_1c4;
    char pad_1c8[0xa8];
    class_8567F0_member m_270;
    char pad_274[0xa8];
    class_8567F0_held m_31c;
};

extern "C" {
struct sub_2654D8_s0;
struct sub_2654D8_s0 {
    char pad_0[0x4D0];
    unsigned int f_4d0;
    unsigned int f_4d4;
};

void sub_24F998(char *);
}

void class_84C7E8::method_2654D8()
{
    struct sub_2654D8_s0 *p0 = (struct sub_2654D8_s0 *)this;
    if (p0->f_4d0 != 2 && p0->f_4d0 != 0) {
        p0->f_4d0 = 2;
        p0->f_4d4 = 0;
    }
    sub_24F998((char *)p0);
}
