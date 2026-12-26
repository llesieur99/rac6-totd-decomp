/*
 * Target   : EU (BCES00052)
 * Address  : 0x0010D638 (disc)
 * Extent   : 0x0010D638 .. 0x0010D6D8 (160 bytes, 40 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */
typedef struct Unit Unit;
struct Unit { struct { char pad[136]; void (*call)(Unit *); } *vt; };
typedef struct { int pad; void *entry; char unused[8]; Unit *unit; int state; char gap[20]; float low,high; } Actor;
extern float sub_12B60(void *);

void sub_10D638(Actor *a)
{
    if (a->state==0) {
        float value=sub_12B60(a->entry);
        if (a->low<=value && a->high>=value)
            a->unit->vt->call(a->unit);
    }
}
