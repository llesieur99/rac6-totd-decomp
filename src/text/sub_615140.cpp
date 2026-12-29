/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_615140`
 * Address  : 0x00615140
 * Extent   : 0x00615140 .. 0x00615270 (304 bytes, 76 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5C3A68`, at 0x005C3A68 (disc)
 * Callee   : `sub_5C3A78`, at 0x005C3A78 (disc)
 * Callee   : `sub_7C006C`, at 0x007C006C (disc)
 * Callee   : `sub_7CCBC0`, at 0x007CCBC0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 304 bytes at
 *            0x00615140 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_615140.cpp
 *     disc: match: 304 bytes at 0x615140
 *
 * What the code does
 * ------------------
 * It calls `sub_5C3A78`. It tests `r0 != 0`: when it holds, it calls
 * `sub_7CCBC0` and `sub_7C006C` and tests again. It calls `sub_5C3A68`
 * and `sub_7CCBC0` and `sub_7C006C`. It tests `r5 == 0`: when it holds,
 * it writes one field and returns `0`. It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The frame
 * ---------
 * The locals `l0` and `l1` are in the frame of 208 bytes, above the 112
 * bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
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
 * * The arguments of `sub_5C3A68`.  The code hands it none, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r3` is its own.
 * * The arguments of `sub_5C3A78`.  The code hands it none, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r9` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_615140_l1`, `struct sub_615140_s0` stand for what a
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
 * * The name.  `sub_615140` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_615140_l1 {
    unsigned long long f_0;
    unsigned char f_8;
    char pad_9[3];
    unsigned int f_c;
    unsigned int f_10;
    unsigned int f_14;
    unsigned int f_18;
    unsigned int f_1c;
};

struct sub_615140_s0;
struct sub_615140_s0 {
    unsigned int f_0;
};

extern "C" {
extern char *sub_5C3A68(void);
extern char *sub_5C3A78(void);
extern int sub_7C006C(void *, int);
extern char *sub_7CCBC0(void *,
                        struct sub_615140_l1 *,
                        void *,
                        int,
                        unsigned int *);
}

extern "C" int sub_615140(int p0, struct sub_615140_s0 *p1)
{
    unsigned int l0;
    struct sub_615140_l1 l1;
    l1.f_0 = 1;
    l1.f_8 = 0x7F;
    l1.f_14 = 0;
    l1.f_c = 0;
    l1.f_10 = 0;
    l1.f_1c = 0;
    l1.f_18 = 0;
    char *r0 = sub_5C3A78();
    if (r0 != 0) {
        char *r1 = sub_7CCBC0(r0, &l1, (void *)p0, 1, &l0);
        int r2 = sub_7C006C(r1, 0);
        if (r2 == 0) {
            p1->f_0 = l0;
            return 0;
        }
    }
    char *r3 = sub_5C3A68();
    char *r4 = sub_7CCBC0(r3, &l1, (void *)p0, 1, &l0);
    int r5 = sub_7C006C(r4, 0);
    if (r5 == 0) {
        p1->f_0 = l0;
        return 0;
    }
    return -2;
}
