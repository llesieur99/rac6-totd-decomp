/*
 * Target   : EU (BCES00052)
 * Address  : 0x0014F9E8 (disc)
 * Extent   : 0x0014F9E8 .. 0x0014FA68 (128 bytes, 32 instructions)
 * Callee   : `sub_14F900`, at 0x0014F900 (disc)
 * Callee   : `sub_14F0E0`, at 0x0014F0E0 (disc)
 * Callee   : `sub_14F808`, at 0x0014F808 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 */
extern unsigned char sub_14F900(void *) __attribute__((visibility("hidden")));
extern unsigned char sub_14F0E0(void *) __attribute__((visibility("hidden")));
extern unsigned char sub_14F808(void *) __attribute__((visibility("hidden")));

int sub_14F9E8(void *p0)
{
    unsigned char r0 = sub_14F900(p0);
    if (r0 != 0) {
        return 1;
    } else {
        unsigned char r1 = sub_14F0E0(p0);
        if (r1 == 0) {
            unsigned char r2 = sub_14F808(p0);
            return (unsigned char)r2;
        } else {
            return 1;
        }
    }
}
