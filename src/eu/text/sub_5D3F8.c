/*
 * Target   : EU (BCES00052)
 * Address  : 0x0005D3F8 (disc)
 * Extent   : 0x0005D3F8 .. 0x0005D4D0 (216 bytes, 54 instructions)
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
 * Callee   : `sub_3ABD8`, at 0x0003ABD8 (disc)
 * Callee   : `sub_3C780`, at 0x0003C780 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A4C8, 0x0088A4CC, 0x0088A504, 0x0088A508, 0x0088A50C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
struct Data { char pad[12]; float value; };
struct S { char pad[16]; void *owner; char gap[12]; struct Data *data; };
extern unsigned g_106755B0;
extern unsigned char sub_3ABD8(void *);
extern unsigned char sub_3C780(void *,unsigned,int);

int sub_5D3F8(struct S *s,float x)
{
    if (x < 7.f) {
        s->data->value += 1.5f;
        unsigned r = g_106755B0 * 214013u + 2531011u;
        g_106755B0 = r >> 1;
        float value = (r >> 8) * 0x1p-24f;
        unsigned choice = value < .4f || sub_3ABD8(s->owner) ? 5 : 6;
        return sub_3C780(s->owner,choice,1);
    }
    return 0;
}
