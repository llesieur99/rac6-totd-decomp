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
 * Symbol   : `sub_6E0FB0`
 * Address  : 0x006E0FB0
 * Extent   : 0x006E0FB0 .. 0x006E1068 (184 bytes, 46 instructions)
 * Symbol   : `sub_6E2734`
 * Address  : 0x006E2734
 * Extent   : 0x006E2734 .. 0x006E2738 (4 bytes, 1 instruction)
 * Callee   : `sub_6E474C`, at 0x006E474C (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slots    : 0x008AAFF8, 0x008AB000 (disc)
 * Global   : `g_10887210`, at 0x10887210 (disc)
 * Global   : `g_10734EC0`, at 0x10734EC0 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $)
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
 * of the European disc, 188 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_6E0FB0`. Calls `sub_6E474C(p0)`, clears fields at 0x8 and 0xC of
 *   entry `p0` in `g_10887210`, and unlinks it from the singly linked list
 *   rooted at `g_10734EC0`.
 * * `sub_6E2734`. Tail-calls `sub_6E0FB0(p0)`.
 *
 * What is still a hypothesis
 * --------------------------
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

struct node_6E0D30 {
    struct node_6E0D30 *next;
    int f_4;
    int f_8;
    int f_c;
    char pad_10[0x64 - 0x10];
};

extern struct node_6E0D30 g_10887210[];
extern struct node_6E0D30 *g_10734EC0;
extern void sub_6E474C(int);

void sub_6E0FB0(int p0);
void sub_6E2734(int p0);

void sub_6E0FB0(int p0)
{
    struct node_6E0D30 *entry;
    struct node_6E0D30 *cur;

    sub_6E474C(p0);
    entry = &g_10887210[p0];
    entry->f_8 = 0;
    entry->f_c = 0;
    if (entry == g_10734EC0) {
        g_10734EC0 = entry->next;
        return;
    }
    cur = g_10734EC0;
    while (cur != 0) {
        if (cur->next == entry) {
            cur->next = entry->next;
            break;
        }
        cur = cur->next;
    }
}

void sub_6E2734(int p0)
{
    sub_6E0FB0(p0);
}
