/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 1 callee.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_19C3B8`
 * Address  : 0x0019C3B8 (disc)
 * Extent   : 0x0019C3B8 .. 0x0019C4E8 (304 bytes, 76 instructions)
 * Callee   : `sub_C0258`, at 0x000C0258 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00893F20 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
typedef struct Actor Actor;
typedef struct { char gap[60]; unsigned char (*query)(Actor *); } Table;
struct Actor { Table *table; };
extern int sub_C0258(Actor *,unsigned);

int sub_19C3B8(Actor *p,unsigned id)
{
    switch (id) {
    case 1:
    case 2:
    case 3: return 905;
    case 4: return 810;
    case 7:
    case 8: return 891;
    case 9: return 934;
    case 11: return 893;
    case 12: return 895;
    case 15: return 894;
    case 22: return p->table->query(p) ? 926 : 516;
    default: return sub_C0258(p,id);
    }
}
}
