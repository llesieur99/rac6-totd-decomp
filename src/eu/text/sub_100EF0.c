/*
 * Target   : EU (BCES00052)
 * Address  : 0x00100EF0 (disc)
 * Extent   : 0x00100EF0 .. 0x00100F80 (144 bytes, 36 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */
typedef struct Unit Unit;
struct Unit { struct { char pad[136]; void (*call)(Unit *); } *vt; };
typedef struct { int pad; void *entry; char unused[8]; Unit *unit; int state; char gap[20]; float low,high; } Actor;
extern float sub_12B60(void *);

void sub_100EF0(Actor *a)
{
    if (a->state==1) {
        float value=sub_12B60(a->entry);
        if (a->low<=value && a->high>=value)
            a->unit->vt->call(a->unit);
    }
}
