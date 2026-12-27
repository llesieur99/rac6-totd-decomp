/*
 * Target   : EU (BCES00052)
 * Address  : 0x0016E7D8 (disc)
 * Extent   : 0x0016E7D8 .. 0x0016E868 (144 bytes, 36 instructions)
 * Callee   : `sub_16E3B8`, at 0x0016E3B8 (disc)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892DB0, 0x00892DB4, 0x00892DC8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct { char bytes[32]; } Entry;
typedef struct { char pad[64]; Entry *entries; } Table;
typedef struct { char pad[84]; Table *table; } Node;
typedef struct { char pad[20]; Node *node; } Owner;
typedef struct { char pad[16]; Owner *owner; char gap[188]; unsigned current; } Action;
extern int sub_16E3B8(Action *, unsigned) __attribute__((visibility("hidden")));
extern void sub_11230(Node *, Entry *, float, float, float);
void sub_16E7D8(Action *s)
{
    unsigned id=sub_16E3B8(s,s->current);
    if (id!=s->current) {
        Owner *owner=s->owner;
        if(id!=-1) {
            Node *node=owner->node;
            sub_11230(node, &node->table->entries[id], 0, 1, .5f);
        }
        s->current=id;
    }
}
