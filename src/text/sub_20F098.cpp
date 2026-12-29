/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with five tests: it calls eight functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_20F098`
 * Address  : 0x0020F098
 * Extent   : 0x0020F098 .. 0x0020F1B8 (288 bytes, 72 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_111F0`, at 0x000111F0 (disc)
 * Callee   : `sub_13180`, at 0x00013180 (disc)
 * Callee   : `sub_1F15F0`, at 0x001F15F0 (disc)
 * Callee   : `sub_1F1730`, at 0x001F1730 (disc)
 * Callee   : `sub_1F19F8`, at 0x001F19F8 (disc)
 * Callee   : `sub_1F1CC0`, at 0x001F1CC0 (disc)
 * Callee   : `sub_1F1E30`, at 0x001F1E30 (disc)
 * Callee   : `sub_1F3728`, at 0x001F3728 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x00896798 (disc), the TOC entry it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 288 bytes at
 *            0x0020F098 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x00896798.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_20F098.cpp
 *     disc: match: 288 bytes at 0x20F098, and its TOC entries at 0x896798
 *
 * What the code does
 * ------------------
 * It calls `sub_111F0` and `sub_1F1E30`. It tests `r1 != 0`: when it
 * holds, it returns `1`; otherwise it calls `sub_1F19F8` and tests again.
 * It returns an `int`.
 *
 * The extent
 * ----------
 * A frame and eight calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  Its last 4 bytes are a `nop` the assembler writes, and the
 * disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lfs f1,0x6860(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds a constant is the constant
 * itself, so the literal of the source is checked bit for bit.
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
 * * The arguments of `sub_1F15F0`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The arguments of `sub_1F1730`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r6` is its own.
 * * The arguments of `sub_1F1CC0`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4` is its own.
 * * The arguments of `sub_1F3728`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r7` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_20F098_s0` stands for what a pointer points to: only the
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
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_20F098` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_20F098_s0;
struct sub_20F098_s0 {
    char pad_0[0x14];
    char *f_14;
};

extern "C" {
extern void sub_111F0(void *);
extern unsigned char sub_13180(void *, int, float);
extern unsigned char sub_1F15F0(unsigned int, int);
extern unsigned char sub_1F1730(unsigned int);
extern unsigned char sub_1F19F8(unsigned int);
extern unsigned char sub_1F1CC0(unsigned int);
extern unsigned char sub_1F1E30(unsigned int, int);
extern unsigned char sub_1F3728(unsigned int, int);
}

extern "C" int sub_20F098(struct sub_20F098_s0 *p0)
{
    char *v0 = p0->f_14;
    sub_111F0(p0);
    unsigned char r1 = sub_1F1E30((unsigned int)p0->f_14, 0);
    if (r1 != 0) {
        return 1;
    } else {
        unsigned char r2 = sub_1F19F8((unsigned int)p0->f_14);
        char *q0 = v0 + 0x2C;
        if (r2 == 0) {
            unsigned char r3 = sub_13180(q0, 4, -1.0f);
            if (r3 == 0) {
                unsigned char r4 = sub_1F15F0((unsigned int)p0->f_14, 0);
                if (r4 == 0) {
                    unsigned char r5 = sub_1F1CC0((unsigned int)p0->f_14);
                    if (r5 == 0) {
                        unsigned char r6 =
                            sub_1F3728((unsigned int)p0->f_14, 0);
                        return (unsigned char)r6;
                    } else {
                        return 1;
                    }
                } else {
                    return 1;
                }
            } else {
                unsigned char r7 = sub_1F1730((unsigned int)p0->f_14);
                return (unsigned char)r7;
            }
        } else {
            return 1;
        }
    }
}
