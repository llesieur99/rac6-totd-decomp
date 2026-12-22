/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x00853150: `method_433000`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_85315013method_433000Ev`
 * Address  : 0x00433000
 * Extent   : 0x00433000 .. 0x00433068 (104 bytes, 26 instructions)
 * Symbol   : `_ZN12class_853150D1Ev`, the destructor of the complete object
 * Address  : 0x00433140
 * Extent   : 0x00433140 .. 0x0043314C (12 bytes, 3 instructions)
 * Symbol   : `_ZN12class_853150D0Ev`, the deleting destructor
 * Address  : 0x00433150
 * Extent   : 0x00433150 .. 0x00433184 (52 bytes, 13 instructions)
 * Callee   : `sub_2513F8`, at 0x002513F8 (disc)
 * Callee   : `_ZdlPv`, at 0x002521D8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A5108, 0x008A510C (disc),
 *            the slots of the TOC entries they read
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 168 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_853150.cpp
 *     disc: match: 104 bytes at 0x433000, and its TOC entries at 0x8A5108,
 *       0x8A510C
 *     disc: match: 12 bytes at 0x433140, and its TOC entries at 0x8A5108,
 *       0x8A510C
 *     disc: match: 52 bytes at 0x433150, and its TOC entries at 0x8A5108,
 *       0x8A510C
 *
 * What the code does
 * ------------------
 * `method_433000` is the first function the class's vtable names after
 * the destructors, past the end of `class_841820`'s: a method of the
 * class's own.
 *
 * It calls `sub_2513F8` and moves its variable on. It tests `p0->f_2c !=
 * 0`: when it holds, it moves its variable on. It writes three fields.
 * Its first argument is the object, which the body keeps as `p0`.
 *
 * The class derives from `class_841820` through another class,
 * `class_853150_base`, whose pointer the destructor does not store: the
 * code does not say which it is.  The destructor and those above it,
 * inline in it, each store their class's vtable pointer; the root's comes
 * last, and the compiler drops the ones before it.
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
 * The class's vtable is at 0x00853150 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 17 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x433005).  `-fno-strict-aliasing` is
 *   measured: without it the comparison fails (difference at 0x433020).
 *   `-fno-rtti` is the vtables': their type-information words are zero.
 *   `-fno-exceptions` keeps the file from naming the exception runtime,
 *   which the link does not place; it is not measured on the code.
 *   `-ffunction-sections` places each function; it changes no
 *   instruction.
 * * The names.  `class_853150` and the other classes are named after the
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
 *   sub_433000_s0`, `struct sub_433000_s1` stand for what a pointer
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
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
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
 *   pointer: what lies between is padding.  A method's prototype is the
 *   code's when a file gives the evidence, and `void ()` otherwise
 *   (classes.h).  The class's other methods are not declared, and the
 *   vtable the file emits, which holds only what the declarations give,
 *   is not compared.
 * * The other vtables.  `class_841820` and `class_853150_base` have no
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
struct sub_433000_s0;
struct sub_433000_s1;
struct sub_433000_s0 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_433000_s1 {
    char pad_0[0x2C];
    unsigned char f_2c;
};

extern struct sub_433000_s0 g_10731D00[];
void sub_2513F8(char *);
}

void class_853150::method_433000()
{
    struct sub_433000_s1 *p0 = (struct sub_433000_s1 *)this;
    unsigned int x0;
    sub_2513F8((char *)p0);
    char *q0 = (char *)p0 + 0x20;
    x0 = 0;
    if (p0->f_2c != 0) {
        x0 = 1;
    }
    *(unsigned int *)q0 = x0;
    *(unsigned char *)(q0 + 0x8) = 1;
    *(float *)(q0 + 0x4) = g_10731D00->f_b4;
}
