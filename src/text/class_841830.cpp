/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A class with one override and its destructors: the override calls the
 * base's method and keeps a field of its argument; the destructor of the
 * complete object stores the base's vtable pointer, and the deleting
 * destructor does the same and frees the object.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place them, and a match in the package is not claimed
 * Symbol   : `_ZN12class_84183013method_61B6D0EiP6source`, the override
 * Address  : 0x000157D8
 * Extent   : 0x000157D8 .. 0x00015824 (76 bytes, 19 instructions)
 * Symbol   : `_ZN12class_841830D1Ev`, the destructor of the complete object
 * Address  : 0x00015828
 * Extent   : 0x00015828 .. 0x00015834 (12 bytes, 3 instructions)
 * Symbol   : `_ZN12class_841830D0Ev`, the deleting destructor
 * Address  : 0x00015838
 * Extent   : 0x00015838 .. 0x0001586C (52 bytes, 13 instructions)
 * Callee   : `_ZN12class_8562F013method_61B6D0EiP6source`, at 0x00014090 (disc)
 * Callee   : `_ZdlPv`, at 0x00013D20 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the functions
 * Slot     : 0x00887FB8 (disc), the TOC entry the destructors read
 * Global   : `_ZTV12class_8562F0`, at 0x008562F0 (disc)
 * Global   : `_ZN12class_8562F013method_61B6E8Ev`, at 0x0087B580 (disc)
 * Global   : `_ZN12class_8562F013method_61B6F0Ev`, at 0x0087B588 (disc)
 * Global   : `_ZN12class_8562F013method_61B6F8Ev`, at 0x0087B590 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 140 bytes of the
 *            three functions are reproduced at their addresses, and the
 *            linked TOC entry holds what the disc's holds at 0x00887FB8.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entry at the slot and the
 * TOC base at the disc's; each function is compared with the disc's bytes,
 * and so is the entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv class_841830.cpp
 *     disc: match: 76 bytes at 0x157D8, and its TOC entries at 0x887FB8
 *     disc: match: 12 bytes at 0x15828, and its TOC entries at 0x887FB8
 *     disc: match: 52 bytes at 0x15838, and its TOC entries at 0x887FB8
 *
 * What the code does
 * ------------------
 * The override hands its two arguments to the base's method, then copies
 * the word at offset 64 of the second into the object's field at offset
 * 16.  The destructor of the complete object is the base's inline
 * destructor, which stores the base's vtable pointer; the class's own
 * store comes first and the compiler drops it.  The deleting destructor
 * stores the same pointer and calls `operator delete`.
 *
 * The extent
 * ----------
 * The three functions are consecutive on the disc.  Each start is in the
 * module descriptor; each extent ends at the return or at the call that
 * ends it, and every byte of it is compared.  The word between the
 * override and the first destructor is alignment and is not counted.
 *
 * The class
 * ---------
 * The class's vtable is at 0x00841830 on the disc: a zero offset-to-top,
 * a zero type-information word, the descriptors of the two destructors,
 * of the override, then three of the base's methods.  The base's vtable
 * is at 0x008562F0, the same layout with the base's destructors and the
 * base's version of the method.  The destructors read the entry 8 bytes
 * past the start of the base's vtable, where the vtable pointer points.
 * The base's methods have a TOC of their own, which is why the call to
 * the base's method goes through the stub at 0x00014090 and restores
 * `r2` after it.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is measured: without it the
 *   override reloads the link register before its store to the object,
 *   and the comparison fails 48 bytes in; with it, the store comes first,
 *   as on the disc.  `-frename-registers` is measured too: without it the
 *   deleting destructor keeps the link register in `r0` and fails 13
 *   bytes in.  `-fno-rtti` is the vtables': their type-information words
 *   are zero.  `-fno-exceptions` is not shown by the code - the three
 *   functions compile to the same bytes with exceptions on - and it keeps
 *   the file from naming the exception runtime, which the link does not
 *   place.  `-ffunction-sections` places each function; it changes no
 *   instruction.
 * * The names.  `class_841830` and `class_8562F0` say where the classes'
 *   vtables are on the disc; `method_61B6D0` says where the base's
 *   version of the method is, and the other three methods are named the
 *   same way.  They are aliases, and the symbols the gate places are
 *   their mangled forms.
 * * The types.  The widths of the loads and stores are the code's.  The
 *   first argument of the method is handed on unextended, so it is
 *   written `int`; the second is extended as a pointer is.  The layouts
 *   are unknown beyond the offsets the code reads and writes, and the
 *   field is written in the class, not in its base.
 * * The base's other methods.  Their prototypes are unknown: the file
 *   names them only because the class's vtable, which the file emits,
 *   holds their descriptors.  The vtable itself is not compared yet.
 * * The other destructor.  The compiler also emits the destructor of
 *   the base object, the same code under another symbol; the disc keeps
 *   one copy, and only the complete object's is claimed.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct source {
    char pad[64];
    int value;
};

class class_8562F0 {
public:
    virtual ~class_8562F0() {}
    virtual void method_61B6D0(int, source *);
    virtual void method_61B6E8();
    virtual void method_61B6F0();
    virtual void method_61B6F8();
};

class class_841830 : public class_8562F0 {
public:
    virtual void method_61B6D0(int, source *);
    virtual ~class_841830();

    char pad[12];
    int value;
};

void class_841830::method_61B6D0(int a, source *b)
{
    class_8562F0::method_61B6D0(a, b);
    value = b->value;
}

class_841830::~class_841830()
{
}
