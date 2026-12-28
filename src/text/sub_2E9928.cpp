/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_2E9928`
 * Address  : 0x002E9928
 * Extent   : 0x002E9928 .. 0x002E9A30 (264 bytes, 66 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_253048`, at 0x00253048 (disc)
 * Callee   : `sub_2E9A88`, at 0x002E9A88 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x0089F894 (disc), the TOC entry it reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 264 bytes at
 *            0x002E9928 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x0089F894.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_2E9928.cpp
 *     disc: match: 264 bytes at 0x2E9928, and its TOC entries at 0x89F894
 *
 * What the code does
 * ------------------
 * It tests `p0->f_25c != 0`: when it holds, it tests again. It calls
 * `sub_2E9A88`.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24F0E8` is not a function of the game but a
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
 * The function reads one entry of the TOC, the first time with
 * `lwz r11,-0x68C(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a global is
 * relocated to the global, which the link places at its disc address.
 *
 * The frame
 * ---------
 * The local `l1` is in the frame of 304 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The arguments of `sub_252E28`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r9` is its own.
 * * The arguments of `sub_253048`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r9` is its own.
 * * The arguments of `sub_2E9A88`.  The code hands it two, more than the
 *   none its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r3`, `r4` before the
 *   call, and the compiler keeps no value nothing uses.
 * * The object returned.  `sub_24F0E8` returns
 *   `struct sub_2E9928_handle`, a class of one word with a destructor of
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
 *   `struct sub_2E9928_l1`, `struct sub_2E9928_s0`,
 *   `struct sub_2E9928_s1`, `struct sub_2E9928_s2` stand for what a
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
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_2E9928` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_2E9928_handle {
    unsigned int f_0;
    ~sub_2E9928_handle() {}
};

struct sub_2E9928_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
} __attribute__((aligned(16)));

struct sub_2E9928_s0;
struct sub_2E9928_s1;
struct sub_2E9928_s2;
struct sub_2E9928_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_2E9928_s1 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_2E9928_s2 {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[0x244];
    unsigned char f_25c;
    char pad_25d[0x23];
    unsigned int f_280;
    char pad_284[0x8];
    unsigned int f_28c;
    char pad_290[0x8];
    unsigned int f_298;
};

extern "C" {
extern struct sub_2E9928_s1 g_10731D00[];
extern struct sub_2E9928_handle sub_24F0E8(void *);
extern void sub_252E28(void *, int);
extern void sub_253048(void *, int);
extern void sub_2E9A88(void *, void *);
}

extern "C" void sub_2E9928(struct sub_2E9928_s2 *p0, int p1)
{
    struct sub_2E9928_l1 l1;
    if (p0->f_25c != 0) {
        struct sub_2E9928_s0 *q0 =
            (struct sub_2E9928_s0 *)((char *)p0 + 0x280);
        if (p0->f_280 != 3) {
            char *q1 = (char *)p0 + 0x28C;
            if (q0->f_0 == 2) {
                sub_253048(q1, 0);
            }
            sub_252E28(&l1, 0x1A);
            l1.f_0 = p0->f_14;
            l1.f_7e = 1;
            l1.f_64 = 1;
            struct sub_2E9928_handle h_0 = sub_24F0E8(&l1);
            p0->f_28c = h_0.f_0;
            q0->f_0 = 3;
            q0->f_8 = 1;
            q0->f_4 = g_10731D00->f_b4;
            p0->f_298 = 0;
        }
    }
    sub_2E9A88(p0, (void *)p1);
}
