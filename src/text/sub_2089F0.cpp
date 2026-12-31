/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 1 callee.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_2089F0`
 * Address  : 0x002089F0 (disc)
 * Extent   : 0x002089F0 .. 0x00208A80 (144 bytes, 36 instructions)
 * Callee   : `sub_206FE0`, at 0x00206FE0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections -fno-exceptions
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
typedef struct {
    int f_0, f_4;
    unsigned char kind;
} Item;
typedef struct {
    Item *item;
    int f_4;
    int id;
} Entry;
typedef struct {
    char pad0[100];
    char *mover;
    char pad68[80];
    bool flag;
} Unit;

extern void sub_206FE0(unsigned long long);

void sub_2089F0(Unit *u)
{
    Item *item;
    Entry *e;

    sub_206FE0((unsigned)u);
    item = 0;
    e = (Entry *)(u->mover + 0x154C);
    if (e->id == 830)
        item = e->item;
    u->flag = item->kind == 1;
}
}
