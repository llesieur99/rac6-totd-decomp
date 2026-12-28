/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_66E0C8` calls `sub_66DFA8`;
 * `sub_66E1C8` calls `sub_66DFA8`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_66DFA8`
 * Address  : 0x0066DFA8
 * Extent   : 0x0066DFA8 .. 0x0066E0C8 (288 bytes, 72 instructions)
 * Symbol   : `sub_66E0C8`
 * Address  : 0x0066E0C8
 * Extent   : 0x0066E0C8 .. 0x0066E1C8 (256 bytes, 64 instructions)
 * Symbol   : `sub_66E1C8`
 * Address  : 0x0066E1C8
 * Extent   : 0x0066E1C8 .. 0x0066E2B0 (232 bytes, 58 instructions)
 * Callee   : `sub_6685F0`, at 0x006685F0 (disc)
 * Callee   : `sub_668680`, at 0x00668680 (disc)
 * Callee   : `sub_668770`, at 0x00668770 (disc)
 * Callee   : `sub_6688D0`, at 0x006688D0 (disc)
 * Callee   : `sub_668B00`, at 0x00668B00 (disc)
 * Callee   : `sub_668CA0`, at 0x00668CA0 (disc)
 * Callee   : `sub_66A308`, at 0x0066A308 (disc)
 * Callee   : `sub_66A878`, at 0x0066A878 (disc)
 * Callee   : `sub_66B838`, at 0x0066B838 (disc)
 * Callee   : `sub_66C3B0`, at 0x0066C3B0 (disc)
 * Callee   : `sub_66CBF8`, at 0x0066CBF8 (disc)
 * Callee   : `sub_66CD70`, at 0x0066CD70 (disc)
 * Callee   : `sub_6725D8`, at 0x006725D8 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008A9EA0, 0x008A9EB0, 0x008A9EB4 (disc),
 *            the slots of the three TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 776 bytes of
 *            the three functions are reproduced at their addresses, the
 *            linked TOC entries hold what the disc's hold at their slots
 *            and the linked strings are the disc's bytes at the addresses
 *            the entries hold.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_66DFA8.c
 *     disc: match: 288 bytes at 0x66DFA8, and its TOC entries at 0x8A9EA0,
 *       0x8A9EB0, 0x8A9EB4, and its strings at 0x1002AD40
 *     disc: match: 256 bytes at 0x66E0C8, and its TOC entries at 0x8A9EA0,
 *       0x8A9EB0, 0x8A9EB4, and its strings at 0x1002AD40
 *     disc: match: 232 bytes at 0x66E1C8, and its TOC entries at 0x8A9EA0,
 *       0x8A9EB0, 0x8A9EB4, and its strings at 0x1002AD40
 *
 * The file
 * --------
 * The call has no `nop` after it, and a call last in a function is a
 * jump: the compiler knew that the callee binds locally, which it does
 * for a function defined in the same file, and then never leaves the
 * linker a TOC to restore.  So the functions are written in one file, in
 * the order of their addresses, each routine declared before the first
 * function that calls it; `-ffunction-sections` puts each in a section of
 * its own, which the gate links at its address.  With the routine
 * declared apart, in a file of its own, the call is followed by a `nop`,
 * and the function is longer.
 *
 * What the code does
 * ------------------
 * * `sub_66DFA8`.  It calls `sub_6688D0`. It tests `r0 == 0`: when it
 *   holds, it calls `sub_66CBF8`. It calls `sub_6685F0` and `sub_6725D8`.
 *   It tests `r2 == 0`: when it holds, it calls `sub_668680` and
 *   `sub_6688D0` and `sub_6685F0`, tests again and returns `r3`;
 *   otherwise it calls `sub_6685F0` and returns `-1`. It returns an
 *   `int`.
 * * `sub_66E0C8`.  It calls `sub_66A878`. It tests `r0 == 0`: when it
 *   holds, it calls `sub_66CD70`. It calls `sub_668680` and `sub_66DFA8`.
 *   It tests `(int)r3 < 0`: when it holds, it calls `sub_668770` and
 *   `sub_66A308` and returns `2`; otherwise it calls `sub_668770` and
 *   `sub_66A308` and returns `(r3 + 0x1)`. It returns an `int`.
 * * `sub_66E1C8`.  It calls `sub_66A878` and `sub_668680` and
 *   `sub_66DFA8`. It tests `r2 < 0`: when it holds, it calls `sub_66B838`
 *   and `sub_668CA0` and tests again. It returns an `int`.
 *
 * The TOC
 * -------
 * The functions read three entries of the TOC; they do not follow each
 * other.  The compiler writes a file's entries in the order of their
 * first use, function after function, so other functions of the game's
 * file read the entries between them first.  The gate compiles the file
 * to the compiler's assembly, gives each entry a section of its own and
 * places it at the slot whose entry holds the same value on the disc, and
 * compares the linked entries with the disc's; each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (each of its functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A parameter `sub_66DFA8`, `sub_66E0C8` and `sub_66E1C8`
 *   hands unchanged to a routine of the file has the type of the
 *   routine's parameter: as an integer, the compiler would extend it at
 *   the call, which the disc does not do.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

