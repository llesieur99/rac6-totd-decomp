/*
 * Target   : EU (BCES00052)
 * Address  : 0x0005A9D8 (disc)
 * Extent   : 0x0005A9D8 .. 0x0005AA88 (176 bytes, 44 instructions)
 * Includes the final assembler alignment nop before sub_5AA88.
 * Callee   : `sub_12B60`, at 0x00012B60 (disc)
 * Callee   : `sub_5A208`, at 0x0005A208 (disc)
 * Callee   : `sub_5A7A8`, at 0x0005A7A8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088A400, 0x0088A408, 0x0088A40C (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
struct S { char pad[4]; void *p; char gap[108]; unsigned short active; };
extern float sub_12B60(void *);
extern __attribute__((visibility("hidden"))) void sub_5A7A8(struct S *), sub_5A208(struct S *);

void sub_5A9D8(struct S *s)
{
    float x = sub_12B60(s->p);
    if (x >= 25.f && x <= 40.f) {
        if (s->active && x >= 30.75f) {
            s->active = 0;
            sub_5A7A8(s);
        }
        sub_5A208(s);
    }
}
