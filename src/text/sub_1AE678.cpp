/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 7 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1AE678`
 * Address  : 0x001AE678 (disc)
 * Extent   : 0x001AE678 .. 0x001AE780 (264 bytes, 66 instructions)
 * Callee   : `sub_14220`, at 0x00014220 (disc)
 * Callee   : `sub_11870`, at 0x00011870 (disc)
 * Callee   : `sub_13C10`, at 0x00013C10 (disc)
 * Callee   : `sub_13210`, at 0x00013210 (disc)
 * Callee   : `sub_103E0`, at 0x000103E0 (disc)
 * Callee   : `sub_68070`, at 0x00068070 (disc)
 * Callee   : `sub_BF018`, at 0x000BF018 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

struct Unit;
struct Entry {
    char pad_0[0x40];
    Unit *unit;
};
struct Iterator { char pad[16]; };
struct Self {
    char pad_0[0x5d0];
    char effects[0x50];
    int f_620;
    int f_624;
    Iterator targets;
};

extern "C" {
Entry *sub_14220(Iterator *);
Entry *sub_11870(Iterator *);
bool sub_13C10(Unit *, int);
void sub_13210(Unit *);
void sub_103E0(int *, int);
void sub_68070(void *);
void sub_BF018(Self *);
}

static inline bool is_type(Entry *e, int id)
{
    if (!e->unit)
        return 0;
    return sub_13C10(e->unit, id);
}

extern "C"
void sub_1AE678(Self *self)
{
    for (Entry *e = sub_14220(&self->targets); e; e = sub_11870(&self->targets))
        if (is_type(e, 743))
            sub_13210(e->unit);
    sub_103E0(&self->f_624, 0);
    sub_103E0(&self->f_620, 0);
    sub_68070(self->effects);
    sub_BF018(self);
}
