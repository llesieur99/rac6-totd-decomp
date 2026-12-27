/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_191B90`
 * Address  : 0x00191B90 (disc)
 * Extent   : 0x00191B90 .. 0x00191C80 (240 bytes, 60 instructions)
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_1916B8`, at 0x001916B8 (disc)
 * Callee   : `sub_18ED88`, at 0x0018ED88 (disc)
 * Callee   : `sub_BEE18`, at 0x000BEE18 (disc)
 * Global   : `g_10060828`, at 0x10060828 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893A24, 0x00893AF4 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *            -fno-rtti -fno-exceptions -ffunction-sections
 */

struct Actor { char pad[20]; void *entry; char gap[2248]; signed char index; };
extern const float g_10060828[];
extern "C" {
float sub_12B60(void *);
void sub_1916B8(Actor *,int) __attribute__((visibility("hidden")));
unsigned char sub_18ED88(Actor *) __attribute__((visibility("hidden")));
unsigned char sub_BEE18(Actor *,int,int);
}
extern "C"
void sub_191B90(Actor *p)
{
    float time=sub_12B60(p->entry);
    if (time<1.f) p->index=0;
    else if (p->index<4 && g_10060828[p->index]<time) {
        sub_1916B8(p,p->index&1);
        ++p->index;
        if (sub_18ED88(p)) sub_BEE18(p,1053,1);
    }
}
