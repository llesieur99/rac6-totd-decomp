/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with no tests: it calls `sub_6E3768` and `sub_6E3E28`.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x006D9410
 * Extent   : 0x006D9410 .. 0x006D9450 (64 bytes, 16 instructions)
 * Package  : not claimed.  The pairing of the two builds (docs/TARGET.md)
 *            does not place it, and a match in the package is not claimed
 * Callee   : `sub_6E3768`, at 0x006E3768 (disc)
 * Callee   : `sub_6E3E28`, at 0x006E3E28 (disc)
 * TOC      : 0x008AFE5C (disc), the base the module descriptor
 *            gives the function
 * Slot     : 0x008AADFC (disc), the first of the two TOC entries it reads
 * Global   : `g_100E6CEC`, at 0x100E6CEC (disc)
 * Strings  : 0x1002CAA0 (disc), the file's string literals
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $),
 *            target ppu-lv2 - the published sources of the SDK 1.8.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : **byte-exact on the disc**, the target.  The 64 bytes at
 *            0x006D9410 are reproduced, the linked TOC entries hold what
 *            the disc's hold at 0x008AADFC and the linked strings are the
 *            disc's bytes at 0x1002CAA0.
 *
 * The proof
 * ---------
 * The candidate is compiled with GCC 4.0.2, the second compiler of the
 * retail build, and linked at the measured address, with the callees at
 * their retail addresses, its TOC entries at the slot and the TOC base at
 * the disc's; the code is compared with the disc's bytes, and so are the
 * entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv sub_6D9410.c
 *     disc: match: 64 bytes at 0x6D9410, and its TOC entries at 0x8AADFC,
 *       and its strings at 0x1002CAA0
 *
 * What the code does
 * ------------------
 * It calls `sub_6E3768` and `sub_6E3E28`, writes one field and returns
 * `0`. It returns an `int`.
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
 * The function reads two entries of the TOC, which follow each other in
 * the order the code first reads them, the first time with
 * `lwz r3,-0x5060(r2)`.  The base is the module descriptor's for this
 * function - one of the disc's three - and the gate checks it; the slot
 * is the base plus the displacement.  The compiler writes two four-byte
 * entries (`.tc32`) for the file, the link lays them from the slot, and
 * the SDK's linker computes the displacements from the base, which it
 * takes 0x8000 past the start of the output's `.got`.  The bytes of the
 * entries are compared too: an entry that holds the address of a global
 * is relocated to the global, which the link places at its disc address;
 * an entry that holds the address of a string is relocated to the literal
 * of the source, which the compiler writes with the file's other strings,
 * each on eight bytes, in the order of their first use; the link places
 * them at 0x1002CAA0, the `Strings` line, and the gate compares their
 * bytes with the disc's.
 *
 * What is still a hypothesis
 * --------------------------
 * * The arguments of `sub_6E3768`.  The code hands it two, more than the
 *   one its own code reads (docs/ABI.md, a routine's arity): no
 *   instruction reads what the caller wrote in `r4` before the call, and
 *   the compiler keeps no value nothing uses.
 * * The arguments of `sub_6E3E28`.  The code hands it none, as many as
 *   its own code reads (docs/ABI.md, a routine's arity); what the caller
 *   wrote in `r9` is its own.
 * * The compiler.  Only GCC 4.0.2, the compiler of the SDK's previous
 *   generation, gives these bytes: the same source compiled with GCC
 *   4.1.1, the one of the game's own files, fails (docs/COMPILER.md, the
 *   second compiler).
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_6D9410_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The global.  Its type is not known: it is declared as an array of the
 *   structure the code reaches, which places its first field at its
 *   address; `g_` and the address on the disc make its alias.
 * * The callees' prototypes.  They are read from what the code hands over
 *   and uses: an argument a callee ignores, or a result nothing uses,
 *   does not show; `void` is written for a result the code drops.
 * * The name.  `sub_6D9410` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_6D9410_s0;
struct sub_6D9410_s0 {
    unsigned int f_0;
};

extern struct sub_6D9410_s0 g_100E6CEC[];
extern unsigned int sub_6E3768(char *, int);
extern void sub_6E3E28(void);

int sub_6D9410(void)
{
    unsigned int r0 = sub_6E3768("snd_tick_lock_sema", 2);
    g_100E6CEC->f_0 = r0;
    sub_6E3E28();
    return 0;
}
