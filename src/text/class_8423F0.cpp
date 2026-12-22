/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x008423F0: `method_5A560`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_8423F012method_5A560Ev`
 * Address  : 0x0005A560
 * Extent   : 0x0005A560 .. 0x0005A5C4 (100 bytes, 25 instructions)
 * Symbol   : `_ZN12class_8423F0D1Ev`, the destructor of the complete object
 * Address  : 0x0005AC50
 * Extent   : 0x0005AC50 .. 0x0005AC6C (28 bytes, 7 instructions)
 * Symbol   : `_ZN12class_8423F0D0Ev`, the deleting destructor
 * Address  : 0x0005AC70
 * Extent   : 0x0005AC70 .. 0x0005ACB4 (68 bytes, 17 instructions)
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_3C7B0`, at 0x0003C7B0 (disc)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x0088A3BC, 0x0088A3C0 (disc),
 *            the slots of the TOC entries they read
 * Global   : `_ZTV12class_8421D8`, at 0x008421D8 (disc)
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
 * Result   : **byte-exact on the disc**, the target.  The 196 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_8423F0.cpp
 *     disc: match: 100 bytes at 0x5A560, and its TOC entries at 0x88A3BC,
 *       0x88A3C0
 *     disc: match: 28 bytes at 0x5AC50, and its TOC entries at 0x88A3BC,
 *       0x88A3C0
 *     disc: match: 68 bytes at 0x5AC70, and its TOC entries at 0x88A3BC,
 *       0x88A3C0
 *
 * What the code does
 * ------------------
 * `method_5A560` is the sixth function the class's vtable names after the
 * destructors, where `class_8562F0`'s has another: an override.
 *
 * It calls `sub_11330`. It tests `r0 != 0`: when it holds, it calls
 * `sub_3C7B0` and returns `(unsigned char)r1`; otherwise it returns `0`.
 * It returns an `int`.  Its first argument is the object, which the body
 * keeps as `p0`.
 *
 * The class derives from `class_8562F0` through another class,
 * `class_8423F0_base`, whose pointer the destructor does not store: the
 * code does not say which it is.  The destructor and those above it,
 * inline in it, each store their class's vtable pointer; the root's comes
 * last, and the compiler drops the ones before it.
 *
 * The class has a member with a destructor: the member at 0x20, of a
 * class whose inline destructor stores the vtable pointer of
 * `class_8421D8`.  A class destroys its members from the last to the
 * first, then its base.  The form is measured: with no classes of its own
 * above the class, the draft does not match (difference at 0x5AC54).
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
 * The class's vtable is at 0x008423F0 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 7 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x5A5AD).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_8423F0` and the other classes are named after the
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
 * * The arguments of `sub_11330`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.  `struct
 *   sub_5A560_s0`, `struct sub_5A560_s1` stand for what a pointer points
 *   to: only the fields the code reaches are written, at their offsets,
 *   named by them, with padding between them; the rest of the layout is
 *   unknown.  The code reaches the fields through the structure because
 *   the compiler then keeps each field's offset in the load or store that
 *   uses it, as the disc does; a byte pointer plus an offset makes it
 *   compute the address apart when the code reaches the same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The declarations.  The classes' layouts are unknown beyond the vtable
 *   pointer and the members that have a destructor: what lies between is
 *   padding.  A method's prototype is the code's when a file gives the
 *   evidence, and `void ()` otherwise (classes.h).  The class's other
 *   methods are not declared, and the vtable the file emits, which holds
 *   only what the declarations give, is not compared.
 * * The other vtables.  `class_8562F0`, `class_8421D8` and
 *   `class_8421D8_member` are declared with a key function: their vtables
 *   and destructors come from other files, not from this one.
 *   `class_8423F0_base` has no virtual function but its destructors, so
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

/* a base of class_8423F0, whose own store is dropped */
class class_8423F0_base : public class_8562F0 {
public:
    virtual ~class_8423F0_base() {}
};

/* vtable at 0x008423F0; its key function is `method_5A560`, which its file defines */
class class_8423F0 : public class_8423F0_base {
public:
    virtual ~class_8423F0() {}
    virtual int method_5A560();
    char pad_4[0x1c];
    class_8421D8_member m_20;
};

extern "C" {
struct sub_5A560_s0;
struct sub_5A560_s1;
struct sub_5A560_s0 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_5A560_s1 {
    char pad_0[0x10];
    struct sub_5A560_s0 *f_10;
};

unsigned char sub_11330(unsigned int);
unsigned char sub_3C7B0(char *, int, int);
}

int class_8423F0::method_5A560()
{
    struct sub_5A560_s1 *p0 = (struct sub_5A560_s1 *)this;
    unsigned char r0 = sub_11330((p0->f_10)->f_14);
    if (r0 != 0) {
        unsigned char r1 = sub_3C7B0((char *)p0->f_10, 4, 1);
        return (unsigned char)r1;
    } else {
        return 0;
    }
}
