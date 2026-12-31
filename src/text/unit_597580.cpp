/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Functions of one source file: a routine and the functions that call
 * it.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_597580`
 * Address  : 0x00597580
 * Extent   : 0x00597580 .. 0x00597634 (180 bytes, 45 instructions)
 * Symbol   : `sub_598570`
 * Address  : 0x00598570
 * Extent   : 0x00598570 .. 0x00598694 (292 bytes, 73 instructions)
 * Symbol   : `sub_598698`
 * Address  : 0x00598698
 * Extent   : 0x00598698 .. 0x005987BC (292 bytes, 73 instructions)
 * TOC      : 0x0089FF20 (disc)
 * Slots    : 0x008A7DEC, 0x008A7E08, 0x008A7E1C (disc)
 * Callee   : `sub_251C48`, at 0x00251C48 (disc)
 * Callee   : `sub_252808`, at 0x00252808 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -fno-exceptions
 *            -ffunction-sections -frename-registers
 *            -fno-strict-aliasing
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 764 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_597580` fills the projection matrix of an off-centre view.
 * * `sub_598570` and `sub_598698` set a camera from a field of view and call it.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (2 of its 3 functions differ).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (3 of its 3 functions differ).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The file.  It holds the functions that show they share it; the
 *   game's file held others too, whose calls to these do not show it.
 * * The names.  Each `sub_` name is an alias: it says the place on the
 *   US disc where the function lies.
 *
 * Reopening condition
 * -------------------
 * The source matches the European disc. The gate has to be run on the
 * US disc before the bodies are proven there.
 */

struct sub_597580_s0 {
    float near_0;
    float far_4;
    float range_8;
    float aspect_c;
    float angle_10;
    float angle_14;
    float tan_18;
    float tan_1c;
    unsigned char pad_20[0x110 - 0x20];
    float m[16];
};

extern "C" float sub_251C48(float, float);
extern "C" float sub_252808(float);

extern "C" void sub_597580(sub_597580_s0 *self, float n, float f, float l, float r,
                           float t, float b, float ox, float oy)
{
    float *m = self->m;
    float dx = (l - r) * ox;
    float dy = (t - b) * oy;
    l += dx;
    r += dx;
    t += dy;
    b += dy;
    m[0] = (n + n) / (r - l);
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[5] = (n + n) / (t - b);
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = (l + r) / (l - r);
    m[9] = (t + b) / (b - t);
    m[10] = f / (f - n);
    m[11] = 1.0f;
    m[12] = 0.0f;
    m[13] = 0.0f;
    m[14] = (n * f) / (n - f);
    m[15] = 0.0f;
}

extern "C" void sub_598570(sub_597580_s0 *self, float n, float f, float fov, float aspect, float ox, float oy)
{
    self->near_0 = n;
    self->far_4 = f;
    self->aspect_c = aspect;
    self->range_8 = f - n;
    float w = n * sub_252808(fov * 0.5f * 0.017453292f);
    float tx = w / n;
    float h = w / aspect;
    self->angle_10 = sub_251C48(tx, 1.0f) * 2.0f;
    float ty = h / n;
    float a = sub_251C48(ty, 1.0f);
    self->tan_18 = tx;
    self->tan_1c = ty;
    self->angle_14 = a * 2.0f;
    sub_597580(self, n, f, w, -w, h, -h, ox, oy);
}

extern "C" void sub_598698(sub_597580_s0 *self, float n, float f, float fov, float aspect, float ox, float oy)
{
    self->near_0 = n;
    self->far_4 = f;
    self->aspect_c = aspect;
    self->range_8 = f - n;
    float h = n * sub_252808(fov * 0.5f * 0.017453292f);
    float w = aspect * h;
    float ty = h / n;
    float tx = w / n;
    self->angle_10 = sub_251C48(tx, 1.0f) * 2.0f;
    float a = sub_251C48(ty, 1.0f);
    self->tan_18 = tx;
    self->tan_1c = ty;
    self->angle_14 = a * 2.0f;
    sub_597580(self, n, f, w, -w, h, -h, ox, oy);
}