extern void sub_6685F0(char *, char *, int);
extern char *sub_668680(char *);
extern int sub_6688D0(char *, int);
extern void sub_66CBF8(char *, char *);
extern int sub_6725D8(char *, int);
extern void sub_668770(void *, int);
extern void sub_66A308(void *, int);
extern char *sub_66A878(void *, int);
extern void sub_66CD70(void *, int, char *);
extern void sub_668B00(void *, int);
extern void sub_668CA0(void *);
extern int sub_66B838(void *, int);
extern void sub_66C3B0(void *, int);
int sub_66DFA8(char *p0, char *p1, int p2);
int sub_66E0C8(char *p0);
int sub_66E1C8(char *p0);

int sub_66DFA8(char *p0, char *p1, int p2)
{
    int r0 = sub_6688D0((char *)p1, p2);
    if (r0 == 0) {
        sub_66CBF8(p0, "too many arguments to resume");
    }
    sub_6685F0(p0, (char *)p1, p2);
    int r2 = sub_6725D8((char *)p1, p2);
    if (r2 == 0) {
        int r3 = sub_668680((char *)p1);
        int r4 = sub_6688D0(p0, (int)r3);
        if (r4 == 0) {
            sub_66CBF8(p0, "too many results to resume");
        }
        sub_6685F0((char *)p1, p0, (int)r3);
        return r3;
    } else {
        sub_6685F0((char *)p1, p0, 1);
        return -1;
    }
}

int sub_66E0C8(char *p0)
{
    char *r0 = sub_66A878(p0, 1);
    if (r0 == 0) {
        sub_66CD70(p0, 1, "coroutine expected");
    }
    char *r2 = sub_668680(p0);
    char *r3 = sub_66DFA8(p0, r0, (int)(r2 - 0x1));
    if ((int)r3 < 0) {
        sub_668770(p0, 0);
        sub_66A308(p0, -2);
        return 2;
    } else {
        sub_668770(p0, 1);
        sub_66A308(p0, (int)(~(unsigned int)r3));
        return (r3 + 0x1);
    }
}

int sub_66E1C8(char *p0)
{
    char *r0 = sub_66A878(p0, -0x2712);
    int r1 = sub_668680(p0);
    int r2 = sub_66DFA8(p0, r0, (int)r1);
    if (r2 < 0) {
        int r3 = sub_66B838(p0, -1);
        if (r3 != 0) {
            sub_66C3B0(p0, 1);
            sub_66A308(p0, -2);
            sub_668B00(p0, 2);
        }
        sub_668CA0(p0);
    }
    return r2;
}
