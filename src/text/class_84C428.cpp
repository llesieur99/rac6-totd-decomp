/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * The class whose vtable is at 0x0084C428: `method_25A868`, a virtual
 * method of its own, and the two destructors the compiler emits in the
 * file that defines it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not
 *            claimed
 * Symbol   : `_ZN12class_84C42813method_25A868Ev`
 * Address  : 0x0025A868
 * Extent   : 0x0025A868 .. 0x0025A964 (252 bytes, 63 instructions)
 * Symbol   : `_ZN12class_84C428D1Ev`, the destructor of the complete object
 * Address  : 0x0025AC20
 * Extent   : 0x0025AC20 .. 0x0025AC38 (24 bytes, 6 instructions)
 * Symbol   : `_ZN12class_84C428D0Ev`, the deleting destructor
 * Address  : 0x0025AC38
 * Extent   : 0x0025AC38 .. 0x0025AC78 (64 bytes, 16 instructions)
 * Callee   : `sub_24F998`, at 0x0024F998 (disc)
 * Callee   : `sub_24FBE8`, at 0x0024FBE8 (disc)
 * Callee   : `sub_24FC08`, at 0x0024FC08 (disc)
 * Callee   : `sub_250F08`, at 0x00250F08 (disc)
 * Callee   : `sub_251D48`, at 0x00251D48 (disc)
 * Callee   : `sub_252388`, at 0x00252388 (disc)
 * Callee   : `sub_2525E8`, at 0x002525E8 (disc)
 * Callee   : `sub_252858`, at 0x00252858 (disc)
 * Callee   : `_ZdlPv`, at 0x002521D8 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008982B0, 0x008982B4, 0x008982B8, 0x008982BC,
 *            0x008982C0, 0x008982C4, 0x008982C8, 0x008982CC, 0x008982E0 (disc),
 *            the slots of the TOC entries they read
 * Global   : `g_10060CEC`, at 0x10060CEC (disc)
 * Global   : `g_10060D3C`, at 0x10060D3C (disc)
 * Global   : `_ZTV12class_8567F0`, at 0x008567F0 (disc)
 * Global   : `_ZN12class_8567F013method_65C868Ev`, at 0x0087D2F0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 340 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_84C428.cpp
 *     disc: match: 252 bytes at 0x25A868, and its TOC entries at 0x8982B0,
 *       0x8982B4, 0x8982B8, 0x8982BC, 0x8982C0, 0x8982C4, 0x8982C8, 0x8982CC,
 *       0x8982E0
 *     disc: match: 24 bytes at 0x25AC20, and its TOC entries at 0x8982B0,
 *       0x8982B4, 0x8982B8, 0x8982BC, 0x8982C0, 0x8982C4, 0x8982C8, 0x8982CC,
 *       0x8982E0
 *     disc: match: 64 bytes at 0x25AC38, and its TOC entries at 0x8982B0,
 *       0x8982B4, 0x8982B8, 0x8982BC, 0x8982C0, 0x8982C4, 0x8982C8, 0x8982CC,
 *       0x8982E0
 *
 * What the code does
 * ------------------
 * `method_25A868` is the 15th function the class's vtable names after the
 * destructors, past the end of `class_8567F0`'s: a method of the class's
 * own.
 *
 * It writes the float constant 200.0 into the float field at 0x0 of the
 * member 0x70 bytes into its first argument; it writes the float constant
 * 135.0 into the float field at 0x4 of the member 0x70 bytes into its
 * first argument; it writes the float constant 800.0 into the float field
 * at 0x8 of the member 0x70 bytes into its first argument; it writes the
 * float constant 185.0 into the float field at 0xC of the member 0x70
 * bytes into its first argument. It calls `sub_252858` and passes it two
 * arguments: the address 0x6C bytes into its first argument and 1. It
 * then calls `sub_2525E8` and passes it three arguments: the address 0x6C
 * bytes into its first argument; the 32-bit field at 0x0 of the global
 * `g_10060CEC`; and 0. It then calls `sub_24FBE8` and passes it three
 * arguments: the address 0x6C bytes into its first argument; the float
 * constant 0.0; and the float constant 0.5. It then calls `sub_24FC08`
 * and passes it two arguments: the address 0x6C bytes into its first
 * argument and 1. It then calls `sub_252388` and passes it two arguments:
 * the address 0x6C bytes into its first argument and the float field at
 * 0x0 of the global `g_10060D3C`. It then calls `sub_251D48` and passes
 * it two arguments: the address 0x6C bytes into its first argument and 1.
 * It then calls `sub_24F998` and passes it the address 0x6C bytes into
 * its first argument. It then calls `sub_250F08` and passes it two
 * arguments: its first argument and the address 0x6C bytes into its first
 * argument. It writes the float constant 0.0 into the float field at
 * 0x110 of the object its first argument points to.  Its first argument
 * is the object, which the body keeps as `p0`.
 *
 * The class derives from `class_8567F0`.  The destructor and those above
 * it, inline in it, each store their class's vtable pointer; the root's
 * comes last, and the compiler drops the ones before it.
 *
 * The class has a member with a destructor: the member at 0x6C, of a
 * class whose inline destructor stores the vtable pointer of
 * `class_8567F0`.  A class destroys its members from the last to the
 * first, then its base.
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
 * The class's vtable is at 0x0084C428 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the destructor of the
 * complete object and of the deleting destructor, then 17 more.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-frename-registers` is measured: without it the
 *   comparison fails (difference at 0x25A868).  `-fno-strict-aliasing` is
 *   measured: without it the comparison fails (difference at 0x25A874).
 *   `-fno-rtti` is the vtables': their type-information words are zero.
 *   `-fno-exceptions` keeps the file from naming the exception runtime,
 *   which the link does not place; it is not measured on the code.
 *   `-ffunction-sections` places each function; it changes no
 *   instruction.
 * * The names.  `class_84C428` and the other classes are named after the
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
 * * The arguments of `sub_2525E8`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The arguments of `sub_252858`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The types.  The widths of the loads and stores are the code's; `char
 *   *` is written for the pointers, and a pointer and a 32-bit integer
 *   often give the same bytes.  The objects' layouts are unknown, so the
 *   fields are reached by their offsets.
 * * The globals.  Their types are not known: each is reached as bytes,
 *   and no structure is invented for any.  `g_` and the address on the
 *   disc make their aliases.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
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
 *   other files, not from this one.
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

/* vtable at 0x0084C428; its key function is `method_25A868`, which its file defines */
class class_84C428 : public class_8567F0 {
public:
    virtual ~class_84C428() {}
    virtual void method_25A868();
    char pad_4[0x68];
    class_8567F0_member m_6c;
};

extern "C" {
extern char g_10060CEC[];
extern char g_10060D3C[];
void sub_24F998(char *);
void sub_24FBE8(char *, float, float);
void sub_24FC08(char *, int);
void sub_250F08(char *, char *);
void sub_251D48(char *, int);
void sub_252388(char *, float);
void sub_2525E8(char *, unsigned int, int);
void sub_252858(char *, int);
}

void class_84C428::method_25A868()
{
    char *p0 = (char *)this;
    char *q0 = p0 + 0x70;
    char *q1 = p0 + 0x6C;
    *(float *)q0 = 200.0f;
    *(float *)(q0 + 0x4) = 135.0f;
    *(float *)(q0 + 0x8) = 800.0f;
    *(float *)(q0 + 0xC) = 185.0f;
    sub_252858(q1, 1);
    sub_2525E8(q1, *(const unsigned int *)g_10060CEC, 0);
    sub_24FBE8(q1, 0.0f, 0.5f);
    sub_24FC08(q1, 1);
    sub_252388(q1, *(const float *)g_10060D3C);
    sub_251D48(q1, 1);
    sub_24F998(q1);
    sub_250F08(p0, q1);
    *(float *)(p0 + 0x110) = 0.0f;
}
