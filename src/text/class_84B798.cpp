/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x0084B798: `method_2326C8`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_84B79813method_2326C8Ev`
 * Address  : 0x002326C8
 * Extent   : 0x002326C8 .. 0x00232728 (96 bytes, 24 instructions)
 * Symbol   : `_ZN12class_84B798D1Ev`, the destructor of the complete object
 * Address  : 0x00232F30
 * Extent   : 0x00232F30 .. 0x00232F8C (92 bytes, 23 instructions)
 * Symbol   : `_ZN12class_84B798D0Ev`, the deleting destructor
 * Address  : 0x00232F90
 * Extent   : 0x00232F90 .. 0x00232FF8 (104 bytes, 26 instructions)
 * Callee   : `sub_122E0`, at 0x000122E0 (disc)
 * Callee   : `sub_2407C8`, at 0x002407C8 (disc)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Callee   : `_ZN13object_63FFF0D1Ev`, at 0x00010A10 (disc)
 * Callee   : `_ZN13object_6A11E8D1Ev`, at 0x00013DC0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00897518, 0x0089751C, 0x00897524 (disc),
 *            the slots of the TOC entries they read
 * Global   : `g_101F5048`, at 0x101F5048 (disc)
 * Global   : `_ZTV12class_84BE28`, at 0x0084BE28 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Global   : `_ZN12class_85678013method_658D10Ev`, at 0x0087D108 (disc)
 * Global   : `_ZN12class_84A32013method_6901F8Ev`, at 0x00865E40 (disc)
 * Global   : `_ZN12class_84BE2813method_23E540Ev`, at 0x00868D90 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 292 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_84B798.cpp
 *     disc: match: 96 bytes at 0x2326C8, and its TOC entries at 0x897518,
 *       0x89751C, 0x897524
 *     disc: match: 92 bytes at 0x232F30, and its TOC entries at 0x897518,
 *       0x89751C, 0x897524
 *     disc: match: 104 bytes at 0x232F90, and its TOC entries at 0x897518,
 *       0x89751C, 0x897524
 *
 * What the code does
 * ------------------
 * `method_2326C8` is the third function the class's vtable names after
 * the destructors, where `class_84BE28`'s has another: an override.
 *
 * It tests `*(const unsigned char *)(p0 + 0x1C) != 0`: when it holds, it
 * calls `sub_2407C8` and tests again.  Its first argument is the object,
 * which the body keeps as `p0`.
 *
 * The class derives from `class_84BE28`.  The destructor and those above
 * it, inline in it, each store their class's vtable pointer.  With two
 * classes or more between it and the root, the compiler leaves two
 * pointers of the classes above at the start of the object: the parent's,
 * stored through the object pointer, and the root's, `class_841820`,
 * through a copy of it the compiler zero-extends (docs/COMPILER.md, the
 * classes above a class).
 *
 * The members of the classes above are destroyed after: `class_84BE28`
 * has the member at 0x11B8, whose destructor is the routine at
 * 0x0063FFF0, called; the member at 0x12DC, whose destructor is the
 * routine at 0x006A11E8, called.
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
 * The class's vtable is at 0x0084B798 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 30 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x2326CD).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_84B798` and the other classes are named after the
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
 * * The arguments of `sub_2407C8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4` is its own.
 * * The types.  The widths of the loads and stores are the code's; `char
 *   *` is written for the pointers, and a pointer and a 32-bit integer
 *   often give the same bytes.  The objects' layouts are unknown, so the
 *   fields are reached by their offsets.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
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
 * * The other vtables.  `class_856780`, `class_84A320` and `class_84BE28`
 *   are declared with a key function: their vtables and destructors come
 *   from other files, not from this one.  `class_841820` and
 *   `class_856780_base` have no virtual function but their destructors,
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

/* vtable at 0x0084B798; its key function is `method_2326C8`, which its file defines */
class class_84B798 : public class_84BE28 {
public:
    virtual ~class_84B798() {}
    virtual void method_2326C8();
};

extern "C" {
extern char g_101F5048[];
void sub_122E0(char *, int);
void sub_2407C8(char *);
}

void class_84B798::method_2326C8()
{
    char *p0 = (char *)this;
    if (*(const unsigned char *)(p0 + 0x1C) != 0) {
        if (*(const unsigned char *)(p0 + 0x2C35) > 6) {
            sub_122E0(g_101F5048, 0x1D);
        }
        sub_2407C8(p0);
    }
}
