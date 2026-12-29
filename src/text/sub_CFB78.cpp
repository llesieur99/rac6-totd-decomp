/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls `sub_12730`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_CFB78`
 * Address  : 0x000CFB78
 * Extent   : 0x000CFB78 .. 0x000CFC88 (272 bytes, 68 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_12730`, at 0x00012730 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008904C0, 0x008904C4 (disc),
 *            the slots of the two TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 272 bytes at
 *            0x000CFB78 are reproduced, and the linked TOC entries hold
 *            what the disc's hold at their slots.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callee at
 * its retail address, its TOC entries at their slots and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_CFB78.cpp
 *     disc: match: 272 bytes at 0xCFB78, and its TOC entries at 0x8904C0,
 *       0x8904C4
 *
 * What the code does
 * ------------------
 * It tests `f0 < 0.0f`: when it holds, it does nothing more; otherwise it
 * calls `sub_12730`. It returns a `struct sub_CFB78_vec4_fffi`.
 *
 * The extent
 * ----------
 * A frame and one call.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.
 *
 * The TOC
 * -------
 * The function reads two entries of the TOC, the first time with
 * `lfs f0,0x58C(r2)`; they follow each other, but the code first reads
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
 * entries are compared too: an entry that holds a constant is the
 * constant itself, so the literal of the source is checked bit for bit.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 176 bytes, above the 112 bytes it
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
 * * The arguments of `sub_12730`.  The code hands it four, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The returned structure.  The function returns
 *   `struct sub_CFB78_vec4_fffi`: GCC passes the address the caller
 *   receives it at as a hidden first argument, in `r3`, and gives that
 *   place to the local every `return` names.  It extends the address
 *   first and copies it back last, as the disc does; it extends one the
 *   function takes and returns last (docs/COMPILER.md, a structure
 *   returned in memory).  Its fields' types are those the code writes;
 *   its name is not known.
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
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_CFB78` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_CFB78_vec4_fffi {
    float x;
    float y;
    float z;
    unsigned int w;
} __attribute__((aligned(16)));

static inline struct sub_CFB78_vec4_fffi sub_CFB78_vec4_fffi(float x,
                                                             float y,
                                                             float z,
                                                             unsigned int w)
{
    struct sub_CFB78_vec4_fffi v;
    v.x = x;
    v.y = y;
    v.z = z;
    v.w = w;
    return v;
}

extern "C" {
extern void sub_12730(struct sub_CFB78_vec4_fffi *, void *, float, int);
}

extern "C" struct sub_CFB78_vec4_fffi sub_CFB78(char *p1,
                                                char *p2,
                                                float f0,
                                                unsigned char p4)
{
    struct sub_CFB78_vec4_fffi out;
    struct sub_CFB78_vec4_fffi l0;
    char *q0 = p1 + 0x30;
    if (f0 < 0.0f) {
        char *v0 = *(char *const *)p2;
        out = sub_CFB78_vec4_fffi((((f0 + 1.0f) * (*(const float *)v0 - *(
            const float *)q0)) + *(const float *)q0), (((f0 + 1.0f) * (*(const
            float *)(v0 + 0x4) - *(const float *)(q0 + 0x4))) + *(const float
            *)(q0 + 0x4)), (((f0 + 1.0f) * (*(const float *)(v0 + 0x8) - *(
            const float *)(q0 + 0x8))) + *(const float *)(q0 + 0x8)), *(const
            unsigned int *)(q0 + 0xC));
    } else {
        sub_12730(&l0, p2, f0, (unsigned char)p4);
        out = l0;
    }
    return out;
}
