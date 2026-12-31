/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 4 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_2196C0`
 * Address  : 0x002196C0 (disc)
 * Extent   : 0x002196C0 .. 0x00219848 (392 bytes, 98 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * Callee   : `sub_11520`, at 0x00011520 (disc)
 * Callee   : `sub_12C70`, at 0x00012C70 (disc)
 * Callee   : `sub_13930`, at 0x00013930 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
struct Entries { char pad[64]; char *base; };
struct Actor { char pad[84]; struct Entries *entries; char gap[60]; unsigned field_94; };
struct Other { char pad[20]; struct Actor *actor; char gap[24]; int *id; };
struct Owner { void (**methods)(void *,int,int); };
struct State {
    char pad[4];
    struct Actor *actor;
    char gap[12];
    char *owner;
    unsigned field_18, index;
    char rest[92];
    int id;
    unsigned other_index;
};
extern void sub_11230(struct Actor *,char *,float,float,float);
extern char *sub_12C70(struct Actor *);
extern struct Other *sub_11520(void *);
extern void sub_13930(unsigned,char *,char *,struct Actor *);

void sub_2196C0(struct State *p, float x, float y, float z)
{
    struct Actor *a = p->actor;
    p->field_18 = 0;
    sub_11230(a, a->entries->base + p->index * 32, x, y, z);
    char *first = sub_12C70(p->actor);
    struct Other *other = sub_11520(p->owner + 7680);
    if (other && *other->id == p->id) {
        struct Actor *b = other->actor;
        sub_11230(b, b->entries->base + p->other_index * 32, x, y, z);
        char *second = sub_12C70(b);
        sub_13930(p->actor->field_94, first, second, b);
    } else {
        struct Owner *obj = (struct Owner *)(p->owner + 7680);
        obj->methods[7](obj, 0, 0);
    }
}
}
