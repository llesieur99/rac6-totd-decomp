/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with one test: it calls six functions.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x008150C8
 * Extent   : 0x008150C8 .. 0x008151C8 (256 bytes, 64 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_817F48`, at 0x00817F48 (disc)
 * Callee   : `sub_820478`, at 0x00820478 (disc)
 * Callee   : `sub_820620`, at 0x00820620 (disc)
 * Callee   : `sub_825CB8`, at 0x00825CB8 (disc)
 * Callee   : `sub_825D70`, at 0x00825D70 (disc)
 * Callee   : `sub_8282B8`, at 0x008282B8 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008ACFCC (disc), the TOC entry it reads
 * Global   : `g_1088C168`, at 0x1088C168 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 256 bytes at
 *            0x008150C8 are reproduced, and the linked TOC entry holds
 *            what the disc's holds at 0x008ACFCC.
 *
 * The proof
 * ---------
 * The candidate is compiled with the compiler that produced the retail
 * build's family and linked at the measured address, with the callees at
 * their retail addresses, its TOC entry at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so is the
 * entry:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_8150C8.c
 *     disc: match: 256 bytes at 0x8150C8, and its TOC entries at 0x8ACFCC
 *
 * What the code does
 * ------------------
 * It calls `sub_825D70` and `sub_820478` and `sub_820620`. It tests
 * `r2 != 0 && g_1088C168.a[(short)r2->f_4] == 0`: when it holds, it calls
 * `sub_817F48` and `sub_8282B8` and writes one field. It calls
 * `sub_825CB8`. It returns a `char *`.
 *
 * The extent
 * ----------
 * A frame and six calls.  The start is in the module descriptor; the
 * extent ends with the last of its blocks, after the code of every test,
 * and every byte of it is compared.  The callees are placed at the
 * addresses the disc's own `bl` name, and the link step applies the SDK's
 * call rule.
 *
 * The TOC
 * -------
 * The function reads one entry of the TOC, the first time with
 * `lwz r31,-0x2E90(r2)`.  The base is the module descriptor's for this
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
 * * The arguments of `sub_817F48`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arguments of `sub_825CB8`.  The code hands it one, as many as its
 *   own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The arrays.  The code adds a sign-extended index to a base and keeps
 *   a displacement in the access: the element of an array member, which
 *   GCC adds to its base in 64 bits, where a pointer plus an integer is
 *   summed on 32 bits and extended again (`clrldi`).
 *   `struct sub_8150C8_a0` stands for what holds the array: GCC keeps the
 *   part of a member's offset that is a multiple of 16 with the index and
 *   the rest in the displacement, so the offsets are chosen to give the
 *   disc's split (docs/COMPILER.md, an element of an array member); the
 *   array's length, and the layout around it, are not known, and `[1]` is
 *   written.
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_8150C8_s0` stands for what a pointer points to: only the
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
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_8150C8` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_8150C8_a0 {
    unsigned int a[1];
};

struct sub_8150C8_s0;
struct sub_8150C8_s0 {
    char pad_0[0x4];
    unsigned short f_4;
};

extern struct sub_8150C8_a0 g_1088C168;
extern char *sub_817F48(int);
extern char *sub_820478(void);
extern char *sub_820620(char *, char *, char *, int);
extern void sub_825CB8(int);
extern void sub_825D70(int);
extern void sub_8282B8(char *);

char *sub_8150C8(char *p0, char *p1)
{
    sub_825D70(2);
    char *r1 = sub_820478();
    struct sub_8150C8_s0 *r2 = sub_820620(p0, p1, r1, -1);
    if (r2 != 0 && g_1088C168.a[(short)r2->f_4] == 0) {
        char *r4 = sub_817F48(0x28);
        sub_8282B8(r4);
        g_1088C168.a[(short)r2->f_4] = r4;
    }
    sub_825CB8(2);
    return r2;
}
