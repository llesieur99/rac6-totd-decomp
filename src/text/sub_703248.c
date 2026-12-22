/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_7E5660` and a function through a
 * pointer.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x00703248
 * Extent   : 0x00703248 .. 0x00703308 (192 bytes, 48 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_7E5660`, at 0x007E5660 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slots    : 0x008ABC3C, 0x008ABC40, 0x008ABC44, 0x008ABC48 (disc),
 *            the slots of the four TOC entries it reads
 * Global   : `g_1084DD68`, at 0x1084DD68 (disc)
 * Global   : `g_1084DD90`, at 0x1084DD90 (disc)
 * Global   : `g_1084DD94`, at 0x1084DD94 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 192 bytes at
 *            0x00703248 are reproduced, the linked TOC entries hold what
 *            the disc's hold at their slots and the linked strings are
 *            the disc's bytes at the addresses the entries hold.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callee at
 * its retail address, its TOC entries at their slots and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_703248.c
 *     disc: match: 192 bytes at 0x703248, and its TOC entries at 0x8ABC3C,
 *       0x8ABC40, 0x8ABC44, 0x8ABC48, and its strings at 0x1002F5C8
 *
 * What the code does
 * ------------------
 * It calls `sub_7E5660` and a function through a pointer.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callee is placed at the address
 * the disc's own `bl` names, and the link step applies the SDK's call
 * rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).
 *
 * The TOC
 * -------
 * The function reads four entries of the TOC, the first time with
 * `lwz r29,-0x4220(r2)`; they follow each other, but the code first reads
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
 * What is still a hypothesis
 * --------------------------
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
 *   `struct sub_703248_s0`, `struct sub_703248_s1`,
 *   `struct sub_703248_s2`, `struct sub_703248_s3`,
 *   `struct sub_703248_s4`, `struct sub_703248_s5`,
 *   `struct sub_703248_s6` stand for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The globals.  Their types are not known: a global the code reaches by
 *   fields is declared as an array of the structure the code reaches,
 *   which places its first field at the global's address; `g_` and the
 *   address on the disc make their aliases.
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_703248` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_703248_s0;
struct sub_703248_s1;
struct sub_703248_s2;
struct sub_703248_s3;
struct sub_703248_s4;
struct sub_703248_s5;
struct sub_703248_s6;
struct sub_703248_s0 {
    struct sub_703248_s4 *f_0;
};
struct sub_703248_s1 {
    unsigned int f_0;
};
struct sub_703248_s2 {
    unsigned int f_0;
};
struct sub_703248_s3 {
    struct sub_703248_s5 *f_0;
};
struct sub_703248_s4 {
    struct sub_703248_s6 *f_0;
};
struct sub_703248_s5 {
    char pad_0[0x4];
    char *f_4;
};
struct sub_703248_s6 {
    char pad_0[0x4];
    char *f_4;
};

extern struct sub_703248_s0 g_1084DD68[];
extern struct sub_703248_s1 g_1084DD90[];
extern struct sub_703248_s2 g_1084DD94[];
extern void sub_7E5660(unsigned int);

void sub_703248(void)
{
    sub_7E5660(g_1084DD90->f_0);
    ((void (*)(char *, unsigned int, int, char *, int))(((struct sub_703248_s3
        *)g_1084DD68->f_0)->f_0)->f_4)(g_1084DD68->f_0, g_1084DD90->f_0, 0,
        "ps3/libmp3/libmp3_wwsjob.cpp", 0xB4);
    ((void (*)(char *, unsigned int, int, char *, int))((
        g_1084DD68->f_0)->f_0)->f_4)(g_1084DD68->f_0, g_1084DD94->f_0, 0,
        "ps3/libmp3/libmp3_wwsjob.cpp", 0xB5);
}
