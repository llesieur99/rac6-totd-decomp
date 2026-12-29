/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of one call and 13 branches.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_C0258`
 * Address  : 0x000C0258
 * Extent   : 0x000C0258 .. 0x000C04D0 (632 bytes, 158 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00890198 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-rtti -fno-exceptions
 *            -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_C0258.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses.  The names, the types and the layouts are inferences.
 */

/* An index is -1 when there is none. */
static inline int either(int primary, int secondary)
{
    return primary != -1 || secondary != -1;
}
static inline int open_either(int blocked, int primary, int secondary)
{
    return !blocked && (primary != -1 || secondary != -1);
}

struct SelectionActor;
struct SelectionTable {
    char pad[0x58];
    int (*select)(SelectionActor *, int);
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
    int can_select() const
    {
        if (blocked)
            return 0;
        if (late())
            return secondary != -1;
        return either(primary, secondary);
    }
    int can_switch() const
    {
        if (late())
            return secondary != -1;
        return open_either(blocked, primary, secondary);
    }
};

extern "C" int sub_C0258(SelectionActor *actor, unsigned int id);
/* The text a request is answered with, by the request's number. */
extern "C" int sub_C0258(SelectionActor *actor, unsigned int id)
{
    switch (id) {
    case 1:
    case 2:
        if (actor->can_select())
            return actor->table->select(actor, 3);
        return 406;
    case 3:
        return actor->can_switch() ? 420 : 700;
    case 4:
        return 481;
    case 5:
        return 661;
    case 7:
        return 414;
    case 8:
        return 419;
    case 9:
        return 460;
    case 12:
        return 459;
    case 13:
        return 657;
    case 14:
        return 704;
    case 15:
        return 452;
    case 16:
        return 463;
    case 17:
        return 416;
    case 18:
        return 677;
    case 19:
        return 364;
    case 20:
        return 472;
    case 21:
        return 408;
    case 22:
        return 516;
    case 23:
        return 728;
    case 24:
        return 837;
    case 25:
        return 1368;
    case 26:
        return 1536;
    default:
        return -1;
    }
}
