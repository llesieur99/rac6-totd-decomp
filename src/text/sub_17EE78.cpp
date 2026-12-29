/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 5 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_17EE78`
 * Address  : 0x0017EE78 (disc)
 * Extent   : 0x0017EE78 .. 0x0017F160 (744 bytes, 186 instructions)
 * Callee   : `sub_11CD0`, at 0x00011CD0 (disc)
 * Callee   : `sub_12E20`, at 0x00012E20 (disc)
 * Callee   : `sub_13C20`, at 0x00013C20 (disc)
 * Callee   : `sub_13DC0`, at 0x00013DC0 (disc)
 * Callee   : `sub_BE418`, at 0x000BE418 (disc)
 * Global   : `g_groups`, at 0x10723AD4 (disc)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Global   : `g_objects`, at 0x10723AC0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008932DC, 0x00893330, 0x00893348, 0x0089334C, 0x00893350 (disc)
 * Moves a unit to one of the spots of its group: a random one onwards is
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * tried first, then the ones before it; a spot is taken when the query
 * around it answers true.  Names and layouts are provisional.
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */
typedef struct __attribute__((aligned(16))) { float x, y, z, w; } Vec;
struct Iterator { unsigned words[4]; };
struct Moby { char pad_0[0x30]; Vec position; char pad_40[0x50]; unsigned f_90; };
struct Unit { char pad_0[0x14]; Moby *moby; char pad_18[0x800]; int group; };
struct Group { char pad_0[4]; unsigned short *ids; char pad_8[2]; unsigned short count; char pad_c[4]; };
struct Object { char pad_0[0x30]; Vec position; char pad_40[0x50]; };
extern Group *g_groups;
extern unsigned g_106755B0;
extern Object *g_objects;
extern "C" {
void sub_11CD0(Iterator *);
void sub_12E20(Iterator *, Vec, float, unsigned);
bool sub_13C20(Iterator *);
void sub_13DC0(Iterator *);
}
extern "C" void sub_BE418(Unit *);
extern "C" void sub_17EE78(Unit *);
static inline unsigned random_below(unsigned n)
{
    g_106755B0 = (g_106755B0 * 214013u + 2531011u) >> 1;
    return g_106755B0 % n;
}
static inline Object *moby_of(int id)
{
    if (id == -1)
        return 0;
    return &g_objects[id];
}
static inline bool try_at(Unit *u, Group *group, unsigned i, float radius)
{
    Object *m = moby_of(group->ids[i]);
    if (m) {
        Iterator it;
        sub_11CD0(&it);
        sub_12E20(&it, m->position, radius, u->moby->f_90);
        if (sub_13C20(&it)) {
            u->moby->position = m->position;
            sub_BE418(u);
            sub_13DC0(&it);
            return true;
        }
        sub_13DC0(&it);
    }
    return false;
}
void sub_17EE78(Unit *u)
{
    if (u->group == -1)
        return;
    Group *group = &g_groups[u->group];
    if (!group)
        return;
    unsigned first = random_below(group->count);
    for (unsigned i = first; i < group->count; ++i)
        if (try_at(u, group, i, 2.0f))
            return;
    for (unsigned i = 0; i != first; ++i)
        if (try_at(u, group, i, 1.5f))
            return;
}
