/*
 * Target   : EU (BCES00052)
 * Address  : 0x00139EE0 (disc)
 * Extent   : 0x00139EE0 .. 0x00139F30 (80 bytes, 20 instructions)
 * Callee   : `sub_139CF0`, at 0x00139CF0 (disc)
 * Callee   : `sub_E0F48`, at 0x000E0F48 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 */

extern unsigned char sub_139CF0(void *) __attribute__((visibility("hidden")));
extern unsigned char sub_E0F48(void *);

int sub_139EE0(void *p0)
{
    unsigned char r0 = sub_139CF0(p0);
    if (r0 == 0) {
        unsigned char r1 = sub_E0F48(p0);
        return (unsigned char)r1;
    } else {
        return 1;
    }
}
