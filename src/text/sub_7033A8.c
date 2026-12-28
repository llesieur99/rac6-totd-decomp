/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of eleven calls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007033A8
 * Extent   : 0x007033A8 .. 0x00703554 (428 bytes, 107 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_7E4380`, at 0x007E4380 (disc)
 * Callee   : `sub_7E5718`, at 0x007E5718 (disc)
 * Callee   : `sub_7E6A40`, at 0x007E6A40 (disc)
 * Callee   : `sub_7E7268`, at 0x007E7268 (disc)
 * Callee   : `sub_7E7558`, at 0x007E7558 (disc)
 * Callee   : `sub_7E7838`, at 0x007E7838 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008ABC34, 0x008ABC38, 0x008ABC3C, 0x008ABC40,
 *            0x008ABC44, 0x008ABC48, 0x008ABC4C, 0x008ABC50,
 *            0x008ABC54, 0x008ABC58, 0x008ABC5C, 0x008ABC60,
 *            0x008ABC64, 0x008ABC68, 0x008ABC6C, 0x008ABC70 (disc),
 *            the slots of the 16 TOC entries it reads
 * Global   : `g_1010B300`, at 0x1010B300 (disc)
 * Global   : `g_1010B380`, at 0x1010B380 (disc)
 * Global   : `g_10126500`, at 0x10126500 (disc)
 * Global   : `g_10126580`, at 0x10126580 (disc)
 * Global   : `g_1084DD68`, at 0x1084DD68 (disc)
 * Global   : `g_1084DD80`, at 0x1084DD80 (disc)
 * Global   : `g_1084DD88`, at 0x1084DD88 (disc)
 * Global   : `g_1084DD90`, at 0x1084DD90 (disc)
 * Global   : `g_1084DD94`, at 0x1084DD94 (disc)
 * Global   : `g_1084DE00`, at 0x1084DE00 (disc)
 * Global   : `g_1084FE00`, at 0x1084FE00 (disc)
 * Global   : `g_10850210`, at 0x10850210 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 428 bytes at
 *            0x007033A8 are reproduced, the linked TOC entries hold what
 *            the disc's hold at their slots and the linked strings are
 *            the disc's bytes at the addresses the entries hold.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at their slots and the TOC base
 * at the disc's; the code is compared with the disc's bytes, and so are
 * the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_7033A8.c
 *     disc: match: 428 bytes at 0x7033A8, and its TOC entries at 0x8ABC34,
 *       0x8ABC38, 0x8ABC3C, 0x8ABC40, 0x8ABC44, 0x8ABC48, 0x8ABC4C, 0x8ABC50,
 *       0x8ABC54, 0x8ABC58, 0x8ABC5C, 0x8ABC60, 0x8ABC64, 0x8ABC68, 0x8ABC6C,
 *       0x8ABC70, and its strings at 0x1002F5C8, 0x1002F5E8, 0x1002F600,
 *       0x1002F618
 *
 * What the code does
 * ------------------
 * It calls `sub_7E7838` and passes it four arguments: the address of a
 * local of its frame; the address of the global `g_1010B380`; a value
 * computed from the pointer at 0x0 of the global `g_1010B300`, advanced
 * by 0x7F; and the string `"LibMP3 stereo job"`. It then calls
 * `sub_7E7558` and passes it two arguments: the address of the global
 * `g_1084DD88` and the address of a local of its frame. It then calls
 * `sub_7E7268` and passes it the address of a local of its frame. It then
 * calls `sub_7E7838` and passes it four arguments: the address of a local
 * of its frame; the address of the global `g_10126580`; a value computed
 * from the pointer at 0x0 of the global `g_10126500`, advanced by 0x7F;
 * and the string `"LibMP3 surround job"`. It then calls `sub_7E7558` and
 * passes it two arguments: the address of the global `g_1084DD80` and the
 * address of a local of its frame. It then calls `sub_7E7268` and passes
 * it the address of a local of its frame. It then calls the function
 * whose pointer is the 32-bit field at 0x0 of the object pointed to by
 * the pointer at 0x0 of the object pointed to by the pointer at 0x0 of
 * the global `g_1084DD68`, and passes it five arguments: the 32-bit field
 * at 0x0 of the global `g_1084DD68`; 36; 0; the string
 * `"ps3/libmp3/libmp3_wwsjob.cpp"`; and 70. It then calls `sub_7E6A40`
 * and passes it five arguments: the result of the seventh call; the
 * address of the global `g_1084FE00`; 0x400; the string
 * `"LibMP3 JobList"`; and 1. It writes the result of the seventh call
 * into the 32-bit field at 0x0 of the global `g_1084DD90`. It then calls
 * `sub_7E5718` and passes it six arguments: the result of the seventh
 * call; the 32-bit field at 0x0 of the global `g_10850210`; its first
 * argument; 1; 16; and 0. It then calls the function whose pointer is the
 * 32-bit field at 0x0 of the object pointed to by the pointer at 0x0 of
 * the object pointed to by the pointer at 0x0 of the global `g_1084DD68`,
 * and passes it five arguments: the 32-bit field at 0x0 of the global
 * `g_1084DD68`; 24; 0; the string `"ps3/libmp3/libmp3_wwsjob.cpp"`; and
 * 78. It then calls `sub_7E4380` and passes it three arguments: the
 * result of the tenth call; the address of the global `g_1084DE00`; and
 * 0x2000. It writes the result of the tenth call into the 32-bit field at
 * 0x0 of the global `g_1084DD94`.
 *
 * The extent
 * ----------
 * A frame and eleven calls.  The start is in the module descriptor; the
 * extent ends at the return, and every byte of it is compared.  The
 * callees are placed at the addresses the disc's own `bl` name, and the
 * link step applies the SDK's call rule.  A call through a pointer owes
 * nothing to the link step: the pointer is the address of the function's
 * descriptor, `bctrl` jumps to the address in its first word with its
 * second in `r2`, the callee's TOC, and the caller's TOC waits in its
 * save slot at `0x28(r1)`, where the compiler stores it before the call
 * and loads it back after (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads 16 entries of the TOC, the first time with
 * `lwz r9,-0x420C(r2)`; they follow each other, but the code first reads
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
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds the address of a string is relocated to the literal
 * of the source; the gate gives each literal (what a label of `.rodata`
 * opens) a section of its own too, the link places it at the address the
 * disc's entry at the slot holds, and the gate compares its bytes with
 * the disc's there.
 *
 * The frame
 * ---------
 * The locals `l0` and `l1` are in the frame of 176 bytes, above the 112
 * bytes it starts with - the link area and the parameter area of the
 * calls it makes - and below the registers it saves; the size of the
 * frame is the compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_7E5718`.  The code hands it six, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_7E7838`.  The code hands it four, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The result of `sub_7E7558`, which the code ignores.  The routine
 *   returns a value: its own code writes `r3` last, and nothing reads it
 *   before the return (docs/COMPILER.md, an ignored result); the type of
 *   the value is not known.
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The order of the entries.  The disc lays the function's TOC entries
 *   in another order than the one in which its code first reads them;
 *   what put them in that order - another function of the game's file, or
 *   the compiler's order of their first use - is not known, and the gate
 *   places each at its slot.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_7033A8_s6`, `struct sub_7033A8_s7`,
 *   `struct sub_7033A8_s8`, `struct sub_7033A8_s9` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The globals.  Their types are not known: each is reached as bytes,
 *   and no structure is invented for any.  `g_` and the address on the
 *   disc make their aliases.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops, but
 *   where the program shows that the routine returns one.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_7033A8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_7033A8_s6;
struct sub_7033A8_s7;
struct sub_7033A8_s8;
struct sub_7033A8_s9;
struct sub_7033A8_s6 {
    struct sub_7033A8_s8 *f_0;
};
struct sub_7033A8_s7 {
    struct sub_7033A8_s9 *f_0;
};
struct sub_7033A8_s8 {
    char *f_0;
};
struct sub_7033A8_s9 {
    char *f_0;
};

extern char *g_1010B300;
extern char g_1010B380[];
extern char *g_10126500;
extern char g_10126580[];
extern struct sub_7033A8_s7 *g_1084DD68;
extern char g_1084DD80[];
extern char g_1084DD88[];
extern unsigned int g_1084DD90;
extern unsigned int g_1084DD94;
extern char g_1084DE00[];
extern char g_1084FE00[];
extern unsigned int g_10850210;
extern void sub_7E4380(unsigned int, char *, int);
extern void sub_7E5718(unsigned int, unsigned int, int, int, int, int);
extern void sub_7E6A40(unsigned int, char *, int, char *, int);
extern void sub_7E7268(char *);
extern int sub_7E7558(char *, char *);
extern void sub_7E7838(char *, char *, unsigned int, char *);

void sub_7033A8(int p0)
{
    char l0[8];
    char l1[8];
    char *v0 = g_1010B300;
    sub_7E7838(l1,
               g_1010B380,
               ((unsigned int)(v0 + 0x7F) & 0xFFFFFF80),
               "LibMP3 stereo job");
    sub_7E7558(g_1084DD88, l1);
    sub_7E7268(l1);
    char *v1 = g_10126500;
    sub_7E7838(l0,
               g_10126580,
               ((unsigned int)(0x7F + v1) & 0xFFFFFF80),
               "LibMP3 surround job");
    sub_7E7558(g_1084DD80, l0);
    sub_7E7268(l0);
    struct sub_7033A8_s6 *v2 = g_1084DD68;
    struct sub_7033A8_s8 *v3 = v2->f_0;
    char *v4 = v3->f_0;
    unsigned int r6 =
        ((unsigned int (*)(char *, int, int, char *, int))v4)(v2,
         0x24,
         0,
         "ps3/libmp3/libmp3_wwsjob.cpp",
         0x46);
    sub_7E6A40(r6, g_1084FE00, 0x400, "LibMP3 JobList", 1);
    g_1084DD90 = r6;
    sub_7E5718(r6, g_10850210, p0, 1, 0x10, 0);
    struct sub_7033A8_s7 *v5 = g_1084DD68;
    struct sub_7033A8_s9 *v6 = v5->f_0;
    char *v7 = v6->f_0;
    unsigned int r9 =
        ((unsigned int (*)(char *, int, int, char *, int))v7)(v5,
         0x18,
         0,
         "ps3/libmp3/libmp3_wwsjob.cpp",
         0x4E);
    sub_7E4380(r9, g_1084DE00, 0x2000);
    g_1084DD94 = r9;
}
