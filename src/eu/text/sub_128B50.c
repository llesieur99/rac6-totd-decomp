/*
 * Target   : EU (BCES00052)
 * Address  : 0x00128B50 (disc)
 * Extent   : 0x00128B50 .. 0x00128C28 (216 bytes, 54 instructions)
 * Callee   : `sub_11190`, at 0x00011190 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */
struct Table { char pad[88]; int (*get)(void *,int); };
struct Owner { struct Table *table; };
extern unsigned char sub_11190(void *);
extern unsigned char sub_BEE18(void *,int,int);
struct State { char pad[16]; struct Owner *owner; char gap[20516]; int mode; };

static inline int call(struct State *s,int code)
{
    int id=s->owner->table->get(s->owner,code);
    return sub_BEE18(s->owner,id,1);
}
int sub_128B50(struct State *s)
{
    if(s->mode==7) {
        char *p=(char *)s->owner+600;
        if(p && sub_11190(p)) return call(s,8);
        return call(s,7);
    }
    return 0;
}
