/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x0084BCD8: `method_23B818`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_84BCD813method_23B818Ev`
 * Address  : 0x0023B818
 * Extent   : 0x0023B818 .. 0x0023B8E0 (200 bytes, 50 instructions)
 * Symbol   : `_ZN12class_84BCD8D1Ev`, the destructor of the complete object
 * Address  : 0x0023BCF0
 * Extent   : 0x0023BCF0 .. 0x0023BD38 (72 bytes, 18 instructions)
 * Symbol   : `_ZN12class_84BCD8D0Ev`, the deleting destructor
 * Address  : 0x0023BD38
 * Extent   : 0x0023BD38 .. 0x0023BD8C (84 bytes, 21 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_238B50`, at 0x00238B50 (disc)
 * Callee   : `sub_238D58`, at 0x00238D58 (disc)
 * Callee   : `sub_238F88`, at 0x00238F88 (disc)
 * Callee   : `sub_239288`, at 0x00239288 (disc)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Callee   : `_ZN13object_63FFF0D1Ev`, at 0x00010A10 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00897994, 0x00897998, 0x008979A0 (disc),
 *            the slots of the TOC entries they read
 * Global   : `_ZTV12class_84BCD8`, at 0x0084BCD8 (disc)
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
 * Result   : **byte-exact on the disc**, the target.  The 356 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_84BCD8.cpp
 *     disc: match: 200 bytes at 0x23B818, and its TOC entries at 0x897994,
 *       0x897998, 0x8979A0
 *     disc: match: 72 bytes at 0x23BCF0, and its TOC entries at 0x897994,
 *       0x897998, 0x8979A0
 *     disc: match: 84 bytes at 0x23BD38, and its TOC entries at 0x897994,
 *       0x897998, 0x8979A0
 *
 * What the code does
 * ------------------
 * `method_23B818` is the sixth function the class's vtable names after
 * the destructors, where `class_8562F0`'s has another: an override.
 *
 * It calls `sub_239288`. It tests `r0 != 0`: when it holds, it returns
 * `1`; otherwise it calls `sub_238F88` and tests again. It returns an
 * `int`.  Its first argument is the object, which the body keeps as `p0`.
 *
 * The class derives from `class_8562F0` through another class,
 * `class_84BCD8_base`, whose pointer the destructor does not store: the
 * code does not say which it is.  The destructor and those above it,
 * inline in it, each store their class's vtable pointer; the root's comes
 * last.  The class's own store is kept too: a call follows it, and the
 * routine called may read the object.
 *
 * The class has a member with a destructor: the member at 0x1C, whose
 * destructor is the routine at 0x0063FFF0, called.  A class destroys its
 * members from the last to the first, then its base.  The form is
 * measured: with no classes of its own above the class, the draft does
 * not match (difference at 0x23BCF5).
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
 * The class's vtable is at 0x0084BCD8 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 7 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x23B848).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_84BCD8` and the other classes are named after the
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
 * * The arguments of `sub_12B60`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r9` is its own.
 * * The arguments of `sub_238D58`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.  `struct
 *   sub_23B818_s0`, `struct sub_23B818_s1` stand for what a pointer
 *   points to: only the fields the code reaches are written, at their
 *   offsets, named by them, with padding between them; the rest of the
 *   layout is unknown.  The code reaches the fields through the structure
 *   because the compiler then keeps each field's offset in the load or
 *   store that uses it, as the disc does; a byte pointer plus an offset
 *   makes it compute the address apart when the code reaches the same
 *   field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The declarations.  The classes' layouts are unknown beyond the vtable
 *   pointer and the members that have a destructor: what lies between is
 *   padding.  A method's prototype is the code's when a file gives the
 *   evidence, and `void ()` otherwise (classes.h).  The class's other
 *   methods are not declared, and the vtable the file emits, which holds
 *   only what the declarations give, is not compared.
 * * The other vtables.  `class_8562F0` is declared with a key function:
 *   its vtable and destructors come from other files, not from this one.
 *   `class_84BCD8_base` has no virtual function but its destructors, so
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
struct sub_23B818_s0;
struct sub_23B818_s1;
struct sub_23B818_s0 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_23B818_s1 {
    char pad_0[0x10];
    struct sub_23B818_s0 *f_10;
};

float sub_12B60(unsigned int);
unsigned char sub_238B50(char *, int);
unsigned char sub_238D58(char *);
unsigned char sub_238F88(char *);
unsigned char sub_239288(char *);
}

int class_84BCD8::method_23B818()
{
    struct sub_23B818_s1 *p0 = (struct sub_23B818_s1 *)this;
    unsigned char r0 = sub_239288((char *)p0->f_10);
    if (r0 != 0) {
        return 1;
    } else {
        unsigned char r1 = sub_238F88((char *)p0->f_10);
        if (r1 == 0) {
            unsigned char r2 = sub_238D58((char *)p0->f_10);
            if (r2 == 0) {
                float r3 = sub_12B60((p0->f_10)->f_14);
                if (r3 > 10.0f) {
                    unsigned char r4 = sub_238B50((char *)p0->f_10, 0);
                    if (r4 == 0) {
                        return (unsigned char)0;
                    } else {
                        return (unsigned char)1;
                    }
                } else {
                    return 0;
                }
            } else {
                return 1;
            }
        } else {
            return 1;
        }
    }
}
