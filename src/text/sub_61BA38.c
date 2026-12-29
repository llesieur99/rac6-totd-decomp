/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_6AB530` and `sub_5BE718`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0061BA38
 * Extent   : 0x0061BA38 .. 0x0061BA9C (100 bytes, 25 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_5BE718`, at 0x005BE718 (disc)
 * Callee   : `sub_6AB530`, at 0x006AB530 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008A9308 (disc), the TOC entry it reads
 * Global   : `g_1069068C`, at 0x1069068C (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 100 bytes at
 *            0x0061BA38 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008A9308.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_61BA38.c
 *     disc: match: 100 bytes at 0x61BA38, and its TOC entries at 0x8A9308
 *
 * What the code does
 * ------------------
 * It calls `sub_6AB530` and `sub_5BE718`.
 *
 * The extent
 * ----------
 * A frame and two calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r9,-0x6B54(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a global is
 * relocated to the global, which the link places at its disc address.
 *
 * The frame
 * ---------
 * The local `l0` is in the frame of 160 bytes, above the 112 bytes it
 * starts with - the link area and the parameter area of the calls it
 * makes - and below the registers it saves; the size of the frame is the
 * compiler's, from the locals' sizes.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the prologue keeps the
 *   link register out of `r0`, as the renaming pass does, and the same
 *   source without the flag fails (docs/COMPILER.md, the link register).
 * * The language.  The file is in C, though the game's own files are C++
 *   where this function lies: the same statements in C++ give other
 *   bytes, and no C++ form that gives the disc's is known
 *   (docs/COMPILER.md, the language of the game's files).
 * * The two halfwords.  The code hands a callee a word it keeps in its
 *   frame first, or puts together there from two halfwords: the compiler
 *   does so for a structure of two halfwords passed by value.
 *   `struct sub_61BA38_halves` stands for that structure, whose name and
 *   fields are not known (docs/COMPILER.md, a structure of two
 *   halfwords).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_61BA38_s0`, `struct sub_61BA38_s1` stand for what a
 *   pointer points to: only the fields the code reaches are written, at
 *   their offsets, named by them, with padding between them; the rest of
 *   the layout is unknown.  The code reaches the fields through the
 *   structure because the compiler then keeps each field's offset in the
 *   load or store that uses it, as the disc does; a byte pointer plus an
 *   offset makes it compute the address apart when the code reaches the
 *   same field twice.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The locals.  Each address the code takes in its frame starts one
 *   local, and the loads and stores from there up to the next are its
 *   fields; a structure stands for a local with more than one, or for one
 *   larger than what the code reaches.  The compiler places the locals by
 *   their sizes, so the order of their declarations shows only between
 *   locals of one size.  Their types and names are not known.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The return.  `void` is written.  Handing on a 64-bit result gives the
 *   same bytes and is not ruled out; an `int` or pointer result would be
 *   extended, and the function would be longer.
 * * The name.  `sub_61BA38` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_61BA38_halves {
    unsigned short f_0;
    unsigned short f_2;
};

struct sub_61BA38_aligned {
    struct sub_61BA38_halves h;
} __attribute__((aligned(4)));

struct sub_61BA38_s0;
struct sub_61BA38_s1;
struct sub_61BA38_s0 {
    unsigned short f_0;
    unsigned short f_2;
};
struct sub_61BA38_s1 {
    char pad_0[0x4];
    union {
        struct sub_61BA38_aligned r0;
        unsigned short h[2];
    } f_4;
};

extern struct sub_61BA38_s0 g_1069068C[];
extern void sub_5BE718(char *, struct sub_61BA38_halves);
extern char *sub_6AB530(void);

void sub_61BA38(struct sub_61BA38_s1 *p0)
{
    struct sub_61BA38_halves l0;
    char *r0 = sub_6AB530();
    l0 = p0->f_4.r0.h;
    sub_5BE718(r0, l0);
    unsigned short v0 = g_1069068C->f_2;
    unsigned short v1 = g_1069068C->f_0;
    p0->f_4.h[1] = v0;
    p0->f_4.h[0] = v1;
}
