/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 2 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1E1568`
 * Address  : 0x001E1568 (disc)
 * Extent   : 0x001E1568 .. 0x001E15EC (132 bytes, 33 instructions)
 * Callee   : `sub_1E0FA8`, at 0x001E0FA8 (disc)
 * Callee   : `sub_1E1298`, at 0x001E1298 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-exceptions -ffunction-sections
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
struct sub_1E1568_obj;

struct sub_1E1568_vt {
    char pad_0[0x48];
    void (*f_48)(struct sub_1E1568_obj *);
};

struct sub_1E1568_obj {
    struct sub_1E1568_vt *vt;
};

struct sub_1E1568_item {
    char pad_0[0x58];
};

struct sub_1E1568_s {
    char pad_0[0x8];
    struct sub_1E1568_item f_8[1];
};

extern int sub_1E0FA8(struct sub_1E1568_item *, int);
extern struct sub_1E1568_obj *sub_1E1298(struct sub_1E1568_item *);

void sub_1E1568(struct sub_1E1568_s *p0, int p1, int p2)
{
    struct sub_1E1568_item *item = &p0->f_8[p1];
    if ((unsigned char)sub_1E0FA8(item, p2)) {
        struct sub_1E1568_obj *obj = sub_1E1298(item);
        obj->vt->f_48(obj);
    }
}
}
