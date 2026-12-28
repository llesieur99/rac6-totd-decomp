/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_377C70`
 * Address  : 0x00377C70
 * Extent   : 0x00377C70 .. 0x00377D88 (280 bytes, 70 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_253048`, at 0x00253048 (disc)
 * Callee   : `sub_376100`, at 0x00376100 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A1F68 (disc), the first of the three TOC entries it reads
 * Global   : `g_10027BC0`, at 0x10027BC0 (disc)
 * Global   : `g_10027BE0`, at 0x10027BE0 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 280 bytes at
 *            0x00377C70 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A1F68.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_377C70.cpp
 *     disc: match: 280 bytes at 0x377C70, and its TOC entries at 0x8A1F68
 *
 * What the code does
 * ------------------
 * It looks an entry up in a table by its handle, with a routine the
 * compiler put in line. It calls `sub_252E28` and `sub_24F0E8` and
 * `sub_253048` and a function through a pointer and `sub_376100`.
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
 * The function reads three entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r29,0x2048(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes three four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address.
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
 * * The constant.  `g_10027BC0` is in the read-only data, and 258 entries
 *   of the TOC hold its address: several files name it, so it is declared
 *   `extern`, and the code reads it at run time.  Its extent and its
 *   meaning remain unknown (docs/ABI.md, what a TOC entry holds).
 * * The constant.  `g_10027BE0` is in the read-only data, and 258 entries
 *   of the TOC hold its address: several files name it, so it is declared
 *   `extern`, and the code reads it at run time.  Its extent and its
 *   meaning remain unknown (docs/ABI.md, what a TOC entry holds).
 * * The result of `sub_24F0E8`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The routine in line.  `sub_377C70_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_377C70_table` and `struct sub_377C70_item`, and the
 *   fields the code does not reach are not known.
 * * The object returned.  `sub_24F0E8` returns
 *   `struct sub_377C70_handle`, a class of one word with a destructor of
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
 *   `struct sub_377C70_l1`, `struct sub_377C70_s0`,
 *   `struct sub_377C70_s1`, `struct sub_377C70_s2`,
 *   `struct sub_377C70_s3`, `struct sub_377C70_s4`,
 *   `struct sub_377C70_s5` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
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
 * * The name.  `sub_377C70` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_377C70_handle {
    unsigned int f_0;
    ~sub_377C70_handle() {}
};

struct sub_377C70_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_377C70_table {
    struct sub_377C70_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_377C70_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
} __attribute__((aligned(16)));

struct sub_377C70_s0;
struct sub_377C70_s1;
struct sub_377C70_s2;
struct sub_377C70_s3;
struct sub_377C70_s4;
struct sub_377C70_s5;
struct sub_377C70_s0 {
    unsigned long long f_0;
};
struct sub_377C70_s1 {
    unsigned long long f_0;
};
struct sub_377C70_s2 {
    char pad_0[0x18];
    char *f_18;
};
struct sub_377C70_s3 {
    char pad_0[0x40];
    struct sub_377C70_s4 *f_40;
};
struct sub_377C70_s4 {
    struct sub_377C70_s2 *f_0;
};
struct sub_377C70_s5 {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x628];
    unsigned long long f_640;
};

extern "C" {
extern struct sub_377C70_s0 g_10027BC0[];
extern struct sub_377C70_s1 g_10027BE0[];
extern struct sub_377C70_table g_1064FC80[];
extern struct sub_377C70_handle sub_24F0E8(void *);
extern void sub_252E28(void *, int);
extern void sub_253048(void *, int);
extern void sub_376100(void *);
}

static inline char *sub_377C70_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_377C70_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_377C70(struct sub_377C70_s5 *p0)
{
    struct sub_377C70_l1 l1;
    sub_252E28(&l1, 0x31);
    l1.f_0 = p0->f_14;
    l1.f_64 = 1;
    sub_24F0E8(&l1);
    char *q0 = (char *)p0 + 0x6AA;
    sub_253048(q0, 0);
    struct sub_377C70_s3 *v0 =
        (struct sub_377C70_s3 *)(sub_377C70_find(((p0->f_640
                & g_10027BE0->f_0) >> g_10027BC0->f_0)));
    struct sub_377C70_s4 *v1 = v0->f_40;
    struct sub_377C70_s2 *v2 = v1->f_0;
    char *v3 = v2->f_18;
    ((void (*)(void *))v3)(v1);
    sub_376100(p0);
}
