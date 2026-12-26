/*
 * Target   : EU (BCES00052)
 * Address  : 0x00111CB8 (disc)
 * Extent   : 0x00111CB8 .. 0x00111E28 (368 bytes, 92 instructions)
 * Callee   : `sub_18ED88`, at 0x0018ED88 (disc)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00891648 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct { char gap[88]; int (*id)(void *, int); } Table;
extern unsigned char sub_BEE18(void *, int, int);
typedef struct { Table *table; char gap[596]; char handle[8], pad[862]; signed char mode; } Unit;
typedef struct { char gap[16]; Unit *unit; char pad[120]; float timer; signed char mode; } Action;
extern unsigned char sub_18ED88(Unit *);
extern unsigned char sub_11190(void *);

int sub_111CB8(Action *a)
{
    Unit *u = a->unit;
    if (sub_18ED88(u)) return sub_BEE18(a->unit, 1053, 1);
    if (a->timer <= 0.f) {
        void *h = a->unit->handle;
        if (h && sub_11190(h)) {
            u->mode = a->mode;
            switch (a->mode) {
            case 0: return sub_BEE18(a->unit, 1051, 1);
            case 1: {
                int id = a->unit->table->id(a->unit, 15);
                return sub_BEE18(a->unit, id, 1);
            }
            case 2: return sub_BEE18(a->unit, 1055, 1);
            }
        }
    }
    return 0;
}
