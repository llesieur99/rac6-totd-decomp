/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with two tests: it calls five functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x0023BDF8
 * Extent   : 0x0023BDF8 .. 0x0023BF08 (272 bytes, 68 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_11330`, at 0x00011330 (disc)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_23B770`, at 0x0023B770 (disc)
 * Callee   : `sub_23B818`, at 0x0023B818 (disc)
 * TOC      : 0x0088FF38 (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008979E4 (disc), the TOC entry it reads
 * Global   : `g_10060B98`, at 0x10060B98 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 * Result   : **byte-exact on the disc**, the target.  The 272 bytes at
 *            0x0023BDF8 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008979E4.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_23BDF8.c
 *     disc: match: 272 bytes at 0x23BDF8, and its TOC entries at 0x8979E4
 *
 * What the code does
 * ------------------
 * It calls `sub_23B818`. It tests a condition: when it holds, it returns
 * `1`; otherwise it calls `sub_11330` and tests again. It returns an
 * `int`.
 *
 * The extent
 * ----------
 * A frame and five calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.  A call through a pointer owes nothing to the link step: the
 * pointer is the address of the function's descriptor, `bctrl` jumps to
 * the address in its first word with its second in `r2`, the callee's
 * TOC, and the caller's TOC waits in its save slot at `0x28(r1)`, where
 * the compiler stores it before the call and loads it back after
 * (docs/ABI.md).  Its last 4 bytes are a `nop` the assembler writes, and
 * the disc has it before the next function: the compiler aligns on eight
 * bytes a label only a branch reaches (`.p2align 3`), the function's
 * section takes that alignment, and its size is rounded to it.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r9,0x7AAC(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes one four-byte
 * entry (`.tc32`) for the file, the link lays it from the slot, and the
 * SDK's linker computes the displacements from the base, which it takes
 * 0x8000 past the start of the output's `.got`.  The bytes of the entry
 * are compared too: an entry that holds the address of a global is
 * relocated to the global, which the link places at its disc address.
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
 * * The arguments of `sub_11330`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4`, `r5`, `r9` is its own.
 * * The arguments of `sub_12B60`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r4` is its own.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_23BDF8_s1`, `struct sub_23BDF8_s2`,
 *   `struct sub_23BDF8_s3`, `struct sub_23BDF8_s4`,
 *   `struct sub_23BDF8_s5` stand for what a pointer points to: only the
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
 * * The global.  Its type is not known: it is reached as bytes, and no
 *   structure is invented for it.  `g_` and the address on the disc make
 *   its alias.
 * * The function a pointer leads to.  Its type is written at the call,
 *   from what the code hands over and uses; the code reaches the pointer
 *   by the offsets it reads, and the table it is read from - a structure
 *   of function pointers, or a C++ class's table of virtual functions -
 *   is not named.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_23BDF8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_23BDF8_s1;
struct sub_23BDF8_s2;
struct sub_23BDF8_s3;
struct sub_23BDF8_s4;
struct sub_23BDF8_s5;
struct sub_23BDF8_s1 {
    char pad_0[0x7C];
    char *f_7c;
};
struct sub_23BDF8_s2 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_23BDF8_s3 {
    char pad_0[0x14];
    unsigned int f_14;
};
struct sub_23BDF8_s4 {
    struct sub_23BDF8_s1 *f_0;
};
struct sub_23BDF8_s5 {
    char pad_0[0x10];
    struct sub_23BDF8_s4 *f_10;
    char pad_14[0x10];
    unsigned char f_24;
};

extern float g_10060B98;
extern unsigned char sub_11330(unsigned int);
extern float sub_12B60(unsigned int);
extern unsigned char sub_23B770(char *);
extern unsigned char sub_23B818(char *);

int sub_23BDF8(struct sub_23BDF8_s5 *p0)
{
    unsigned char r0 = sub_23B818(p0);
    if (r0 != 0 || (!((!(sub_12B60(((struct sub_23BDF8_s2 *)p0->f_10)->f_14) >
        g_10060B98 && p0->f_24 != 0)) || ((unsigned char (*)(char *, int))((
        p0->f_10)->f_0)->f_7c)(p0->f_10, 0x46A) == 0))) {
        return 1;
    } else {
        unsigned char r2 = sub_11330(((struct sub_23BDF8_s3 *)p0->f_10)->f_14);
        if (r2 != 0) {
            unsigned char r3 = sub_23B770(p0);
            return (unsigned char)r3;
        } else {
            return 0;
        }
    }
}
