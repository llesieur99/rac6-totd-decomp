/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A setter with no tests: it writes five fields.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Address  : 0x007E4468
 * Extent   : 0x007E4468 .. 0x007E44A8 (64 bytes, 16 instructions)
 * Package  : NPUA80965 v01.00, at 0x0080F8A0 .. 0x0080F8E0
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4
 * Result   : Byte-exact at both placements (64 bytes each).
 *
 * The proof
 * ---------
 * The complete leaf occurs once in each text segment. The module
 * descriptors identify both entries. Compile and link the source
 * separately at the two addresses, and compare every byte:
 *
 *     python tools/verify_bodies.py sub_7E4468.c
 *
 * What the code does
 * ------------------
 * It writes five fields.
 *
 * The extent
 * ----------
 * A leaf: no frame and no call, so no call for the link step to rewrite.
 * The start is in the module descriptor; the extent ends with the last of
 * its blocks, after the code of every test, and every byte of it is
 * compared.
 *
 * What is still a hypothesis
 * --------------------------
 * * The types.  The widths of the loads and stores are the code's, and a
 *   pointer and a 32-bit integer often give the same bytes.
 *   `struct sub_7E4468_s0` stands for what a pointer points to: only the
 *   fields the code reaches are written, at their offsets, named by them,
 *   with padding between them; the rest of the layout is unknown.  The
 *   code reaches the fields through the structure because the compiler
 *   then keeps each field's offset in the load or store that uses it, as
 *   the disc does; a byte pointer plus an offset makes it compute the
 *   address apart when the code reaches the same field twice.
 * * The order of the stores.  The compiler's scheduler moves stores: the
 *   source writes them in an order that gives the retail one, which need
 *   not be the authors' order.
 * * The name.  `sub_7E4468` is an alias: it says the place on the disc,
 *   the target, where it was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the body
 * is counted.
 */

struct sub_7E4468_s0;
struct sub_7E4468_s0 {
    char pad_0[0x8];
    char *f_8;
};

void sub_7E4468(struct sub_7E4468_s0 *p0,
                int p1,
                int p2,
                unsigned char p3,
                unsigned char p4)
{
    char *v0 = p0->f_8;
    p0->f_8 = (v0 + 0x8);
    union {
        unsigned long long word;
        struct {
            unsigned long long : 23;
            unsigned long long value : 4;
            unsigned long long : 37;
        } field;
    } bits0;
    bits0.word = ((unsigned long long)0x200 << 32);
    bits0.field.value = (p1 & 0xF);
    *(unsigned long long *)v0 = bits0.word;
    *(unsigned char *)(v0 + 0x4) = p3;
    *(unsigned char *)(v0 + 0x5) = p4;
    union {
        unsigned long long word;
        struct {
            unsigned long long : 49;
            unsigned long long value : 7;
            unsigned long long : 8;
        } field;
    } bits1;
    bits1.word = *(const unsigned long long *)v0;
    bits1.field.value = (p2 & 0x7F);
    *(unsigned long long *)v0 = bits1.word;
}
