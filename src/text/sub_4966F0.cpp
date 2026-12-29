/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with three tests: it calls `sub_48F4C0`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_4966F0`
 * Address  : 0x004966F0
 * Extent   : 0x004966F0 .. 0x004967E8 (248 bytes, 62 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_48F4C0`, at 0x0048F4C0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 248 bytes at
 *            0x004966F0 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callee at its
 * retail address, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_4966F0.cpp
 *     disc: match: 248 bytes at 0x4966F0
 *
 * What the code does
 * ------------------
 * It tests `(int)v0 != 0x2FFFF`: when it holds, it tests again; otherwise
 * it returns `0`. It returns an `unsigned int`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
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
 * * The arguments of `sub_48F4C0`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r8`, `r9`, `r10` is its own.
 * * The arrays.  The code adds a sign-extended index to a base and keeps
 *   a displacement in the access: the element of an array member, which
 *   GCC adds to its base in 64 bits, where a pointer plus an integer is
 *   summed on 32 bits and extended again (`clrldi`).
 *   `struct sub_4966F0_a0`, `struct sub_4966F0_a1`,
 *   `struct sub_4966F0_a2`, `struct sub_4966F0_a3`,
 *   `struct sub_4966F0_a4` stand for what holds the array: GCC keeps the
 *   part of a member's offset that is a multiple of 16 with the index and
 *   the rest in the displacement, so the offsets are chosen to give the
 *   disc's split (docs/COMPILER.md, an element of an array member); the
 *   array's length, and the layout around it, are not known, and `[1]` is
 *   written.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_4966F0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_4966F0_a0 {
    unsigned int a[1];
};
struct sub_4966F0_a1 {
    unsigned int f_0;
    char pad_4[0x8];
};
struct sub_4966F0_a2 {
    char pad_0[0x10];
    struct sub_4966F0_a1 a[1];
};
struct sub_4966F0_a3 {
    char *f_0;
    char pad_4[0x8];
};
struct sub_4966F0_a4 {
    char pad_0[0x10];
    struct sub_4966F0_a3 a[1];
};

extern "C" {
extern int sub_48F4C0(void *);
}

extern "C" unsigned int sub_4966F0(char *p0, int p1)
{
    unsigned int v0 = ((struct sub_4966F0_a0 *)p0)->a[p1];
    if ((int)v0 != 0x2FFFF) {
        char *v1 =
            (char *)(((struct sub_4966F0_a2 *)p0)->a[(v0 & 0xFFFF) + 212].f_0);
        if ((int)v1 != 0) {
            int r0 = sub_48F4C0(v1);
            char *v2 =
                ((struct sub_4966F0_a4 *)p0)->a[(r0 & 0xFFFF) + 212].f_0;
            char *v3 = *(char *const *)(v2 + 0x50);
            char *v4 = *(char *const *)(v3 + 0x2C);
            char *v5 = *(char *const *)(v4 + 0x84);
            unsigned int v6 = *(const unsigned int *)(v5 + 0x58);
            if ((int)v6 != 0x2FFFF) {
                char *v7 =
                    ((struct sub_4966F0_a4 *)p0)->a[(v6 & 0xFFFF) + 212].f_0;
                unsigned int v8 = *(const unsigned int *)(v7 + 0x50);
                return v8;
            } else {
                return 0;
            }
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
