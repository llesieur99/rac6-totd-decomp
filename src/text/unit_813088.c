/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: `sub_813278` calls `sub_813088`;
 * `sub_813288` calls `sub_813088`, a routine of its own file.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_813088`
 * Address  : 0x00813088
 * Extent   : 0x00813088 .. 0x00813278 (496 bytes, 124 instructions)
 * Symbol   : `sub_813278`
 * Address  : 0x00813278
 * Extent   : 0x00813278 .. 0x00813284 (12 bytes, 3 instructions)
 * Symbol   : `sub_813288`
 * Address  : 0x00813288
 * Extent   : 0x00813288 .. 0x00813294 (12 bytes, 3 instructions)
 * Callee   : `sub_668A68`, at 0x00668A68 (disc)
 * Callee   : `sub_6691D8`, at 0x006691D8 (disc)
 * Callee   : `sub_6698E0`, at 0x006698E0 (disc)
 * Callee   : `sub_669B08`, at 0x00669B08 (disc)
 * Callee   : `sub_669F58`, at 0x00669F58 (disc)
 * Callee   : `sub_66A160`, at 0x0066A160 (disc)
 * Callee   : `sub_66AB40`, at 0x0066AB40 (disc)
 * Callee   : `sub_66B078`, at 0x0066B078 (disc)
 * Callee   : `sub_66B738`, at 0x0066B738 (disc)
 * Callee   : `sub_66BC70`, at 0x0066BC70 (disc)
 * Callee   : `sub_66C298`, at 0x0066C298 (disc)
 * Callee   : `sub_66CBF8`, at 0x0066CBF8 (disc)
 * Callee   : `sub_66CD70`, at 0x0066CD70 (disc)
 * Callee   : `sub_8144E0`, at 0x008144E0 (disc)
 * Callee   : `sub_8150C8`, at 0x008150C8 (disc)
 * Callee   : `sub_81E958`, at 0x0081E958 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x008ACE3C, 0x008ACE48, 0x008ACEBC, 0x008ACEC8,
 *            0x008ACED4, 0x008ACEE4, 0x008ACEF8, 0x008ACEFC (disc),
 *            the slots of the eight TOC entries the file reads
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 520 bytes of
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
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_813088.c
 *     disc: match: 496 bytes at 0x813088, and its TOC entries at 0x8ACE3C,
 *       0x8ACE48, 0x8ACEBC, 0x8ACEC8, 0x8ACED4, 0x8ACEE4, 0x8ACEF8, 0x8ACEFC,
 *       and its strings at 0x10013680, 0x1001A3A8, 0x10048958, 0x10048968
 *     disc: match: 12 bytes at 0x813278, and its TOC entries at 0x8ACE3C,
 *       0x8ACE48, 0x8ACEBC, 0x8ACEC8, 0x8ACED4, 0x8ACEE4, 0x8ACEF8, 0x8ACEFC,
 *       and its strings at 0x10013680, 0x1001A3A8, 0x10048958, 0x10048968
 *     disc: match: 12 bytes at 0x813288, and its TOC entries at 0x8ACE3C,
 *       0x8ACE48, 0x8ACEBC, 0x8ACEC8, 0x8ACED4, 0x8ACEE4, 0x8ACEF8, 0x8ACEFC,
 *       and its strings at 0x10013680, 0x1001A3A8, 0x10048958, 0x10048968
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
 * * `sub_813088`.  It calls `sub_66AB40`. It tests `r0 > 0`: when it
 *   holds, it calls `sub_66B078` and `sub_66B738` and `sub_669B08` and
 *   tests again. It calls `sub_66B738` and `sub_669F58`. It returns an
 *   `int`.
 * * `sub_813278`.  It calls `sub_813088` and passes it three arguments:
 *   its first argument; the address of the global `g_10048968`; and the
 *   address of the global `g_10013680`.
 * * `sub_813288`.  It calls `sub_813088` and passes it three arguments:
 *   its first argument; the address of the global `g_10048958`; and the
 *   address of the global `g_1001A3A8`.
 *
 * The TOC
 * -------
 * The functions read eight entries of the TOC; they do not follow each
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
 *   it fails (one of its three functions differs).
 * * The file.  It holds the functions that show they share it; the game's
 *   file held others too, whose calls to these do not show it.  The order
 *   of the functions in it is their order on the disc.  Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_813088_s0;
struct sub_813088_s1;
struct sub_813088_s2;
int sub_813088(int p0, char *p1, char *p2);
void sub_813278(int p0);
void sub_813288(int p0);

struct sub_813088_s0 {
    unsigned int f_0;
};
struct sub_813088_s1 {
    char *f_0;
};
struct sub_813088_s2 {
    unsigned int f_0;
};

extern char *sub_668A68(int, int);
extern int sub_6691D8(int, char *, ...);
extern int sub_6698E0(int, int);
extern void sub_669B08(int, int);
extern void sub_669F58(int, int);
extern void sub_66A160(int, int);
extern int sub_66AB40(int, int);
extern char *sub_66B078(int, int);
extern void sub_66B738(int, char *);
extern void sub_66BC70(int, char *);
extern char *sub_66C298(int, int, char *);
extern int sub_66CBF8(int, char *, ...);
extern int sub_66CD70(int, int, char *);
extern char *sub_8144E0(void);
extern char *sub_8150C8(char *, char *);
extern char *sub_81E958(int);

int sub_813088(int p0, char *p1, char *p2)
{
    int r0 = sub_66AB40(p0, 1);
    if (r0 > 0) {
        char *r1 = sub_66B078(p0, 1);
        sub_66B738(p0, (char *)p1);
        if (r1 != 0) {
            struct sub_813088_s2 *r3 = sub_668A68(p0, 4);
            r3->f_0 = 0;
            sub_66BC70(p0, "FILE*");
            sub_6698E0(p0, -2);
            char *r6 = sub_8150C8(r1, (char *)p2);
            r3->f_0 = r6;
            if (r6 == 0) {
                struct sub_813088_s0 *r10 = sub_8144E0();
                char *r11 = sub_81E958((int)r10->f_0);
                sub_6691D8(p0, "%s: %s", r1, r11);
                char *r13 = sub_66B078(p0, -1);
                sub_66CD70(p0, 1, r13);
            }
        } else {
            struct sub_813088_s1 *r15 = sub_66C298(p0, 1, "FILE*");
            if (r15 == 0) {
                sub_66CD70(p0, 1, "bad file");
            }
            if (r15->f_0 == 0) {
                sub_66CBF8(p0, "attempt to use a closed file");
            }
            sub_66A160(p0, 1);
        }
        sub_669B08(p0, -0x2712);
    }
    sub_66B738(p0, (char *)p1);
    sub_669F58(p0, -0x2712);
    return 1;
}

void sub_813278(int p0)
{
    sub_813088(p0, "_output", "w");
}

void sub_813288(int p0)
{
    sub_813088(p0, "_input", "r");
}
