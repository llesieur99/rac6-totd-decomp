/*
 * Target   : EU (BCES00052)
 * Address  : 0x00067B90 (disc)
 * Extent   : 0x00067B90 .. 0x00067CD8 (328 bytes, 82 instructions)
 * Callee   : `sub_10350`, at 0x00010350 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
struct Part { char pad[121]; unsigned char flags; };
struct Info { char pad[104]; unsigned count; };
struct Owner {
    char pad[80]; unsigned short id; char pad82[2]; struct Info *info;
    char pad88[16]; unsigned flags; char pad108[20]; struct Part *first; char pad132[4]; struct Part *second;
    char pad140[140]; unsigned long long mask;
};
struct Object {
    char pad[20]; struct Owner *owner;
    char pad24[292]; unsigned result;
};
struct Request {
    struct Owner *owner; char pad[96]; int mode; char gap[16]; unsigned short id; char rest[6];
};
extern void sub_10350(struct Part *,struct Part *);
extern void sub_137E0(struct Request *,int);
extern void sub_11070(char *,struct Request *);

void sub_67B90(struct Object *p)
{
    char result[16];
    struct Request req;
    struct Owner *o = p->owner;
    o->mask &= ~(((1ULL<<o->info->count)-1)<<1);
    p->owner->mask &= ~1ULL;
    o = p->owner;
    if (o->id != 0xffff) {
        struct Part *a = o->first, *b = o->second;
        sub_10350(a,b);
        if (a) a->flags &= ~8;
        if (b) b->flags &= ~8;
    }
    p->owner->flags |= 2;
    sub_137E0(&req,16);
    req.id = p->result;
    req.owner = p->owner;
    req.mode = 1;
    sub_11070(result,&req);
}
