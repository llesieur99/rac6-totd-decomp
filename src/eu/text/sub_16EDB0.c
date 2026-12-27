/*
 * Target   : EU (BCES00052)
 * Address  : 0x0016EDB0 (disc)
 * Extent   : 0x0016EDB0 .. 0x0016EE68 (184 bytes, 46 instructions)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Callee   : `sub_16E7D8`, at 0x0016E7D8 (disc)
 * Callee   : `sub_C2730`, at 0x000C2730 (disc)
 * Callee   : `sub_D0480`, at 0x000D0480 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00892DC0, 0x00892DCC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
typedef struct { char pad[16]; void *owner; char gap[12]; char motion[128]; int phase; char rest[50]; unsigned short mode; } Action;
extern struct { char pad[208]; unsigned frame; } g_10731D00;
extern void sub_16E7D8(Action *) __attribute__((visibility("hidden")));
extern void sub_C2730(void *,float);
extern void sub_D0480(void *);
void sub_16EDB0(Action *s)
{
    switch(s->phase) {
    case 4:
        if(!s->mode) sub_D0480(s->motion);
        else if(g_10731D00.frame%6==0) sub_16E7D8(s);
        break;
    case 3:
        if(!s->mode) sub_C2730(s->owner,-1);
        else if(g_10731D00.frame%6==0) sub_16E7D8(s);
        break;
    }
}
