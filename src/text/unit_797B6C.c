/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Functions of one source file: a routine and the functions that call
 * it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_797B6C`
 * Address  : 0x00797B6C
 * Extent   : 0x00797B6C .. 0x00797C00 (148 bytes, 37 instructions)
 * Symbol   : `sub_797C00`
 * Address  : 0x00797C00
 * Extent   : 0x00797C00 .. 0x00797C10 (16 bytes, 4 instructions)
 * Callee   : `sub_798FA8`, at 0x00798FA8 (disc)
 * Callee   : `sub_79A404`, at 0x0079A404 (disc)
 * Callee   : `sub_79A55C`, at 0x0079A55C (disc)
 * Callee   : `sub_7A01F0`, at 0x007A01F0 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $)
 * Flags    : -O2 -falign-functions=4 -mminimal-toc -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 164 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_797B6C`.  If the test succeeds, pass two results and the signed field at 4.
 * * `sub_797C00`.  Reverse the arguments.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-mminimal-toc` is the file's: without it the file fails
 *   (1 of its 2 functions differs).
 * * The compiler.  The functions lie in the range docs/COMPILER.md
 *   gives GCC 4.0.2, and the same file with GCC 4.1.1 does not
 *   reproduce them.
 * * The language.  The file is C. The bytes of most bodies do not tell
 *   the two languages apart.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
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

struct Owner { char pad[24]; char *data; };
struct Item { void *field_0; int value; };

extern int sub_798FA8(struct Item *);
extern void *sub_79A404(struct Item *);
extern void *sub_79A55C(struct Item *);
extern void sub_7A01F0(char *, void *, void *, int, int);

void sub_797B6C(struct Owner *owner, struct Item *item)
{
    if (sub_798FA8(item)) {
        void *first = sub_79A404(item);
        void *second = sub_79A55C(item);
        sub_7A01F0(owner->data + 4, second, first, 0, item->value);
    }
}

void sub_797C00(struct Item *item, struct Owner *owner)
{
    sub_797B6C(owner, item);
}
