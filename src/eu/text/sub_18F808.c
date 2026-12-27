/*
 * Target   : EU (BCES00052)
 * Address  : 0x0018F808 (disc)
 * Extent   : 0x0018F808 .. 0x0018F898 (144 bytes, 36 instructions)
 * Callee   : `sub_134D0`, at 0x000134D0 (disc)
 * Callee   : `sub_BBD10`, at 0x000BBD10 (disc)
 * Global   : `g_101B9EE8`, at 0x101B9EE8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00893A40 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */

typedef struct { char pad[288]; char data[1936]; unsigned flags; } Object;
extern struct { char pad[3420]; float scale; char gap[36]; unsigned count; } g_101B9EE8;
extern float sub_134D0(int);
extern void sub_BBD10(void *,float,int);
void sub_18F808(Object *p)
{
    p->flags |= 4096;
    float v=sub_134D0(7);
    sub_BBD10(p->data,v*g_101B9EE8.scale,(int)(v*g_101B9EE8.count));
}
