/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of eight calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Symbol   : `sub_2FA1B0`
 * Address  : 0x002FA1B0
 * Extent   : 0x002FA1B0 .. 0x002FA274 (196 bytes, 49 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_250128`, at 0x00250128 (disc)
 * Callee   : `sub_250258`, at 0x00250258 (disc)
 * Callee   : `sub_251CD8`, at 0x00251CD8 (disc)
 * Callee   : `sub_506040`, at 0x00506040 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x0089FCBC, 0x0089FCD4, 0x0089FCD8 (disc),
 *            the slots of the three TOC entries it reads
 * Global   : `g_101EF378`, at 0x101EF378 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 196 bytes at
 *            0x002FA1B0 are reproduced, and the linked TOC entries hold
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_2FA1B0.cpp
 *     disc: match: 196 bytes at 0x2FA1B0, and its TOC entries at 0x89FCBC,
 *       0x89FCD4, 0x89FCD8
 *
 * What the code does
 * ------------------
 * It calls `sub_251CD8` and passes it nothing. It then calls `sub_506040`
 * and passes it nothing. It writes 0 into the 32-bit field at 0x0 of the
 * global `g_10731D00`; it writes 0 into the 32-bit field at 0x1C of the
 * global `g_101EF378`. It then calls `sub_250258` and passes it two
 * arguments: 2 and 1. It then calls `sub_250258` and passes it two
 * arguments: 13 and 1. It then calls `sub_250258` and passes it two
 * arguments: 7 and 1. It then calls `sub_250128` and passes it four
 * arguments: 2; 0; the float constant 1.0; and the float constant 1.0. It
 * then calls `sub_250128` and passes it four arguments: 13; 0; the float
 * constant 1.0; and the float constant 1.0. It then calls `sub_250128`
 * and passes it four arguments: 7; 0; the float constant 1.0; and the
 * float constant 1.0. It returns the result of the eighth call.
 *
 * The extent
 * ----------
 * A frame and eight calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  `sub_250128` is not a function
 * of the game but a TOC-adjusting stub the linker put between the
 * functions: the call goes through it, and the link step writes the TOC
 * restore after the call, as the disc has it (docs/ABI.md, the stub
 * groups and the import stubs).  `sub_250258` is not a function of the
 * game but a TOC-adjusting stub the linker put between the functions: the
 * call goes through it, and the link step writes the TOC restore after
 * the call, as the disc has it (docs/ABI.md, the stub groups and the
 * import stubs).  `sub_251CD8` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads three entries of the TOC, the first time with
 * `lwz r9,-0x264(r2)`; they do not follow each other.  The compiler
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
 * * The arguments of `sub_250258`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r9` is its own.
 * * The result of `sub_250258`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The result of `sub_251CD8`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The file.  Other functions of the game's file read first the TOC
 *   entries that lie between this function's; they are not written here,
 *   and the gate places the function's own entries at their slots.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_2FA1B0_s0`, `struct sub_2FA1B0_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The constants.  `lfs` loads a single-precision float from the TOC;
 *   the literal is written as a `float`, and the gate compares the
 *   entry's bits.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The name.  `sub_2FA1B0` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_2FA1B0_s0;
struct sub_2FA1B0_s1;
struct sub_2FA1B0_s0 {
    char pad_0[0x1C];
    unsigned int f_1c;
};
struct sub_2FA1B0_s1 {
    unsigned int f_0;
};

extern "C" {
extern struct sub_2FA1B0_s0 g_101EF378[];
extern struct sub_2FA1B0_s1 g_10731D00[];
extern unsigned long long sub_250128(int, int, float, float);
extern int sub_250258(int, int);
extern int sub_251CD8(void);
extern void sub_506040(void);
}

extern "C" unsigned long long sub_2FA1B0(void)
{
    sub_251CD8();
    sub_506040();
    g_101EF378->f_1c = 0;
    g_10731D00->f_0 = 0;
    sub_250258(2, 1);
    sub_250258(0xD, 1);
    sub_250258(7, 1);
    sub_250128(2, 0, 1.0f, 1.0f);
    sub_250128(0xD, 0, 1.0f, 1.0f);
    unsigned long long r7 = sub_250128(7, 0, 1.0f, 1.0f);
    return r7;
}
