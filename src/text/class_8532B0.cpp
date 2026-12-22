/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x008532B0: `method_4343F8`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_8532B013method_4343F8Ev`
 * Address  : 0x004343F8
 * Extent   : 0x004343F8 .. 0x00434484 (140 bytes, 35 instructions)
 * Symbol   : `_ZN12class_8532B0D1Ev`, the destructor of the complete object
 * Address  : 0x00434488
 * Extent   : 0x00434488 .. 0x00434494 (12 bytes, 3 instructions)
 * Symbol   : `_ZN12class_8532B0D0Ev`, the deleting destructor
 * Address  : 0x00434498
 * Extent   : 0x00434498 .. 0x004344CC (52 bytes, 13 instructions)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_2513F8`, at 0x002513F8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `_ZdlPv`, at 0x002521D8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x008A5178 (disc), the TOC entry they read
 * Global   : `_ZTV12class_841820`, at 0x00841820 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 204 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_8532B0.cpp
 *     disc: match: 140 bytes at 0x4343F8, and its TOC entries at 0x8A5178
 *     disc: match: 12 bytes at 0x434488, and its TOC entries at 0x8A5178
 *     disc: match: 52 bytes at 0x434498, and its TOC entries at 0x8A5178
 *
 * What the code does
 * ------------------
 * `method_4343F8` is the first function the class's vtable names after
 * the destructors, past the end of `class_841820`'s: a method of the
 * class's own.
 *
 * It calls `sub_2513F8` and passes it its first argument. It then calls
 * `sub_252E28` and passes it two arguments: the address of a local of its
 * frame and 1. It writes the 32-bit field at 0x14 of its first argument
 * into a local of its frame; it writes 1 into a local of its frame; it
 * writes 1 into a local of its frame. It then calls `sub_24F0E8` and
 * passes it two arguments: the address of a local of its frame and the
 * address of a local of its frame. It copies a local of its frame to the
 * 16-bit field at 0x1E of the object its first argument points to; it
 * copies a local of its frame to the 16-bit field at 0x20 of the object
 * its first argument points to.  Its first argument is the object, which
 * the body keeps as `p0`.
 *
 * The class derives from `class_841820` through another class,
 * `class_8532B0_base`, whose pointer the destructor does not store: the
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
 * The class's vtable is at 0x008532B0 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 16 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x4343FD).  `-fno-strict-aliasing` is
 *   measured: without it the comparison fails (difference at 0x434464).
 *   `-fno-rtti` is the vtables': their type-information words are zero.
 *   `-fno-exceptions` keeps the file from naming the exception runtime,
 *   which the link does not place; it is not measured on the code.
 *   `-ffunction-sections` places each function; it changes no
 *   instruction.
 * * The names.  `class_8532B0` and the other classes are named after the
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
 * * The arguments of `sub_24F0E8`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r7` is its own.
 * * The arguments of `sub_252E28`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.  `struct
 *   sub_4343F8_l0`, `struct sub_4343F8_l1` stand for what a pointer
 *   points to: only the fields the code reaches are written, at their
 *   offsets, named by them, with padding between them; the rest of the
 *   layout is unknown.  The code reaches the fields through the structure
 *   because the compiler then keeps each field's offset in the load or
 *   store that uses it, as the disc does; a byte pointer plus an offset
 *   makes it compute the address apart when the code reaches the same
 *   field twice.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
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
 * * The other vtables.  `class_841820` and `class_8532B0_base` have no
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
struct sub_4343F8_l0 {
    unsigned short f_0;
    unsigned short f_2;
    char pad_4[12];
};
struct sub_4343F8_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f[1];
};

void sub_24F0E8(struct sub_4343F8_l0 *, char *);
void sub_2513F8(char *);
void sub_252E28(char *, int);
}

void class_8532B0::method_4343F8()
{
    char *p0 = (char *)this;
    struct sub_4343F8_l0 l0;
    struct sub_4343F8_l1 l1;
    sub_2513F8(p0);
    sub_252E28((char *)(&l1), 1);
    l1.f_7e = 1;
    l1.f_0 = *(const unsigned int *)(p0 + 0x14);
    l1.f_64 = 1;
    sub_24F0E8((struct sub_4343F8_l0 *)(&l0), (char *)(&l1));
    *(unsigned short *)(p0 + 0x1E) = l0.f_0;
    *(unsigned short *)(p0 + 0x20) = l0.f_2;
}
