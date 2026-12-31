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
 * Symbol   : `sub_6DAA1C`
 * Address  : 0x006DAA1C
 * Extent   : 0x006DAA1C .. 0x006DAAE0 (196 bytes, 49 instructions)
 * Symbol   : `sub_6DAAE0`
 * Address  : 0x006DAAE0
 * Extent   : 0x006DAAE0 .. 0x006DAAE8 (8 bytes, 2 instructions)
 * Symbol   : `sub_6DAD24`
 * Address  : 0x006DAD24
 * Extent   : 0x006DAD24 .. 0x006DAD2C (8 bytes, 2 instructions)
 * Callee   : `sub_6DD974`, at 0x006DD974 (disc)
 * Callee   : `sub_6D93B8`, at 0x006D93B8 (disc)
 * Callee   : `sub_6D93E8`, at 0x006D93E8 (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slots    : 0x008AAE68, 0x008AAE98 (disc)
 * Global   : `g_107349D0`, at 0x107349D0 (disc)
 * Global   : `g_107349C8`, at 0x107349C8 (disc)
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
 * of the European disc, 212 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_6DAA1C`.  Finds a node and unlinks it between two calls.
 * * `sub_6DAAE0`.  Removes a node from the list at g_107349D0.
 * * `sub_6DAD24`.  Removes a node from the list at g_107349C8.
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

struct node {
    char pad[48];
    struct node *next;
};

extern struct node *g_107349D0, *g_107349C8;
extern void sub_6DD974(struct node *, int);
extern void sub_6D93B8(int *);
extern void sub_6D93E8(int);

void sub_6DAA1C(struct node *target, struct node **head)
{
    struct node *current = *head;
    struct node *prev = 0;
    int state;

    if (!target)
        return;
    for (; current; current = current->next) {
        if (current == target)
            break;
        prev = current;
    }
    if (!current)
        return;
    sub_6DD974(current, 1);
    sub_6D93B8(&state);
    if (prev)
        prev->next = current->next;
    else
        *head = current->next;
    sub_6D93E8(state);
}

void sub_6DAAE0(struct node *target)
{
    sub_6DAA1C(target, &g_107349D0);
}

void sub_6DAD24(struct node *target)
{
    sub_6DAA1C(target, &g_107349C8);
}
