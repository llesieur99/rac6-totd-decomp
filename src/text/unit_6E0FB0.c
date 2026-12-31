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
 * Symbol   : `sub_6E1148`
 * Address  : 0x006E1148
 * Extent   : 0x006E1148 .. 0x006E14E4 (924 bytes, 231 instructions)
 * Symbol   : `sub_6E14E4`
 * Address  : 0x006E14E4
 * Extent   : 0x006E14E4 .. 0x006E14E8 (4 bytes, 1 instruction)
 * Symbol   : `sub_6E2734`
 * Address  : 0x006E2734
 * Extent   : 0x006E2734 .. 0x006E2738 (4 bytes, 1 instruction)
 * Callee   : `sub_6E0854`, at 0x006E0854 (disc)
 * Callee   : `sub_6E474C`, at 0x006E474C (disc)
 * TOC      : 0x008AFE5C (disc)
 * Slots    : 0x008AAFC0, 0x008AAFDC, 0x008AAFF8, 0x008AB000,
 *            0x008AB004 (disc)
 * Global   : `g_100E7564`, at 0x100E7564 (disc)
 * Global   : `g_1088BD58`, at 0x1088BD58 (disc)
 * Global   : `g_10887210`, at 0x10887210 (disc)
 * Global   : `g_10734EC0`, at 0x10734EC0 (disc)
 * Global   : `g_10887108`, at 0x10887108 (disc)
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
 * of the European disc, 1116 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_6E0FB0`. Calls `sub_6E474C(p0)`, clears fields of entry `p0` in
 *   `g_10887210` and unlinks it from the list rooted at `g_10734EC0`.
 * * `sub_6E1148`. Takes a free entry in the range of group `p0`, or
 *   evicts the one of lowest priority and oldest time.  Returns the
 *   index, or -1 when that one has flag bit 0 set, a priority above `p1`
 *   or above 125, or state 3.
 * * `sub_6E14E4`. Tail-calls `sub_6E1148`.
 * * `sub_6E2734`. Tail-calls `sub_6E0FB0`.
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
    unsigned int state;
    void *arg;
    void (*callback)(int, void *, int);
    char pad_14[0x1a - 0x14];
    unsigned char priority;
    unsigned char group;
    unsigned int time;
    char pad_20[0x4c - 0x20];
    int flags;
    char pad_50[0x64 - 0x50];
};

struct range_6E0EC8 {
    short first;
    short last;
};

extern struct node_6E0D30 g_10887210[];
extern struct node_6E0D30 *g_10734EC0;
extern struct range_6E0EC8 g_100E7564[];
extern unsigned int g_1088BD58[];
extern unsigned char g_10887108[];
extern void sub_6E474C(int);
extern unsigned int sub_6E0854(void);

void sub_6E0FB0(int p0);
int sub_6E1148(int p0, int p1, int p2);
int sub_6E14E4(int p0, int p1, int p2);
void sub_6E2734(int p0);

void sub_6E0FB0(int p0)
{
    struct node_6E0D30 *entry;
    struct node_6E0D30 *cur;

    sub_6E474C(p0);
    entry = &g_10887210[p0];
    entry->state = 0;
    entry->arg = 0;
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

int sub_6E1148(int p0, int p1, int p2)
{
    int i;
    int best;
    int first;
    int end;

    if (p0 > 15)
        p0 = 15;
    first = g_100E7564[p0].first;
    end = g_100E7564[p0].last + 1;
    for (i = first; i < end; i++) {
        if (g_10887210[i].state == 0) {
            g_10887210[i].state = 2;
            g_10887210[i].time = sub_6E0854();
            g_10887210[i].priority = p1;
            g_10887210[i].group = p0;
            if (p2)
                g_10887210[i].flags = 1;
            else
                g_10887210[i].flags = 0;
            g_10887108[i] = 4;
            return i;
        }
    }
    best = first;
    for (i = first + 1; i < end; i++) {
        if (g_10887210[i].state == 3)
            continue;
        if (g_10887210[i].flags & 1)
            continue;
        if (g_10887210[i].priority < g_10887210[best].priority)
            best = i;
        else if (g_10887210[i].priority == g_10887210[best].priority
                 && g_10887210[i].time < g_10887210[best].time)
            best = i;
    }
    if (g_10887210[best].flags & 1)
        return -1;
    if (g_10887210[best].priority > p1)
        return -1;
    if (g_10887210[best].priority > 125)
        return -1;
    if (g_10887210[best].state == 3)
        return -1;
    if (g_10887210[best].callback)
        g_10887210[best].callback(best, g_10887210[best].arg, 1);
    g_10887210[best].callback = 0;
    g_1088BD58[best / 32] &= ~(1 << (best % 32));
    sub_6E0FB0(best);
    g_10887210[best].state = 2;
    g_10887210[best].time = sub_6E0854();
    g_10887210[best].priority = p1;
    if (p2)
        g_10887210[best].flags = 1;
    else
        g_10887210[best].flags = 0;
    g_10887210[best].group = p0;
    g_10887108[best] = 4;
    return best;
}

int sub_6E14E4(int p0, int p1, int p2)
{
    return sub_6E1148(p0, p1, p2);
}

void sub_6E2734(int p0)
{
    sub_6E0FB0(p0);
}
