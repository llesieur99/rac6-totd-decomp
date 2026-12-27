/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_17D508`
 * Address  : 0x0017D508 (disc)
 * Extent   : 0x0017D508 .. 0x0017D740 (568 bytes, 142 instructions)
 * Callee   : `sub_C0228`, at 0x000C0228 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0089325C, 0x00893260 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */

struct SelectionActor;
struct SelectionTable {
    char pad[0x3c];
    unsigned char (*armed)(SelectionActor *);
};
struct SelectionActor {
    const SelectionTable *table;
    char pad4[0x298];
    unsigned int state;
    char pada0[0x250];
    int primary;
    char pad4f4[4];
    int secondary;
    char pad4fc[0x5c];
    int blocked;
    char pad55c[8];
    int ready;

    bool late() const { return ready || state > 1; }
    int can_switch() const;
};

static inline int open_either(int blocked, int primary, int secondary)
{
    return !blocked && (primary != -1 || secondary != -1);
}

inline int SelectionActor::can_switch() const
{
    if (late())
        return secondary != -1;
    return open_either(blocked, primary, secondary);
}

extern "C" {
extern unsigned int g_106755B0;
int sub_C0228(SelectionActor *actor, unsigned int id);
int sub_17D508(SelectionActor *actor, unsigned int id);
}

static inline unsigned int next_random()
{
    g_106755B0 = (g_106755B0 * 214013u + 2531011u) >> 1;
    return g_106755B0;
}

int sub_17D508(SelectionActor *actor, unsigned int id)
{
    switch (id) {
    case 1:
        if (actor->can_switch())
            return (next_random() >> 15) & 1 ? 696 : 627;
        return 696;
    case 2:
        return 696;
    case 3:
        return actor->can_switch() ? 627 : 696;
    case 7:
        return 789;
    case 8:
        return 419;
    case 12:
        return 1030;
    case 16:
        return 793;
    case 19:
        return 794;
    case 20:
        return 472;
    case 22:
        return actor->table->armed(actor) ? 516 : -1;
    default:
        return sub_C0228(actor, id);
    }
}
