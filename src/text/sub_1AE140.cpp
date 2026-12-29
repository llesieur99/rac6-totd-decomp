/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 1 callee.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1AE140`
 * Address  : 0x001AE140 (disc)
 * Extent   : 0x001AE140 .. 0x001AE1BC (124 bytes, 31 instructions)
 * Callee   : `sub_11D00`, at 0x00011D00 (disc)
 * Global   : `g_10675410`, at 0x10675410 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x008944DC, 0x008944E0, 0x008944E4 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-rtti -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */
struct Vec { float x,y,z,w; } __attribute__((aligned(16)));
struct Model { char pad[104]; unsigned count; };
struct Node { char pad[48]; Vec position; char gap[20]; Model *model; };
struct Actor { char pad[20]; Node *entry; };
extern Vec g_10675410;
extern "C" int sub_11D00(Node *,Vec,float,Vec,unsigned,unsigned,int,unsigned,bool,float,int);
extern "C"
void sub_1AE140(Actor *p)
{
    Vec v = g_10675410;
    v.y = 10.0f;
    sub_11D00(p->entry,v,10.0f,p->entry->position,32,p->entry->model->count,-1,0,true,-1.0f,0);
}
