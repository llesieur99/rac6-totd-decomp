/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with a loop and one test: it calls four functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_2F2250`
 * Address  : 0x002F2250
 * Extent   : 0x002F2250 .. 0x002F2350 (256 bytes, 64 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_24F5A8`, at 0x0024F5A8 (disc)
 * Callee   : `sub_24FA48`, at 0x0024FA48 (disc)
 * Callee   : `sub_251538`, at 0x00251538 (disc)
 * Callee   : `sub_252218`, at 0x00252218 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 256 bytes at
 *            0x002F2250 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_2F2250.cpp
 *     disc: match: 256 bytes at 0x2F2250
 *
 * What the code does
 * ------------------
 * It calls `sub_24FA48`. It runs rounds while `sub_251538(l0) != 0`
 * holds: each round, it calls `sub_252218` and tests again. It returns a
 * `char *`.
 *
 * The extent
 * ----------
 * A frame and four calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_24F5A8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_24FA48` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_251538` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  `sub_252218` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).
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
 * * The arguments of `sub_24F5A8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r5`, `r7`, `r8`, `r10` is its own.
 * * The arguments of `sub_252218`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r8` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_2F2250_vec4` stands for what a pointer points to: only
 *   the fields the code reaches are written, at their offsets, named by
 *   them, with padding between them; the rest of the layout is unknown.
 *   The code reaches the fields through the structure because the
 *   compiler then keeps each field's offset in the load or store that
 *   uses it, as the disc does; a byte pointer plus an offset makes it
 *   compute the address apart when the code reaches the same field twice.
 * * The tests.  Each compare's width and signedness are the code's:
 *   `cmpw` is a signed 32-bit test, `cmplw` an unsigned one, `cmpd` a
 *   64-bit one.  The sense of each `if` and the order of its sides are
 *   those that give the disc's layout of the blocks; another arrangement
 *   of the same logic gives other bytes, but the authors' own spelling is
 *   not known.
 * * The loop.  Its form - `for` when it counts down the count register,
 *   `while` when its test comes first, `do` ... `while` when the first
 *   round runs at once - and the width and signedness of its test are the
 *   code's, and give the disc's layout of the blocks.  Its variables are
 *   the values a round hands to the next, named by their order (`x`); the
 *   authors may have walked the same values another way - an index rather
 *   than a pointer, a count kept apart - that gives the same bytes.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_2F2250` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_2F2250_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

extern "C" {
extern int sub_24F5A8(void *);
extern int sub_24FA48(void *);
extern unsigned char sub_251538(void *);
extern char *sub_252218(void *);
}

extern "C" char *sub_2F2250(char *p0, float f0)
{
    char l0[16];
    int r3;
    int r0 = sub_24FA48(l0);
    while (sub_251538(l0) != 0) {
        char *r2 = sub_252218(l0);
        char *v0 = *(char *const *)(p0 + 0x14);
        char *q0 = v0 + 0x30;
        char *v1 = *(char *const *)(r2 + 0x14);
        struct sub_2F2250_vec4 s0 =
            *(struct sub_2F2250_vec4 const *)(v1 + 0x30);
        if (!((((s0.z - *(const float *)(q0 + 0x8))
                * (s0.z - *(const float *)(q0 + 0x8)))
                + (((s0.x - *(const float *)q0) * (s0.x - *(const float *)q0))
                + ((s0.y - *(const float *)(q0 + 0x4))
                * (s0.y - *(const float *)(q0 + 0x4))))) < (f0 * f0))) {
            r3 = sub_24F5A8(l0);
        } else {
            return r2;
        }
    }
    return 0;
}
