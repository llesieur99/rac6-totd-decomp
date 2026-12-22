/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x008510E0: `method_388600`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_8510E013method_388600Ev`
 * Address  : 0x00388600
 * Extent   : 0x00388600 .. 0x00388654 (84 bytes, 21 instructions)
 * Symbol   : `_ZN12class_8510E0D1Ev`, the destructor of the complete object
 * Address  : 0x00388D18
 * Extent   : 0x00388D18 .. 0x00388D24 (12 bytes, 3 instructions)
 * Symbol   : `_ZN12class_8510E0D0Ev`, the deleting destructor
 * Address  : 0x00388D28
 * Extent   : 0x00388D28 .. 0x00388D5C (52 bytes, 13 instructions)
 * Callee   : `sub_2526F8`, at 0x002526F8 (disc)
 * Callee   : `_ZdlPv`, at 0x002521D8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A23AC (disc), the TOC entry they read
 * Global   : `_ZTV12class_8562F0`, at 0x008562F0 (disc)
 * Global   : `_ZN12class_8562F013method_61B6D0EiP6source`, at 0x0087B578 (disc)
 * Global   : `_ZN12class_8562F013method_61B6E8Ev`, at 0x0087B580 (disc)
 * Global   : `_ZN12class_8562F013method_61B6F0Ev`, at 0x0087B588 (disc)
 * Global   : `_ZN12class_8562F013method_61B6F8Ev`, at 0x0087B590 (disc)
 * Global   : `_ZN12class_8510E013method_61B6D0EiP6source`, at 0x00870850 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 148 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_8510E0.cpp
 *     disc: match: 84 bytes at 0x388600, and its TOC entries at 0x8A23AC
 *     disc: match: 12 bytes at 0x388D18, and its TOC entries at 0x8A23AC
 *     disc: match: 52 bytes at 0x388D28, and its TOC entries at 0x8A23AC
 *
 * What the code does
 * ------------------
 * `method_388600` is the seventh function the class's vtable names after
 * the destructors, where `class_8562F0`'s has another: an override.
 *
 * It calls `sub_2526F8` and writes one field.  Its first argument is the
 * object, which the body keeps as `p0`.
 *
 * The class derives from `class_8562F0` through another class,
 * `class_8510E0_base`, whose pointer the destructor does not store: the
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
 * The class's vtable is at 0x008510E0 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 10 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x388605).  `-fno-strict-aliasing` is
 *   measured: without it the comparison fails (difference at 0x388609).
 *   `-fno-rtti` is the vtables': their type-information words are zero.
 *   `-fno-exceptions` keeps the file from naming the exception runtime,
 *   which the link does not place; it is not measured on the code.
 *   `-ffunction-sections` places each function; it changes no
 *   instruction.
 * * The names.  `class_8510E0` and the other classes are named after the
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
 * * The record.  `struct sub_388600_ivec4` is 16 bytes aligned on 16 that
 *   the code copies whole: the compiler moves such a record in two
 *   registers that follow each other, two `ld` and then two `std`, as the
 *   disc does, where two doublewords copied apart take any two registers
 *   (docs/COMPILER.md, a record copied whole).  Its fields are not known:
 *   four `unsigned int` are written, and fields of four bytes or fewer
 *   give the same bytes.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.  `struct
 *   sub_388600_s0`, `struct sub_388600_s1` stand for what a pointer
 *   points to: only the fields the code reaches are written, at their
 *   offsets, named by them, with padding between them; the rest of the
 *   layout is unknown.  The code reaches the fields through the structure
 *   because the compiler then keeps each field's offset in the load or
 *   store that uses it, as the disc does; a byte pointer plus an offset
 *   makes it compute the address apart when the code reaches the same
 *   field twice.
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
 * * The other vtables.  `class_8562F0` is declared with a key function:
 *   its vtable and destructors come from other files, not from this one.
 *   `class_8510E0_base` has no virtual function but its destructors, so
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
struct sub_388600_ivec4 {
    unsigned int x;
    unsigned int y;
    unsigned int z;
    unsigned int w;
} __attribute__((aligned(16)));

struct sub_388600_s0;
struct sub_388600_s1;
struct sub_388600_s0 {
    char pad_0[0x630];
    struct sub_388600_ivec4 f_630;
};
struct sub_388600_s1 {
    char pad_0[0x10];
    struct sub_388600_s0 *f_10;
    char pad_14[0xC];
    struct sub_388600_ivec4 f_20;
};

void sub_2526F8(char *);
}

void class_8510E0::method_388600()
{
    struct sub_388600_s1 *p0 = (struct sub_388600_s1 *)this;
    sub_2526F8((char *)p0);
    struct sub_388600_s0 *v0 = p0->f_10;
    v0->f_630 = p0->f_20;
}
