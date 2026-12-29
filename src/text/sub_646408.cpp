/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with nine tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_646408`
 * Address  : 0x00646408
 * Extent   : 0x00646408 .. 0x006465B0 (424 bytes, 106 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_59E1F0`, at 0x0059E1F0 (disc)
 * Callee   : `sub_59E4F0`, at 0x0059E4F0 (disc)
 * Callee   : `sub_59E820`, at 0x0059E820 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008A9A30, 0x008A9A5C, 0x008A9A60, 0x008A9A74 (disc),
 *            the slots of the four TOC entries it reads
 * Global   : `g_1064F424`, at 0x1064F424 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 424 bytes at
 *            0x00646408 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_646408.cpp
 *     disc: match: 424 bytes at 0x646408, and its TOC entries at 0x8A9A30,
 *       0x8A9A5C, 0x8A9A60, 0x8A9A74
 *
 * What the code does
 * ------------------
 * It tests `p0->f_3c != 0xFFFF`: when it holds, it tests again.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).  `sub_59E1F0` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_59E4F0` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_59E820` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lfs f0,-0x642C(r2)`; they do not follow each other.  The compiler
 * writes a file's entries in the order of their first use, so other
 * functions of the game's file read the entries between them first.  The
 * base is the module descriptor's for this function - one of the disc's
 * three - and the gate checks it; each slot is the base plus a
 * displacement of the code, the `Slots` line.  The gate compiles the file
 * to the compiler's assembly, gives each entry (`.tc32`) a section of its
 * own, and links each at the slot of the `Slots` line that holds its
 * value on the disc, one slot each; the SDK's linker computes the
 * displacements from the base, which it takes 0x8000 past the start of
 * the output's `.got`.  The bytes of the entries are compared too: an
 * entry that holds the address of a global is relocated to the global,
 * which the link places at its disc address; an entry that holds a
 * constant is the constant itself, so the literal of the source is
 * checked bit for bit.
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
 * * The arguments of `sub_59E1F0`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r10` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_646408_s0`, `struct sub_646408_s1`,
 *   `struct sub_646408_s2`, `struct sub_646408_s3`,
 *   `struct sub_646408_s4`, `struct sub_646408_s5`,
 *   `struct sub_646408_s6`, `struct sub_646408_s7` stand for what a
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
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_646408` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_646408_s0;
struct sub_646408_s1;
struct sub_646408_s2;
struct sub_646408_s3;
struct sub_646408_s4;
struct sub_646408_s5;
struct sub_646408_s6;
struct sub_646408_s7;
struct sub_646408_s0 {
    char pad_0[0x94];
    unsigned int f_94;
};
struct sub_646408_s1 {
    char pad_0[0x44];
    struct sub_646408_s4 *f_44;
};
struct sub_646408_s2 {
    char pad_0[0x40];
    struct sub_646408_s6 *f_40;
    char pad_44[0x50];
    unsigned int f_94;
};
struct sub_646408_s3 {
    char *f_0;
};
struct sub_646408_s4 {
    char pad_0[0x18];
    float f_18;
};
struct sub_646408_s5 {
    char pad_0[0x38];
    char *f_38;
};
struct sub_646408_s6 {
    struct sub_646408_s5 *f_0;
};
struct sub_646408_s7 {
    char pad_0[0x20];
    unsigned long long f_20;
    char pad_28[0x10];
    float f_38;
    unsigned short f_3c;
    char pad_3e[0x2];
    unsigned int f_40;
};

extern "C" {
extern struct sub_646408_s3 g_1064F424[];
extern int sub_59E1F0(unsigned int);
extern char *sub_59E4F0(unsigned int, unsigned int);
extern void sub_59E820(unsigned int, int, float);
}

extern "C" void sub_646408(struct sub_646408_s7 *p0, float f0)
{
    if (p0->f_3c != 0xFFFF) {
        if (p0->f_38 == 0.0f) {
            p0->f_38 = -1e+36f;
        } else {
            p0->f_38 = (p0->f_38 + f0);
        }
        if (p0->f_40 != 0x2FFFF) {
            char *v0 = g_1064F424->f_0;
            struct sub_646408_s0 *r0 =
                (struct sub_646408_s0 *)(((char
                        * (*)(unsigned long long))v0)(p0->f_20));
            if (r0 == 0) {
                if (p0->f_40 != 0x2FFFF) {
                    p0->f_3c = -1;
                    char *v1 = g_1064F424->f_0;
                    struct sub_646408_s2 *r3 =
                        (struct sub_646408_s2 *)(((char
                                * (*)(unsigned long long))v1)(p0->f_20));
                    if (r3 != 0) {
                        sub_59E820(r3->f_94, 0x10, 0.25f);
                        struct sub_646408_s6 *v2 = r3->f_40;
                        struct sub_646408_s5 *v3 = v2->f_0;
                        char *v4 = v3->f_38;
                        ((void (*)(void *))v4)(v2);
                    }
                }
            } else {
                unsigned int v5 = r0->f_94;
                int r1 = sub_59E1F0(v5);
                if (r1 == 0x2FFFF) {
                    if (p0->f_40 != r1) {
                        p0->f_3c = -1;
                        char *v6 = g_1064F424->f_0;
                        struct sub_646408_s2 *r3 =
                            (struct sub_646408_s2 *)(((char
                                    * (*)(unsigned long long))v6)(p0->f_20));
                        if (r3 != 0) {
                            sub_59E820(r3->f_94, 0x10, 0.25f);
                            struct sub_646408_s6 *v7 = r3->f_40;
                            struct sub_646408_s5 *v8 = v7->f_0;
                            char *v9 = v8->f_38;
                            ((void (*)(void *))v9)(v7);
                        }
                    }
                } else {
                    struct sub_646408_s1 *r2 =
                        (struct sub_646408_s1 *)(sub_59E4F0(v5, p0->f_40));
                    struct sub_646408_s4 *v10 = r2->f_44;
                    v10->f_18 = p0->f_38;
                }
            }
        }
    }
}
