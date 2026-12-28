/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_220EF8`
 * Address  : 0x00220EF8
 * Extent   : 0x00220EF8 .. 0x00220FC8 (208 bytes, 52 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_12960`, at 0x00012960 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00896C8C (disc), the TOC entry it reads
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 208 bytes at
 *            0x00220EF8 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x00896C8C.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_220EF8.cpp
 *     disc: match: 208 bytes at 0x220EF8, and its TOC entries at 0x896C8C
 *
 * What the code does
 * ------------------
 * It calls `sub_12960`. It tests `r0 != 0`: when it holds, it calls
 * `sub_137E0` and `sub_11070` and writes four fields.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r12,0x6D54(r2)`.  The base is the module descriptor's for this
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
 * The local `l1` is in the frame of 288 bytes, above the 112 bytes it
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
 * * The arguments of `sub_12960`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5` is its own.
 * * The arguments of `sub_137E0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8`, `r10` is its own.
 * * The result of `sub_11070`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The object returned.  `sub_11070` returns `struct sub_220EF8_handle`,
 *   a class of one word with a destructor of its own.  The caller hands
 *   over the address of a slot of its frame as a hidden first argument,
 *   and the compiler gives the slot of such a class the first place of
 *   the frame, as the disc has it; a plain structure's comes after the
 *   locals, in C and in C++.  The destructor is written empty, for the
 *   callers show nothing it does.  A copy constructor instead gives the
 *   same bytes; which the class has, and its name, are not known
 *   (docs/COMPILER.md, a small object returned in memory).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_220EF8_l1`, `struct sub_220EF8_s0`,
 *   `struct sub_220EF8_s1`, `struct sub_220EF8_s2`,
 *   `struct sub_220EF8_s3`, `struct sub_220EF8_s4`,
 *   `struct sub_220EF8_vec4` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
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
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_220EF8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_220EF8_handle {
    unsigned int f_0;
    ~sub_220EF8_handle() {}
};

struct sub_220EF8_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_220EF8_l1 {
    unsigned int f_0;
    char pad_4[88];
    unsigned int f_5c;
    char pad_60[4];
    unsigned int f_64;
    char pad_68[24];
} __attribute__((aligned(16)));

struct sub_220EF8_s0;
struct sub_220EF8_s1;
struct sub_220EF8_s2;
struct sub_220EF8_s3;
struct sub_220EF8_s4;
struct sub_220EF8_s0 {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};
struct sub_220EF8_s1 {
    char pad_0[0x70];
    struct sub_220EF8_vec4 f_70;
};
struct sub_220EF8_s2 {
    char pad_0[0xB4];
    float f_b4;
};
struct sub_220EF8_s3 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_220EF8_s4 {
    char pad_0[0x14];
    char *f_14;
    char pad_18[0x68];
    struct sub_220EF8_vec4 f_80;
};

extern "C" {
extern struct sub_220EF8_s2 g_10731D00[];
extern struct sub_220EF8_handle sub_11070(void *);
extern char *sub_12960(void *, int);
extern void sub_137E0(void *, int);
}

extern "C" void sub_220EF8(struct sub_220EF8_s4 *p0)
{
    struct sub_220EF8_l1 l1;
    char *v0 = p0->f_14;
    char *q0 = v0 + 0x8;
    struct sub_220EF8_s1 *r0 = (struct sub_220EF8_s1 *)sub_12960(q0, 0x69);
    struct sub_220EF8_s0 *q1 = (struct sub_220EF8_s0 *)((char *)p0 + 0x18);
    if (r0 != 0) {
        q1->f_0 = 1;
        q1->f_8 = 1;
        q1->f_4 = g_10731D00->f_b4;
        p0->f_80 = r0->f_70;
        sub_137E0(&l1, 0x74);
        struct sub_220EF8_s3 *v1 = (struct sub_220EF8_s3 *)p0->f_14;
        l1.f_5c = 0x13;
        l1.f_0 = v1->f_14;
        l1.f_64 = 1;
        sub_11070(&l1);
    }
}
