/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_375790`
 * Address  : 0x00375790
 * Extent   : 0x00375790 .. 0x003758E8 (344 bytes, 86 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_253048`, at 0x00253048 (disc)
 * Callee   : `sub_3847F0`, at 0x003847F0 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A1EBC, 0x008A1EC0 (disc),
 *            the slots of the two TOC entries it reads
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 344 bytes at
 *            0x00375790 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_375790.cpp
 *     disc: match: 344 bytes at 0x375790, and its TOC entries at 0x8A1EBC,
 *       0x8A1EC0
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It calls `sub_253048`. It tests
 * `p0->f_24 <= 0.0f`: when it holds, it calls `sub_252E28` and
 * `sub_24F0E8` and tests again. It calls `sub_3847F0`.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).  `sub_24F0E8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_252E28` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_253048` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lfs f0,0x1FA0(r2)`; they follow each other, but the code first reads
 * them in another order than the disc lays them.  The compiler writes a
 * file's entries in the order of their first use, so another function of
 * the game's file reads one of them first, or the compiler's order of
 * their first use is not the code's.  The base is the module descriptor's
 * for this function - one of the disc's three - and the gate checks it;
 * each slot is the base plus a displacement of the code, the `Slots`
 * line.  The gate compiles the file to the compiler's assembly, gives
 * each entry (`.tc32`) a section of its own, and links each at the slot
 * of the `Slots` line that holds its value on the disc, one slot each;
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds a constant is the constant itself, so the literal
 * of the source is checked bit for bit.
 *
 * The frame
 * ---------
 * The local `l1` is in the frame of 288 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The result of `sub_24F0E8`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The routine in line.  `sub_375790_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_375790_table` and `struct sub_375790_item`, and the
 *   fields the code does not reach are not known.
 * * The object returned.  `sub_24F0E8` returns
 *   `struct sub_375790_handle`, a class of one word with a destructor of
 *   its own.  The caller hands over the address of a slot of its frame as
 *   a hidden first argument, and the compiler gives the slot of such a
 *   class the first place of the frame, as the disc has it; a plain
 *   structure's comes after the locals, in C and in C++.  The destructor
 *   is written empty, for the callers show nothing it does.  A copy
 *   constructor instead gives the same bytes; which the class has, and
 *   its name, are not known (docs/COMPILER.md, a small object returned in
 *   memory).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_375790_l1`, `struct sub_375790_s0`,
 *   `struct sub_375790_s1`, `struct sub_375790_s2`,
 *   `struct sub_375790_s3`, `struct sub_375790_s4` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_375790` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_375790_handle {
    unsigned int f_0;
    ~sub_375790_handle() {}
};

struct sub_375790_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_375790_table {
    struct sub_375790_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_375790_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
} __attribute__((aligned(16)));

struct sub_375790_s0;
struct sub_375790_s1;
struct sub_375790_s2;
struct sub_375790_s3;
struct sub_375790_s4;
struct sub_375790_s0 {
    char pad_0[0x98];
    char *f_98;
};
struct sub_375790_s1 {
    char pad_0[0x40];
    struct sub_375790_s3 *f_40;
};
struct sub_375790_s2 {
    char pad_0[0x58];
    unsigned int f_58;
};
struct sub_375790_s3 {
    struct sub_375790_s0 *f_0;
};
struct sub_375790_s4 {
    char pad_0[0x14];
    struct sub_375790_s2 *f_14;
    char pad_18[0xC];
    float f_24;
};

extern "C" {
extern struct sub_375790_table g_1064FC80[];
extern struct sub_375790_handle sub_24F0E8(void *);
extern void sub_252E28(void *, int);
extern void sub_253048(void *, int);
extern void sub_3847F0(void *);
}

static inline char *sub_375790_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_375790_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_375790(struct sub_375790_s4 *p0)
{
    struct sub_375790_l1 l1;
    char *q0 = (char *)p0 + 0x324;
    sub_253048(q0, 0);
    if (p0->f_24 <= 0.0f) {
        struct sub_375790_s2 *v0 = p0->f_14;
        struct sub_375790_s1 *v1 =
            (struct sub_375790_s1 *)(sub_375790_find(v0->f_58));
        if (v1 != 0) {
            struct sub_375790_s3 *v2 = v1->f_40;
            struct sub_375790_s0 *v3 = v2->f_0;
            char *v4 = v3->f_98;
            ((void (*)(void *, void *))v4)(v2, p0);
        }
        sub_252E28(&l1, 0x31);
        l1.f_0 = (unsigned int)p0->f_14;
        l1.f_64 = 1;
        sub_24F0E8(&l1);
    }
    sub_3847F0(p0);
}
