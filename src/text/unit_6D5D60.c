/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Functions of one source file: routines and the functions that call
 * them.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_6D5D60`
 * Address  : 0x006D5D60
 * Extent   : 0x006D5D60 .. 0x006D5F80 (544 bytes, 136 instructions)
 * Symbol   : `sub_6D5F80`
 * Address  : 0x006D5F80
 * Extent   : 0x006D5F80 .. 0x006D5F88 (8 bytes, 2 instructions)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 552 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_6D5D60`. Emits command-buffer words into the context `p0` from
 *   descriptor `p1` with mode `p2`.
 * * `emit_6D5AE0`. Inlined: writes one method word and its data word.
 * * `sub_6D5F80`. Tail-calls `sub_6D5D60(p0, p1, 0)`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The language.  The file is C. The bytes of most bodies do not tell
 *   the two languages apart.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The extent.  The last 4 bytes of `sub_6D5D60` are a `nop` the
 *   compiler writes after its last return, inside the function's
 *   section.
 * * The file.  It holds the functions that show they share it; the
 *   game's file held others too, whose calls to these do not show it.
 * * The names.  Each `sub_` name is an alias: it says the place on the
 *   US disc where the function lies.
 *
 * Reopening condition
 * -------------------
 * The source matches the European disc. The gate has to be run on the
 * US disc before the bodies are proven there.
 */

struct cmd_ctx_6D5AE0 {
    unsigned int *begin;
    unsigned int *end;
    unsigned int *current;
    int (*callback)(struct cmd_ctx_6D5AE0 *, unsigned int);
};

struct desc_6D5AE0 {
    unsigned int f_0;
    unsigned int f_4;
    unsigned short f_8;
    unsigned short f_a;
    unsigned short f_c;
    unsigned short f_e;
    unsigned int f_10;
    unsigned char f_14;
};

void sub_6D5D60(struct cmd_ctx_6D5AE0 *p0, const struct desc_6D5AE0 *p1,
                unsigned int p2);
void sub_6D5F80(struct cmd_ctx_6D5AE0 *p0, const struct desc_6D5AE0 *p1);

static __inline__ void emit_6D5AE0(struct cmd_ctx_6D5AE0 *p0, unsigned int m, unsigned int d)
{
    p0->current[0] = m;
    p0->current[1] = d;
    p0->current += 2;
}

void sub_6D5D60(struct cmd_ctx_6D5AE0 *p0, const struct desc_6D5AE0 *p1,
                unsigned int p2)
{
    unsigned int offset = p1->f_0;
    unsigned int mask;
    unsigned int a;
    unsigned int c;
    unsigned int reg;
    unsigned int mode;
    unsigned int control;

    if (p0->current + 4 > p0->end && p0->callback(p0, 4) != 0)
        return;

    emit_6D5AE0(p0, 0x000408E4U, (offset & 0x1FFFFFFFU) | (p2 + 1U));
    emit_6D5AE0(p0, 0x00041FF4U, p1->f_4);

    mask = p1->f_8;
    a = p1->f_a;
    c = p1->f_c;
    reg = 0x0B40U;
    while (mask != 0) {
        if (mask & 1U) {
            if (p0->current + 2 > p0->end && p0->callback(p0, 2) != 0)
                return;
            emit_6D5AE0(p0, 0x00040000U | reg, (a & 1U) | ((c & 1U) << 4));
        }
        mask >>= 1;
        a >>= 1;
        c >>= 1;
        reg += 4;
    }

    mode = p1->f_14;
    if (mode <= 1U)
        mode = 0x02000000U;
    else
        mode <<= 24;
    control = p1->f_10;

    if (p0->current + 2 > p0->end && p0->callback(p0, 2) != 0)
        return;
    emit_6D5AE0(p0, 0x00041D60U, mode | control);
}

void sub_6D5F80(struct cmd_ctx_6D5AE0 *p0, const struct desc_6D5AE0 *p1)
{
    sub_6D5D60(p0, p1, 0);
}
