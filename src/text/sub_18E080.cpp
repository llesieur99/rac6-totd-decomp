/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 2 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_18E080`
 * Address  : 0x0018E080 (disc)
 * Extent   : 0x0018E080 .. 0x0018E144 (196 bytes, 49 instructions)
 * Callee   : `sub_13DE0`, at 0x00013DE0 (disc)
 * Callee   : `sub_BEE48`, at 0x000BEE48 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00893998 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
typedef struct Owner Owner;
typedef struct {
    char pad[88];
    int (*select)(Owner *, int);
} Methods;
struct Owner {
    Methods *table;
    char pad[0x64];
    char channel[1];
};
typedef struct {
    int id;
    int f_4, f_8, f_c, f_10;
    float f_14;
    int f_18, f_1c, f_20;
} Params;
typedef struct {
    char pad[16];
    int kind;
    Params *params;
    int f_18, f_1c;
} Request;

extern void sub_13DE0(void *, Request *, int);
extern bool sub_BEE48(Owner *, int, int);

static inline bool activate(Owner *o, int id)
{
    int action = o->table->select(o, id);
    return sub_BEE48(o, action, 1);
}

int sub_18E080(Owner *o)
{
    Request r;
    Params p;

    p.id = 11;
    p.f_4 = 0;
    p.f_8 = 0;
    p.f_c = 0;
    p.f_10 = 0;
    p.f_14 = 56.0f;
    p.f_18 = 0;
    p.f_1c = 0;
    p.f_20 = 0;
    r.kind = 5;
    r.params = &p;
    sub_13DE0(o->channel, &r, 761);
    return activate(o, 22);
}
}
