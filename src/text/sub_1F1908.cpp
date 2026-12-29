/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine with 3 callees.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_1F1908`
 * Address  : 0x001F1908 (disc)
 * Extent   : 0x001F1908 .. 0x001F19F8 (240 bytes, 60 instructions)
 * Callee   : `sub_10420`, at 0x00010420 (disc)
 * Callee   : `sub_13180`, at 0x00013180 (disc)
 * Callee   : `sub_134C0`, at 0x000134C0 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x00895890 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers -ffunction-sections -fno-exceptions
 *
 * The body was matched on the European disc, BCES00052 v01.00.  The
 * addresses here are the US disc's, translated from that build; the
 * gate has not been run on the US disc.  The names, the types and the
 * layouts are inferences.
 */

extern "C" {
extern unsigned int sub_134C0(char *);
extern int sub_10420(unsigned int);
extern unsigned char sub_13180(char *, int, float);

int sub_1F1908(char *p0)
{
    int type = sub_10420(sub_134C0(p0));
    switch (type) {
    case 3:
        if (sub_13180(p0 + 0x2C, 4, -1.0f)) {
            char *v0 = *(char *const *)p0;
            char *v1 = *(char *const *)(v0 + 0x7C);
            return ((unsigned char (*)(char *, int))v1)(p0, 99);
        }
        return 0;
    case 26:
        if (sub_13180(p0 + 0x2C, 4, -1.0f)) {
            char *v0 = *(char *const *)p0;
            char *v1 = *(char *const *)(v0 + 0x7C);
            return ((unsigned char (*)(char *, int))v1)(p0, 99);
        }
        return 0;
    default:
        return 0;
    }
}
}
