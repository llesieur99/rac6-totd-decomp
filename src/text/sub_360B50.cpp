/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls three functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_360B50`
 * Address  : 0x00360B50
 * Extent   : 0x00360B50 .. 0x00360C98 (328 bytes, 82 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_362848`, at 0x00362848 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A19F0 (disc), the TOC entry it reads
 * Global   : `g_10330740`, at 0x10330740 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 328 bytes at
 *            0x00360B50 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A19F0.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_360B50.cpp
 *     disc: match: 328 bytes at 0x360B50, and its TOC entries at 0x8A19F0
 *
 * What the code does
 * ------------------
 * It calls `sub_252E28` and `sub_24F0E8` and writes nine fields. It tests
 * `p0->f_30 == 0`: when it holds, it calls `sub_362848` and writes one
 * field.
 *
 * The extent
 * ----------
 * A frame and three calls.  The start is in the module descriptor; the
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
 * (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r3,0x1AD0(r2)`.  The base is the module descriptor's for this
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
 * The locals `l0` and `l1` are in the frame of 336 bytes, above the 112
 * bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flags.  `-fno-strict-aliasing` is the file's: the compiler keeps
 *   the loads and stores in the order the source gives them, as the disc
 *   has them, and the same source fails with every set of flags without
 *   it (docs/COMPILER.md, aliasing).  `-frename-registers` is the file's
 *   too: the same source without it fails.
 * * The language.  The file is C++, as the game's own files are where
 *   this function lies: classes and their destructors are found all
 *   around it, and the source names the executable keeps end in `.cpp`.
 *   The code does not show it: the same statements in C give the same
 *   bytes (docs/COMPILER.md, the language of the game's files).
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The arguments of `sub_24F0E8`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r7`, `r8` is its own.
 * * The arguments of `sub_362848`.  The code hands it four, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9`, `r10` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_360B50_l0`, `struct sub_360B50_l1`,
 *   `struct sub_360B50_s0`, `struct sub_360B50_s1`,
 *   `struct sub_360B50_s2`, `struct sub_360B50_vec4` stand for what a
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
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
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
 * * The name.  `sub_360B50` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_360B50_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

static inline struct sub_360B50_vec4 sub_360B50_vec4(float x,
                                                     float y,
                                                     float z,
                                                     float w)
{
    struct sub_360B50_vec4 v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

struct sub_360B50_l0 {
    unsigned int f_0;
    char pad_4[12];
};
struct sub_360B50_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[22];
    unsigned char f_7e;
    char pad_7f[1];
};

struct sub_360B50_s0;
struct sub_360B50_s1;
struct sub_360B50_s2;
struct sub_360B50_s0 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_360B50_s1 {
    char pad_0[0x4];
    unsigned int f_4;
    char pad_8[0x28];
    unsigned int f_30;
    char pad_34[0x14];
    float f_48;
    char pad_4c[0x14];
    float f_60;
    float f_64;
    float f_68;
    float f_6c;
    float f_70;
    float f_74;
    unsigned int f_78;
    unsigned char f_7c;
    char pad_7d[0x23];
    unsigned int f_a0;
};
struct sub_360B50_s2 {
    char pad_0[0x40];
    struct sub_360B50_s0 *f_40;
};

extern "C" {
extern char g_10330740[];
extern void sub_24F0E8(struct sub_360B50_l0 *, void *);
extern void sub_252E28(void *, unsigned int);
extern unsigned int sub_362848(void *, void *, struct sub_360B50_vec4, float);
}

extern "C" void sub_360B50(struct sub_360B50_s1 *p0,
                           struct sub_360B50_s2 *p1,
                           float f0,
                           float f1,
                           float f2,
                           float f3)
{
    struct sub_360B50_l0 l0;
    struct sub_360B50_l1 l1;
    struct sub_360B50_s0 *v0 = p1->f_40;
    sub_252E28(&l1, 0x11);
    l1.f_7e = 1;
    l1.f_0 = v0->f_14;
    l1.f_64 = 1;
    sub_24F0E8(&l0, &l1);
    p0->f_68 = f2;
    p0->f_4 = l0.f_0;
    p0->f_6c = f3;
    p0->f_7c = 0;
    p0->f_74 = p0->f_70;
    p0->f_60 = f0;
    p0->f_64 = f1;
    p0->f_a0 = 0;
    p0->f_78 = 0;
    if (p0->f_30 == 0) {
        unsigned int r2 =
            sub_362848(g_10330740,
                       p1,
                       sub_360B50_vec4(f0, f1, 0.0f, 0.0f),
                       p0->f_48);
        p0->f_a0 = r2;
    }
}
