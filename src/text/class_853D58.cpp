/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x00853D58: `method_43E0C0`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_853D5813method_43E0C0Ev`
 * Address  : 0x0043E0C0
 * Extent   : 0x0043E0C0 .. 0x0043E108 (72 bytes, 18 instructions)
 * Symbol   : `_ZN12class_853D58D1Ev`, the destructor of the complete object
 * Address  : 0x0043E4C8
 * Extent   : 0x0043E4C8 .. 0x0043E4E0 (24 bytes, 6 instructions)
 * Symbol   : `_ZN12class_853D58D0Ev`, the deleting destructor
 * Address  : 0x0043E488
 * Extent   : 0x0043E488 .. 0x0043E4C8 (64 bytes, 16 instructions)
 * Callee   : `_ZdlPv`, at 0x002521D8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A542C, 0x008A5430, 0x008A5434, 0x008A5460 (disc),
 *            the slots of the TOC entries they read
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `_ZTV12class_853BD8`, at 0x00853BD8 (disc)
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Global   : `_ZN12class_853D5813method_43BFE8Ev`, at 0x00873658 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 160 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_853D58.cpp
 *     disc: match: 72 bytes at 0x43E0C0, and its TOC entries at 0x8A542C,
 *       0x8A5430, 0x8A5434, 0x8A5460
 *     disc: match: 24 bytes at 0x43E4C8, and its TOC entries at 0x8A542C,
 *       0x8A5430, 0x8A5434, 0x8A5460
 *     disc: match: 64 bytes at 0x43E488, and its TOC entries at 0x8A542C,
 *       0x8A5430, 0x8A5434, 0x8A5460
 *
 * What the code does
 * ------------------
 * `method_43E0C0` is the 17th function the class's vtable names after the
 * destructors, where `class_853BD8`'s has another: an override.
 *
 * It tests a condition: when it holds, it writes four fields.  Its first
 * argument is the object, which the body keeps as `p0`.
 *
 * The class derives from `class_853BD8`.  The destructor and those above
 * it, inline in it, each store their class's vtable pointer.  With two
 * classes or more between it and the root, the compiler leaves two
 * pointers of the classes above at the start of the object: the parent's,
 * stored through the object pointer, and the root's, `class_841820`,
 * through a copy of it the compiler zero-extends (docs/COMPILER.md, the
 * classes above a class).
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
 * The class's vtable is at 0x00853D58 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 17 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x43E0D5).  `-fno-strict-aliasing` is
 *   measured: without it the comparison fails (difference at 0x43E0CD).
 *   `-fno-rtti` is the vtables': their type-information words are zero.
 *   `-fno-exceptions` keeps the file from naming the exception runtime,
 *   which the link does not place; it is not measured on the code.
 *   `-ffunction-sections` places each function; it changes no
 *   instruction.
 * * The names.  `class_853D58` and the other classes are named after the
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
 *   sub_43E0C0_s0`, `struct sub_43E0C0_s1` stand for what a pointer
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
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The declarations.  The classes' layouts are unknown beyond the vtable
 *   pointer: what lies between is padding.  A method's prototype is the
 *   code's when a file gives the evidence, and `void ()` otherwise
 *   (classes.h).  The class's other methods are not declared, and the
 *   vtable the file emits, which holds only what the declarations give,
 *   is not compared.
 * * The other vtables.  `class_853BD8` is declared with a key function:
 *   its vtable and destructors come from other files, not from this one.
 *   `class_841820` and `class_853BD8_base` have no virtual function but
 *   their destructors, so no key function: the file emits their vtables
 *   and destructors too, as every file that needs them does, and claims
 *   neither; the linker keeps one copy.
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
struct sub_43E0C0_s0;
struct sub_43E0C0_s1;
struct sub_43E0C0_s0 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_43E0C0_s1 {
    char pad_0[0x1C];
    unsigned char f_1c;
    char pad_1d[0x73];
    float f_90;
};

extern struct sub_43E0C0_s0 g_10731D00[];
}

void class_853D58::method_43E0C0()
{
    struct sub_43E0C0_s1 *p0 = (struct sub_43E0C0_s1 *)this;
    char *q0 = (char *)p0 + 0x74;
    if (p0->f_1c != 0 && *(const unsigned int *)q0 == 2) {
        p0->f_90 = 1.0f;
        *(unsigned int *)q0 = 0;
        *(unsigned char *)(q0 + 0x8) = 1;
        *(float *)(q0 + 0x4) = g_10731D00->f_b4;
    }
}
