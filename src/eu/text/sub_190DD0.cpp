/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_190DD0`
 * Address  : 0x00190DD0 (disc)
 * Extent   : 0x00190DD0 .. 0x00190EA8 (216 bytes, 54 instructions)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_12580`, at 0x00012580 (disc)
 * Callee   : `sub_18F970`, at 0x0018F970 (disc)
 * Callee   : `sub_11D00`, at 0x00011D00 (disc)
 * Global   : `g_10675410`, at 0x10675410 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893A2C, 0x00893AC4, 0x00893ADC (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */

struct Request {
    void *entry;
    char pad4[96];
    int count;
    char pad68[16];
    short index;
    char pad7a[4];
    unsigned char enabled;
} __attribute__((aligned(16)));
extern "C" {
void sub_137E0(Request *, int);
void sub_11070(void *, Request *);
}


struct Vec { float x,y,z,w; } __attribute__((aligned(16)));
struct Node { char pad[48]; Vec position; };
struct Actor { char pad[20]; Node *entry; };
extern Vec g_10675410;
extern "C" {
void sub_12580(Node *,int);
void sub_18F970(Actor *) __attribute__((visibility("hidden")));
int sub_11D00(Node *,Vec,float,Vec,unsigned,unsigned,int,unsigned,bool,float,int);
}
extern "C"
void sub_190DD0(Actor *p)
{
    sub_12580(p->entry,-1);
    Request request;
    sub_137E0(&request,49);
    request.entry=p->entry;
    request.count=1;
    unsigned key;
    sub_11070(&key,&request);
    sub_18F970(p);
    Vec v=g_10675410;
    v.y=10.f;
    sub_11D00(p->entry,v,10.f,p->entry->position,0,17,-1,0,false,-1.f,0);
}
