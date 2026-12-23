/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with five tests: it calls seven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00690058
 * Extent   : 0x00690058 .. 0x006901F4 (412 bytes, 103 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_59E370`, at 0x0059E370 (disc)
 * Callee   : `sub_59E500`, at 0x0059E500 (disc)
 * Callee   : `sub_5F54E8`, at 0x005F54E8 (disc)
 * Callee   : `sub_5F5A88`, at 0x005F5A88 (disc)
 * Callee   : `sub_5F5CA8`, at 0x005F5CA8 (disc)
 * Callee   : `sub_5FAA38`, at 0x005FAA38 (disc)
 * Callee   : `sub_68E2A0`, at 0x0068E2A0 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AA35C (disc), the TOC entry it reads
 * Global   : `g_100292B4`, at 0x100292B4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 * Result   : **byte-exact on the disc**, the target.  The 412 bytes at
 *            0x00690058 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008AA35C.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_690058.c
 *     disc: match: 412 bytes at 0x690058, and its TOC entries at 0x8AA35C
 *
 * What the code does
 * ------------------
 * It tests `v0->f_c8 != 0`: when it holds, it calls `sub_5FAA38`. It
 * calls `sub_68E2A0`. It tests `v1->f_50 != 0xFFFF`: when it holds, it
 * calls `sub_59E500` and tests again. It writes one field. It tests
 * `(v6->f_10 & 2) != 0`: when it holds, it calls `sub_5F5CA8` and
 * `sub_5F5A88` and `sub_5F54E8`. It calls `sub_59E370` and writes one
 * field.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_59E370` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_59E500` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r6,-0x5B00(r2)`.  The base is the module descriptor's for this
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
 * The locals `l0` and `l1` are in the frame of 304 bytes, above the 112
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
 * * The constant.  `g_100292B4` is in the read-only data, and 14 entries
 *   of the TOC hold its address: several files name it, so it is declared
 *   `extern`, and the code reads it at run time.  Its extent and its
 *   meaning remain unknown (docs/ABI.md, what a TOC entry holds).
 * * The arguments of `sub_59E500`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r7` is its own.
 * * The arguments of `sub_5F54E8`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7`, `r8` is its own.
 * * The arguments of `sub_5F5CA8`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r8`, `r9` is its own.
 * * The arguments of `sub_5FAA38`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6`, `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_690058_l1`, `struct sub_690058_s0`,
 *   `struct sub_690058_s1`, `struct sub_690058_s2`,
 *   `struct sub_690058_s3`, `struct sub_690058_s4`,
 *   `struct sub_690058_s5`, `struct sub_690058_s6`,
 *   `struct sub_690058_s7`, `struct sub_690058_s8`,
 *   `struct sub_690058_s9` stand for what a pointer points to: only the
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
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_690058` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_690058_l1 {
    unsigned int f_0;
    char pad_4[96];
    unsigned int f_64;
    char pad_68[24];
};

struct sub_690058_s0;
struct sub_690058_s1;
struct sub_690058_s2;
struct sub_690058_s3;
struct sub_690058_s4;
struct sub_690058_s5;
struct sub_690058_s6;
struct sub_690058_s7;
struct sub_690058_s8;
struct sub_690058_s9;
struct sub_690058_s0 {
    unsigned int f_0;
};
struct sub_690058_s1 {
    char pad_0[0xC8];
    char *f_c8;
};
struct sub_690058_s2 {
    char pad_0[0x50];
    unsigned short f_50;
    char pad_52[0x2E];
    struct sub_690058_s6 *f_80;
    char pad_84[0x4];
    struct sub_690058_s7 *f_88;
};
struct sub_690058_s3 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_690058_s4 {
    char pad_0[0x54];
    struct sub_690058_s8 *f_54;
};
struct sub_690058_s5 {
    char pad_0[0x68];
    unsigned int f_68;
};
struct sub_690058_s6 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_690058_s7 {
    char pad_0[0x79];
    unsigned char f_79;
};
struct sub_690058_s8 {
    char pad_0[0x10];
    unsigned int f_10;
};
struct sub_690058_s9 {
    char pad_0[0x14];
    struct sub_690058_s2 *f_14;
};

extern struct sub_690058_s0 g_100292B4[];
extern void sub_59E370(unsigned int);
extern void sub_59E500(char *, char *);
extern void sub_5F54E8(char *, char *);
extern void sub_5F5A88(char *, int);
extern void sub_5F5CA8(char *, int);
extern void sub_5FAA38(char *, unsigned int, int);
extern void sub_68E2A0(char *, int);

void sub_690058(struct sub_690058_s9 *p0)
{
    char l0[16];
    struct sub_690058_l1 l1;
    struct sub_690058_s1 *v0 = p0->f_14;
    if (v0->f_c8 != 0) {
        sub_5FAA38(v0->f_c8, g_100292B4->f_0, 0);
    }
    sub_68E2A0(p0->f_14, 0);
    struct sub_690058_s2 *v1 = p0->f_14;
    if (v1->f_50 != 0xFFFF) {
        struct sub_690058_s6 *v2 = v1->f_80;
        struct sub_690058_s7 *v3 = v1->f_88;
        sub_59E500(v2, v3);
        if (v2 != 0) {
            v2->f_79 = (v2->f_79 & 0xFFFFFFF7);
        }
        if (v3 != 0) {
            v3->f_79 = (v3->f_79 & 0xFFFFFFF7);
        } else {
        }
    }
    struct sub_690058_s3 *v4 = p0->f_14;
    v4->f_68 = (v4->f_68 | 2);
    struct sub_690058_s4 *v5 = p0->f_14;
    struct sub_690058_s8 *v6 = v5->f_54;
    if ((v6->f_10 & 2) != 0) {
        char *q0 = (char *)p0 + 0x18;
        sub_5F5CA8(q0, 0);
        sub_5F5A88(&l1, 0x27);
        l1.f_0 = p0->f_14;
        l1.f_64 = 1;
        sub_5F54E8(l0, &l1);
    }
    struct sub_690058_s5 *v7 = p0->f_14;
    v7->f_68 = (v7->f_68 & 0xFFFFFFBF);
    sub_59E370(p0->f_14);
}
