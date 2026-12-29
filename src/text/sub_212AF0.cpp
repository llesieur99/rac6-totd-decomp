/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 6 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_212AF0`
 * Address  : 0x00212AF0 (disc)
 * Extent   : 0x00212AF0 .. 0x00212C14 (292 bytes, 73 instructions)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00896888, 0x0089688C, 0x008968F4 (disc)
 * Callee   : `sub_12B90`, at 0x00012B90 (disc)
 * Callee   : `sub_13060`, at 0x00013060 (disc)
 * Callee   : `sub_104F0`, at 0x000104F0 (disc)
 * Callee   : `sub_13830`, at 0x00013830 (disc)
 * Callee   : `sub_14010`, at 0x00014010 (disc)
 * Callee   : `sub_121F0`, at 0x000121F0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * With strict aliasing enabled the first difference is at +0x10.
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
typedef struct { char pad[64]; char *base; } Table;
typedef struct { char pad[84]; Table *table; char gap[60]; void *manager; } Node;
typedef struct { char pad[4]; Node *node; char gap[364]; unsigned second, pair; } Action;
extern unsigned sub_12B90(Node *,char *,float,float);
extern unsigned sub_13060(void *,unsigned,unsigned,unsigned);
extern void *sub_104F0(void *,unsigned);
extern void sub_13830(void *,unsigned);
extern unsigned sub_14010(void *,unsigned,unsigned);
extern void sub_121F0(void *,float);
void sub_212AF0(Action *s)
{
    Node *node=s->node;
    void *manager=node->manager;
    unsigned first=sub_12B90(node,node->table->base+3072,0,1);
    node=s->node;
    s->second=sub_12B90(node,node->table->base+4192,0,1);
    s->pair=sub_13060(manager,first,s->second,1);
    sub_13830(sub_104F0(manager,s->pair),0);
    unsigned id=sub_14010(manager,s->pair,14);
    sub_121F0(sub_104F0(manager,id),.2f);
}
}
