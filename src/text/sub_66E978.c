/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of seven calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0066E978
 * Extent   : 0x0066E978 .. 0x0066EA28 (176 bytes, 44 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_668680`, at 0x00668680 (disc)
 * Callee   : `sub_668698`, at 0x00668698 (disc)
 * Callee   : `sub_668770`, at 0x00668770 (disc)
 * Callee   : `sub_6696C8`, at 0x006696C8 (disc)
 * Callee   : `sub_66A258`, at 0x0066A258 (disc)
 * Callee   : `sub_66A308`, at 0x0066A308 (disc)
 * Callee   : `sub_66CE78`, at 0x0066CE78 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 176 bytes at
 *            0x0066E978 are reproduced.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family, linked at the measured address with the callees at
 * their retail addresses, and compared with the retail bytes of the disc:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_66E978.c
 *     disc: match: 176 bytes at 0x66E978
 *
 * What the code does
 * ------------------
 * It calls `sub_66CE78` and passes it two arguments: its first argument
 * and 2. It then calls `sub_668698` and passes it two arguments: its
 * first argument and 2. It then calls `sub_66A308` and passes it two
 * arguments: its first argument and 1. It then calls `sub_6696C8` and
 * passes it four arguments: its first argument; 0; -1; and 1. It then
 * calls `sub_668770` and passes it two arguments: its first argument and
 * a value computed from the result of the fourth call. It then calls
 * `sub_66A258` and passes it two arguments: its first argument and 1. It
 * then calls `sub_668680` and passes it its first argument. It returns
 * the result of the seventh call.
 *
 * The extent
 * ----------
 * A frame and seven calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The arguments of `sub_668770`.  The code hands it two, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r5`, `r6`, `r7`, `r8` is its own.
 * * The types.  The widths of the loads and stores are the code's;
 *   `char *` is written for the pointers, and a pointer and a 32-bit
 *   integer often give the same bytes.  The objects' layouts are unknown,
 *   so the fields are reached by their offsets.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_66E978` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern int sub_668680(int);
extern void sub_668698(int, int);
extern void sub_668770(int, int);
extern int sub_6696C8(int, int, int, int);
extern void sub_66A258(int, int);
extern void sub_66A308(int, int);
extern void sub_66CE78(int, int);

int sub_66E978(int p0)
{
    sub_66CE78(p0, 2);
    sub_668698(p0, 2);
    sub_66A308(p0, 1);
    int r3 = sub_6696C8(p0, 0, -1, 1);
    sub_668770(p0, (int)(r3 == 0));
    sub_66A258(p0, 1);
    int r6 = sub_668680(p0);
    return r6;
}
