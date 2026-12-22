/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x00844198: `method_CA6E0`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_84419812method_CA6E0Ev`
 * Address  : 0x000CA6E0
 * Extent   : 0x000CA6E0 .. 0x000CA748 (104 bytes, 26 instructions)
 * Symbol   : `_ZN12class_844198D1Ev`, the destructor of the complete object
 * Address  : 0x000CAB68
 * Extent   : 0x000CAB68 .. 0x000CABB0 (72 bytes, 18 instructions)
 * Symbol   : `_ZN12class_844198D0Ev`, the deleting destructor
 * Address  : 0x000CAB10
 * Extent   : 0x000CAB10 .. 0x000CAB64 (84 bytes, 21 instructions)
 * Callee   : `sub_110D0`, at 0x000110D0 (disc)
 * Callee   : `sub_13300`, at 0x00013300 (disc)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * Callee   : `_ZN13object_6A11E8D1Ev`, at 0x00013DC0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008903B8, 0x008903BC (disc),
 *            the slots of the TOC entries they read
 * Global   : `_ZTV12class_844198`, at 0x00844198 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-rtti
 *            -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 260 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_844198.cpp
 *     disc: match: 104 bytes at 0xCA6E0, and its TOC entries at 0x8903B8,
 *       0x8903BC
 *     disc: match: 72 bytes at 0xCAB68, and its TOC entries at 0x8903B8,
 *       0x8903BC
 *     disc: match: 84 bytes at 0xCAB10, and its TOC entries at 0x8903B8,
 *       0x8903BC
 *
 * What the code does
 * ------------------
 * `method_CA6E0` is the first function the class's vtable names after the
 * destructors, past the end of `class_841820`'s: a method of the class's
 * own.
 *
 * It calls `sub_13300` and `sub_110D0`. It runs a round `0xF` times: each
 * round, it writes one field and moves its variable on.  Its first
 * argument is the object, which the body keeps as `p0`.
 *
 * The class derives from `class_841820` through another class,
 * `class_844198_base`, whose pointer the destructor does not store: the
 * code does not say which it is.  The destructor and those above it,
 * inline in it, each store their class's vtable pointer; the root's comes
 * last.  The class's own store is kept too: a call follows it, and the
 * routine called may read the object.
 *
 * The class has a member with a destructor: the member at 0x14, whose
 * destructor is the routine at 0x006A11E8, called.  A class destroys its
 * members from the last to the first, then its base.  The form is
 * measured: with no classes of its own above the class, the draft does
 * not match (difference at 0xCAB6D).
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
 * The class's vtable is at 0x00844198 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 12 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0xCA720).  `-fno-rtti` is the
 *   vtables': their type-information words are zero.  `-fno-exceptions`
 *   keeps the file from naming the exception runtime, which the link does
 *   not place; it is not measured on the code.  `-ffunction-sections`
 *   places each function; it changes no instruction.
 * * The names.  `class_844198` and the other classes are named after the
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
 * * The loop.  Its form - `for` when it counts down the count register,
 *   `while` when its test comes first, `do` ...  `while` when the first
 *   round runs at once - and the width and signedness of its test are the
 *   code's, and give the disc's layout of the blocks.  Its variables are
 *   the values a round hands to the next, named by their order (`x`); the
 *   authors may have walked the same values another way - an index rather
 *   than a pointer, a count kept apart - that gives the same bytes.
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
 * * The other vtables.  `class_841820` and `class_844198_base` have no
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
void sub_110D0(char *);
void sub_13300(char *);
}

void class_844198::method_CA6E0()
{
    char *p0 = (char *)this;
    sub_13300(p0);
    char *q0 = p0 + 0x14;
    sub_110D0(q0);
    int x3 = 0;
    int i0;
    for (i0 = 0; i0 < 0xF; i0++) {
        *(unsigned char *)((p0 + x3) + 0x26) = 0;
        x3 += 8;
    }
}
