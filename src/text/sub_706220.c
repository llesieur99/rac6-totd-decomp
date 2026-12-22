/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls `sub_6D8EE0` and `sub_712F80`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00706220
 * Extent   : 0x00706220 .. 0x007062C0 (160 bytes, 40 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6D8EE0`, at 0x006D8EE0 (disc)
 * Callee   : `sub_712F80`, at 0x00712F80 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008ABCB0 (disc), the TOC entry it reads
 * Strings  : 0x1002F658 (disc), the file's string literals
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 160 bytes at
 *            0x00706220 are reproduced, the linked TOC entry holds what
 *            the disc's holds at 0x008ABCB0 and the linked strings are
 *            the disc's bytes at 0x1002F658.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_706220.c
 *     disc: match: 160 bytes at 0x706220, and its TOC entries at 0x8ABCB0,
 *       and its strings at 0x1002F658
 *
 * What the code does
 * ------------------
 * It tests `p0 != 0`: when it holds, it calls `sub_6D8EE0` and tests
 * again; otherwise it sets the result to `0xC0000003`. It returns an
 * `unsigned long long`.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  `sub_6D8EE0` is not a function of the game but a
 * TOC-adjusting stub the linker put between the functions: the call goes
 * through it, and the link step writes the TOC restore after the call, as
 * the disc has it (docs/ABI.md, the stub groups and the import stubs).
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r4,-0x41AC(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a string is
 * relocated to the literal of the source, which the compiler writes with
 * the file's other strings, each on eight bytes, in the order of their
 * first use; the link places them at 0x1002F658, the `Strings` line, and
 * the gate compares their bytes with the disc's.
 *
 * What is still a hypothesis
 * --------------------------
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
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
 * * The condition held first.  `t0` holds the tests an `if` joins as one
 *   `_Bool` before the `if` reads it; the compiler then lays out the code
 *   the tests reach as the disc does, and `a && b` written in the `if`
 *   gives other bytes, in C as in C++ (docs/COMPILER.md, a condition held
 *   in a variable).
 * * The result.  A variable holds the value each side gives, and one
 *   `return` hands it on: on the disc, the sides' values meet before the
 *   return.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_706220` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

extern char *sub_6D8EE0(char *, char *, int);
extern unsigned long long sub_712F80(char *, int, int);

unsigned long long sub_706220(char *p0, int p1, int p2)
{
    unsigned long long rv0;
    if (p0 != 0) {
        char *r0 = sub_6D8EE0(p0, "sir", 4);
        _Bool t0 = r0 != 0 || *(char *const *)(p0 + 0x4) == 0;
        if (t0) {
            rv0 = 0xC0000003;
        } else {
            unsigned long long r1 =
                sub_712F80(*(char *const *)(p0 + 0x4), p1, p2);
            rv0 = r1;
        }
    } else {
        rv0 = 0xC0000003;
    }
    return rv0;
}
