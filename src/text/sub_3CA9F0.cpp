/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with five tests: it calls nine functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_3CA9F0`
 * Address  : 0x003CA9F0
 * Extent   : 0x003CA9F0 .. 0x003CAC48 (600 bytes, 150 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_24F208`, at 0x0024F208 (disc)
 * Callee   : `sub_24F4F8`, at 0x0024F4F8 (disc)
 * Callee   : `sub_24F6D8`, at 0x0024F6D8 (disc)
 * Callee   : `sub_24F8A8`, at 0x0024F8A8 (disc)
 * Callee   : `sub_24FBA8`, at 0x0024FBA8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_253048`, at 0x00253048 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A3A98 (disc), the first of the two TOC entries it reads
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 600 bytes at
 *            0x003CA9F0 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at 0x008A3A98.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_3CA9F0.cpp
 *     disc: match: 600 bytes at 0x3CA9F0, and its TOC entries at 0x8A3A98
 *
 * What the code does
 * ------------------
 * It looks two entries up in a table by their handles, with a routine the
 * compiler put in line. It calls `sub_253048`. It tests `v0 != 0`: when
 * it holds, it calls `sub_24F4F8` and `sub_24F8A8` and `sub_252E28` and
 * `sub_24F0E8` and writes two fields. It tests `v2 != 0`: when it holds,
 * it writes two fields and tests again. It calls a function through a
 * pointer.
 *
 * The extent
 * ----------
 * A frame and nine calls.  The start is in the module descriptor; the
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
 * `sub_24F208` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_24F4F8` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  `sub_24F6D8` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_24F8A8` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).  `sub_24FBA8` is not a function of the game but a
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
 * the stub groups and the import stubs).  Its last 4 bytes are a `nop`
 * the assembler writes, and the disc has it before the next function: the
 * compiler aligns on eight bytes a label only a branch reaches
 * (`.p2align 3`), the function's section takes that alignment, and its
 * size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r30,0x3B78(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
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
 * * The arguments of `sub_24F208`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8` is its own.
 * * The arguments of `sub_24F4F8`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8` is its own.
 * * The arguments of `sub_24F6D8`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7` is its own.
 * * The result of `sub_24F0E8`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The routine in line.  `sub_3CA9F0_find` stands for a routine whose
 *   body the compiler copied into its callers, this one among them: the
 *   low half of a handle is an index in a table, and a mask made of the
 *   two differences, not a test, gives 0 when the entry holds another
 *   handle.  Written with a test, or without a routine, the same work
 *   gives other bytes (docs/COMPILER.md, an entry looked up by its
 *   handle).  The disc has no copy of the routine on its own, so its
 *   name, the types of the table and of its entries,
 *   `struct sub_3CA9F0_table` and `struct sub_3CA9F0_item`, and the
 *   fields the code does not reach are not known.
 * * The object returned.  `sub_24F0E8` returns
 *   `struct sub_3CA9F0_handle`, a class of one word with a destructor of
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
 *   `struct sub_3CA9F0_l1`, `struct sub_3CA9F0_s0`,
 *   `struct sub_3CA9F0_s1`, `struct sub_3CA9F0_s2`,
 *   `struct sub_3CA9F0_s3`, `struct sub_3CA9F0_s4`,
 *   `struct sub_3CA9F0_s5`, `struct sub_3CA9F0_s6`,
 *   `struct sub_3CA9F0_s7`, `struct sub_3CA9F0_s8` stand for what a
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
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
 * * The name.  `sub_3CA9F0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_3CA9F0_handle {
    unsigned int f_0;
    ~sub_3CA9F0_handle() {}
};

struct sub_3CA9F0_item {
    char pad_0[0x64];
    unsigned int f_64;
    char pad_68[0x118];
};

struct sub_3CA9F0_table {
    struct sub_3CA9F0_item *f_0;
    char pad_4[0xC];
    unsigned int f_10;
};

struct sub_3CA9F0_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
} __attribute__((aligned(16)));

struct sub_3CA9F0_s0;
struct sub_3CA9F0_s1;
struct sub_3CA9F0_s2;
struct sub_3CA9F0_s3;
struct sub_3CA9F0_s4;
struct sub_3CA9F0_s5;
struct sub_3CA9F0_s6;
struct sub_3CA9F0_s7;
struct sub_3CA9F0_s8;
struct sub_3CA9F0_s0 {
    char pad_0[0x58];
    char *f_58;
};
struct sub_3CA9F0_s1 {
    char pad_0[0x18];
    char *f_18;
};
struct sub_3CA9F0_s2 {
    char pad_0[0x40];
    struct sub_3CA9F0_s6 *f_40;
    char pad_44[0x8C];
    float f_d0;
    char pad_d4[0x78];
    float f_14c;
};
struct sub_3CA9F0_s3 {
    char pad_0[0x40];
    struct sub_3CA9F0_s7 *f_40;
    char pad_44[0x8C];
    float f_d0;
    char pad_d4[0x78];
    float f_14c;
};
struct sub_3CA9F0_s4 {
    char pad_0[0xC];
    char *f_c;
};
struct sub_3CA9F0_s5 {
    struct sub_3CA9F0_s0 *f_0;
};
struct sub_3CA9F0_s6 {
    struct sub_3CA9F0_s1 *f_0;
};
struct sub_3CA9F0_s7 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_3CA9F0_s8 {
    struct sub_3CA9F0_s4 *f_0;
    char pad_4[0x18];
    unsigned int f_1c;
    unsigned int f_20;
    char pad_24[0x8];
    float f_2c;
    float f_30;
    unsigned char f_34;
};

extern "C" {
extern struct sub_3CA9F0_table g_1064FC80[];
extern struct sub_3CA9F0_handle sub_24F0E8(void *);
extern unsigned char sub_24F208(void *, int);
extern void sub_24F4F8(void *, int);
extern void sub_24F6D8(void *, int);
extern void sub_24F8A8(void *, int);
extern void sub_24FBA8(void *, int, int);
extern void sub_252E28(void *, int);
extern void sub_253048(void *, int);
}

static inline char *sub_3CA9F0_find(unsigned int h)
{
    unsigned int i = h & 0xFFFF;
    struct sub_3CA9F0_item *item;

    if (i > g_1064FC80->f_10) {
        return 0;
    }
    item = g_1064FC80->f_0 + i;
    return (char *)((unsigned int)item
            & ~((int)((item->f_64 - h) | (h - item->f_64)) >> 31));
}

extern "C" void sub_3CA9F0(struct sub_3CA9F0_s8 *p0)
{
    struct sub_3CA9F0_l1 l1;
    char *q0 = (char *)p0 + 0x36;
    sub_253048(q0, 0);
    struct sub_3CA9F0_s3 *v0 =
        (struct sub_3CA9F0_s3 *)(sub_3CA9F0_find(p0->f_20));
    if (v0 != 0) {
        v0->f_14c = 1.0f;
        v0->f_d0 = p0->f_30;
        sub_24F4F8(v0, 0);
        sub_24F8A8(v0, 0);
        struct sub_3CA9F0_s7 *v1 = v0->f_40;
        sub_252E28(&l1, 0x5A);
        l1.f_0 = v1->f_14;
        l1.f_64 = 1;
        sub_24F0E8(&l1);
    }
    struct sub_3CA9F0_s2 *v2 =
        (struct sub_3CA9F0_s2 *)(sub_3CA9F0_find(p0->f_1c));
    if (v2 != 0) {
        v2->f_14c = 1.0f;
        v2->f_d0 = p0->f_2c;
        if (p0->f_34 != 0) {
            struct sub_3CA9F0_s6 *v3 = v2->f_40;
            struct sub_3CA9F0_s1 *v4 = v3->f_0;
            char *v5 = v4->f_18;
            ((void (*)(void *))v5)(v3);
        } else {
            if (v2->f_40 != 0) {
                unsigned char r5 = sub_24F208(v2->f_40, 0xE9);
                if (r5 != 0) {
                    struct sub_3CA9F0_s5 *v6 =
                        (struct sub_3CA9F0_s5 *)v2->f_40;
                    struct sub_3CA9F0_s0 *v7 = v6->f_0;
                    char *v8 = v7->f_58;
                    int r8 = ((int (*)(void *, int))v8)(v6, 0x19);
                    sub_24FBA8(v6, (int)r8, 1);
                }
            }
            sub_24F6D8(v2, 0);
        }
    }
    struct sub_3CA9F0_s4 *v9 = p0->f_0;
    char *v10 = v9->f_c;
    ((void (*)(void *))v10)(p0);
}
