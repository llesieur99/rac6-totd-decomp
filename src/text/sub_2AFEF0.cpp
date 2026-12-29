/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls eleven functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_2AFEF0`
 * Address  : 0x002AFEF0
 * Extent   : 0x002AFEF0 .. 0x002B0240 (848 bytes, 212 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_250338`, at 0x00250338 (disc)
 * Callee   : `sub_250818`, at 0x00250818 (disc)
 * Callee   : `sub_251408`, at 0x00251408 (disc)
 * Callee   : `sub_251858`, at 0x00251858 (disc)
 * Callee   : `sub_2518C8`, at 0x002518C8 (disc)
 * Callee   : `sub_251C78`, at 0x00251C78 (disc)
 * Callee   : `sub_2520F8`, at 0x002520F8 (disc)
 * Callee   : `sub_252828`, at 0x00252828 (disc)
 * Callee   : `sub_252BE8`, at 0x00252BE8 (disc)
 * Callee   : `sub_252CA8`, at 0x00252CA8 (disc)
 * Callee   : `sub_281848`, at 0x00281848 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x00899660, 0x0089E830, 0x0089E864, 0x0089EAD0 (disc),
 *            the slots of the four TOC entries it reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 848 bytes at
 *            0x002AFEF0 are reproduced, the linked TOC entries hold what
 *            the disc's hold at their slots and the linked strings are
 *            the disc's bytes at the addresses the entries hold.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_2AFEF0.cpp
 *     disc: match: 848 bytes at 0x2AFEF0, and its TOC entries at 0x899660,
 *       0x89E830, 0x89E864, 0x89EAD0, and its strings at 0x1001C1A8,
 *       0x100209D8, 0x10022550
 *
 * What the code does
 * ------------------
 * It tests a condition: when it holds, it calls `sub_251408` and returns
 * `0`; otherwise it calls `sub_2518C8` and tests again. It returns an
 * `int`.
 *
 * The extent
 * ----------
 * A frame and eleven calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_250338` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_250818` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_251408` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  `sub_251858` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_2518C8` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).  `sub_251C78` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 * `sub_2520F8` is not a function of the game but a TOC-adjusting stub the
 * linker put between the functions: the call goes through it, and the
 * link step writes the TOC restore after the call, as the disc has it
 * (docs/ABI.md, the stub groups and the import stubs).  `sub_252828` is
 * not a function of the game but a TOC-adjusting stub the linker put
 * between the functions: the call goes through it, and the link step
 * writes the TOC restore after the call, as the disc has it (docs/ABI.md,
 * the stub groups and the import stubs).  `sub_252BE8` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_252CA8` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lwz r28,-0x68C0(r2)`; they do not follow each other.  The compiler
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
 * entry that holds a constant is the constant itself, so the literal of
 * the source is checked bit for bit; an entry that holds the address of a
 * string is relocated to the literal of the source; the gate gives each
 * literal (what a label of `.rodata` opens) a section of its own too, the
 * link places it at the address the disc's entry at the slot holds, and
 * the gate compares its bytes with the disc's there.
 *
 * The frame
 * ---------
 * The locals `l0`, `l1` and `l2` are in the frame of 256 bytes, above the
 * 112 bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The language.  The file is C++, as the game's own files are where
 *   this function lies (docs/COMPILER.md, the language of the game's
 *   files), and the code agrees: the condition of a C++ `if` is a `bool`,
 *   and the compiler lays the tests out as the disc has them; the same
 *   `if` in C gives other bytes.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the gate
 *   places; the authors' names, and their parameters' types, are not
 *   known.  `-fno-exceptions` keeps the file from naming the exception
 *   runtime, and `-ffunction-sections` places the function; neither is
 *   measured on the code.
 * * The arguments of `sub_252828`.  The code hands it three, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r6` is its own.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The word handed on whole.  The code loads a word, keeps it past a
 *   call and hands it to a callee as it is: the compiler does so for a
 *   structure of one word passed by value, and extends an `unsigned int`,
 *   or a 64-bit integer, again.  `struct sub_2AFEF0_word` stands for that
 *   structure, whose name and fields are not known (docs/COMPILER.md, a
 *   word handed on whole).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_2AFEF0_l2` stands for what a pointer points to: only the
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
 * * The truth value handed on.  The code computes `x != 0` without a
 *   branch and keeps it as a doubleword, as the compiler hands on a
 *   `bool` argument; for an `int` argument it computes the value as a
 *   word and extends its sign.  The callee's parameter is written `bool`;
 *   its declaration is not known.
 * * The checks that fail into one block.  One `if` joins the failures of
 *   the tests with `||`, and the code they fail into comes once, at the
 *   end, after a `goto`: the compiler then lays out the failure after the
 *   first test and each later test away from it, as the disc does.
 *   Generated bindings check their arguments so,
 *   `if (!a || !b) goto error;`; two `if`s, or the same `if` in C, put
 *   the failure out of the way (docs/COMPILER.md, checks that fail into
 *   one block).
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
 * * The name.  `sub_2AFEF0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_2AFEF0_word {
    unsigned int w;
};

struct sub_2AFEF0_l2 {
    unsigned int f_0;
    char pad_4[12];
};

extern "C" {
extern int sub_250338(int, int, const char *, int, void *);
extern int sub_250818(int, int, int);
extern void sub_251408(int, const char *, void *);
extern int sub_251858(int, int, int, void *);
extern char *sub_2518C8(int, int, int);
extern float sub_251C78(int, int, float);
extern void sub_2520F8(int, void *, const char *);
extern char *sub_252828(int, unsigned int *, int);
extern int sub_252BE8(int, int, void *);
extern int sub_252CA8(int, int, int, void *);
extern void sub_281848(struct sub_2AFEF0_l2 *,
                       struct sub_2AFEF0_word,
                       float,
                       float,
                       float,
                       float,
                       float,
                       float,
                       float,
                       bool);
}

extern "C" int sub_2AFEF0(int p0)
{
    unsigned int l0;
    char l1[12];
    struct sub_2AFEF0_l2 l2;
    if (sub_250338(p0, 1, "moby_handle", 0, l1) == 0
            || sub_252CA8(p0,
                          2,
                          0,
                          l1) == 0 || sub_252CA8(p0,
                          3,
                          0,
                          l1) == 0 || sub_252CA8(p0,
                          4,
                          0,
                          l1) == 0 || sub_252CA8(p0,
                          5,
                          0,
                          l1) == 0 || sub_252CA8(p0,
                          6,
                          0,
                          l1) == 0 || sub_252CA8(p0,
                          7,
                          0,
                          l1) == 0 || sub_252CA8(p0,
                          8,
                          0,
                          l1) == 0 || sub_251858(p0,
                          9,
                          0,
                          l1) == 0 || sub_252BE8(p0,
                          0xA,
                          l1) == 0)
        goto e0;
    {
        char *r11 = sub_2518C8(p0, 1, 0);
        if (r11 != 0) {
            struct sub_2AFEF0_word v0 = *(struct sub_2AFEF0_word const *)r11;
            float r12 = sub_251C78(p0, 2, 0.0f);
            float r13 = sub_251C78(p0, 3, 0.0f);
            float r14 = sub_251C78(p0, 4, 0.0f);
            float r15 = sub_251C78(p0, 5, 0.0f);
            float r16 = sub_251C78(p0, 6, 0.0f);
            float r17 = sub_251C78(p0, 7, 0.0f);
            float r18 = sub_251C78(p0, 8, 0.0f);
            int r19 = sub_250818(p0, 9, 0);
            sub_281848(&l2, v0, r12, r13, r14, r15, r16, r17, r18, (r19 != 0));
            l0 = l2.f_0;
            char *r21 = sub_252828(p0, &l0, 4);
            sub_2520F8(p0, r21, "moby_handle");
            return 1;
        } else {
            sub_251408(p0, "Invalid moby_handle parameter.", 0);
            return 0;
        }
    }
e0:
    sub_251408(p0, "#ferror in function 'skydive_spawn_missile'.", l1);
    return 0;
}
