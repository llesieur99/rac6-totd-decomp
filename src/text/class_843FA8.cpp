/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x00843FA8: `method_BF178`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_843FA812method_BF178Ev`
 * Address  : 0x000BF178
 * Extent   : 0x000BF178 .. 0x000BF22C (180 bytes, 45 instructions)
 * Symbol   : `_ZN12class_843FA8D1Ev`, the destructor of the complete object
 * Address  : 0x000C2500
 * Extent   : 0x000C2500 .. 0x000C250C (12 bytes, 3 instructions)
 * Symbol   : `_ZN12class_843FA8D0Ev`, the deleting destructor
 * Address  : 0x000C2510
 * Extent   : 0x000C2510 .. 0x000C2544 (52 bytes, 13 instructions)
 * Callee   : `sub_10550`, at 0x00010550 (disc)
 * Callee   : `sub_C59C0`, at 0x000C59C0 (disc)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00890160 (disc), the TOC entry they read
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Global   : `_ZN12class_843FA812method_BFE70Ev`, at 0x0085ECD0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 244 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_843FA8.cpp
 *     disc: match: 180 bytes at 0xBF178, and its TOC entries at 0x890160
 *     disc: match: 12 bytes at 0xC2500, and its TOC entries at 0x890160
 *     disc: match: 52 bytes at 0xC2510, and its TOC entries at 0x890160
 *
 * What the code does
 * ------------------
 * `method_BF178` is the third function the class's vtable names after the
 * destructors, past the end of `class_841820`'s: a method of the class's
 * own.
 *
 * It tests `*(const unsigned char *)(p0 + 0x5BD) == 0`: when it holds, it
 * calls `sub_10550` and a function through a pointer and `sub_C59C0` and
 * tests again.  Its first argument is the object, which the body keeps as
 * `p0`.
 *
 * The class derives from `class_841820` through another class,
 * `class_843FA8_base`, whose pointer the destructor does not store: the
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
 * The class's vtable is at 0x00843FA8 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 42 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0xBF17D).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_843FA8` and the other classes are named after the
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
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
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
 * * The other vtables.  `class_841820` and `class_843FA8_base` have no
 *   virtual function but their destructors, so no key function: the file
 *   emits their vtables and destructors too, as every file that needs
 *   them does, and claims neither; the linker keeps one copy.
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
char *sub_10550(char *);
void sub_C59C0(char *, unsigned int);
}

void class_843FA8::method_BF178()
{
    char *p0 = (char *)this;
    if (*(const unsigned char *)(p0 + 0x5BD) == 0) {
        char *v0 = *(char *const *)(p0 + 0x54C);
        if (v0 != 0) {
            char *v1 = *(char *const *)v0;
            char *v2 = *(char *const *)(v1 + 0x18);
            ((void (*)(char *))v2)(v0);
        }
        char *q0 = p0 + 0x54;
        char *r1 = sub_10550(q0);
        char *v3 = *(char *const *)r1;
        char *v4 = *(char *const *)(v3 + 0x14);
        ((void (*)(char *))v4)(r1);
        char *q1 = p0 + 0xC0;
        sub_C59C0(q1, *(const unsigned int *)(p0 + 0x14));
    }
}
