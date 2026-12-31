/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Functions of one source file: routines and the functions that call
 * them.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_261750`
 * Address  : 0x00261750
 * Extent   : 0x00261750 .. 0x00261DE8 (1688 bytes, 422 instructions)
 * Symbol   : `sub_261DE8`
 * Address  : 0x00261DE8
 * Extent   : 0x00261DE8 .. 0x00261DEC (4 bytes, 1 instruction)
 * Callee   : `sub_252858`, at 0x00252858 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor gives
 *            the functions
 * Slots    : 0x00898564, 0x00898570, 0x00898574, 0x00898578,
 *            0x0089857C, 0x00898580, 0x00898584, 0x00898588,
 *            0x0089858C, 0x00898590, 0x00898594, 0x00898598,
 *            0x0089859C, 0x008985A0, 0x008985A4, 0x008985A8,
 *            0x008985AC, 0x008985B0, 0x008985B4, 0x008985B8,
 *            0x008985BC, 0x008985C0, 0x008985C4, 0x008985C8,
 *            0x008985CC, 0x008985D0, 0x008985D4, 0x008985D8,
 *            0x008985DC, 0x008985E0, 0x008985E4, 0x008985E8,
 *            0x008985EC, 0x008985F0, 0x008985F4, 0x008985F8,
 *            0x008985FC (disc), the slots of the 37 TOC entries the
 *            file reads
 * Global   : `g_10060D5D`, at 0x10060D5D (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
 * Global   : `g_10060CE0`, at 0x10060CE0 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 1692 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_261750`.  Configures eight sub-widgets at offsets 0x6C..0x520
 *   (stride 0xAC) and animates field 0x5E0 based on `g_10060D5D`.
 * * `sub_261DE8`.  Tail-calls `sub_261750`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 2 functions differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (1 of its 2 functions differs).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The extent.  The last 4 bytes of `sub_261750` are a `nop` the
 *   compiler writes after its last return, inside the function's
 *   section.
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

struct GlobalTimer {
    char pad_0[0xA4];
    float dt;
};

struct WidgetItem {
    int pad_0;
    float x0;
    float y0;
    float x1;
    float y1;
    char pad_14[0x58];
    int uv_pad_0;
    float u0;
    float v0;
    float u1;
    float v1;
    short uv_flag;
    short col_flag;
    unsigned int color[4];
    char pad_94[0x18];
};

struct Widget {
    char pad_0[0x6C];
    WidgetItem w[8];
    signed char mode;
    char pad_5CD[3];
    float offset;
    char pad_5D4[8];
    unsigned int state;
    float anim;
};

extern "C" {
extern void sub_252858(void *, int);
extern signed char g_10060D5D;
extern GlobalTimer g_10731D00;
extern unsigned int g_10060CE0;
}

static inline void set_rect(WidgetItem *w, float x0, float y0, float x1, float y1)
{
    float *p = &w->x0;
    p[0] = x0;
    p[1] = y0;
    p[2] = x1;
    p[3] = y1;
    sub_252858(w, 1);
}

static inline void set_uv(WidgetItem *w, float u0, float v0, float u1, float v1)
{
    char *p = (char *)w + 0x6C;
    *(float *)(p + 0x04) = u0;
    *(float *)(p + 0x08) = v0;
    *(float *)(p + 0x0C) = u1;
    *(float *)(p + 0x10) = v1;
    *(short *)(p + 0x14) = 0;
}

static inline void set_color(WidgetItem *w, unsigned int c)
{
    char *p = (char *)w + 0x6C;
    *(short *)(p + 0x16) = 0;
    *(unsigned int *)(p + 0x24) = c;
    *(unsigned int *)(p + 0x20) = c;
    *(unsigned int *)(p + 0x1C) = c;
    *(unsigned int *)(p + 0x18) = c;
}

extern "C" void sub_261750(Widget *p0)
{
    if (p0->mode == g_10060D5D) {
        set_rect(&p0->w[1], 100.0f, 30.0f, p0->offset + 109.0f, 86.0f);
        set_rect(&p0->w[6], 101.0f, 30.0f, p0->offset + 99.0f, 34.0f);
        set_rect(&p0->w[7], 101.0f, 84.0f, p0->offset + 99.0f, 88.0f);
        set_uv(&p0->w[7], 0.0f, 1.0f, 1.0f, 0.0f);
        set_rect(&p0->w[0], 0.0f, 0.0f, 116.0f, 118.0f);
        set_rect(&p0->w[2], 15.0f, 43.0f, 25.0f, 63.0f);
        set_rect(&p0->w[3], p0->offset + 99.0f, 30.0f, p0->offset + 111.0f, 88.0f);
        set_rect(&p0->w[5], 120.0f, 58.0f, p0->offset + 98.0f, 60.0f);

        switch (p0->state) {
        case 0:
            p0->anim += g_10731D00.dt * 200.0f;
            if (p0->anim >= 10.0f) {
                unsigned int c = g_10060CE0;
                set_color(&p0->w[4], c);
                p0->state = 2;
                p0->anim = 10.0f;
            }
            break;
        case 1:
            p0->anim = 0.0f;
            break;
        case 2: {
            float step = g_10731D00.dt * 200.0f;
            p0->anim -= step;
            if (p0->anim <= 0.0f) {
                p0->anim = 0.0f;
                p0->state = 1;
            }
            break;
        }
        }

        float base = p0->anim + p0->offset;
        set_rect(&p0->w[4], base + 104.0f, 29.0f, base + 122.0f, 89.0f);
    } else {
        set_rect(&p0->w[1], p0->offset - 109.0f, 31.0f, -100.0f, 86.0f);
        set_uv(&p0->w[1], 1.0f, 0.0f, 0.0f, 1.0f);
        set_rect(&p0->w[6], p0->offset - 99.0f, 30.0f, -101.0f, 34.0f);
        set_uv(&p0->w[6], 1.0f, 0.0f, 0.0f, 1.0f);
        set_rect(&p0->w[7], p0->offset - 99.0f, 84.0f, -101.0f, 88.0f);
        set_uv(&p0->w[7], 1.0f, 0.0f, 1.0f, 0.0f);
        set_rect(&p0->w[0], -116.0f, 0.0f, 0.0f, 118.0f);
        set_uv(&p0->w[0], 1.0f, 0.0f, 0.0f, 1.0f);
        set_rect(&p0->w[2], -25.0f, 43.0f, -15.0f, 63.0f);
        set_uv(&p0->w[2], 1.0f, 0.0f, 0.0f, 1.0f);
        set_rect(&p0->w[3], p0->offset - 111.0f, 30.0f, p0->offset - 99.0f, 88.0f);
        set_uv(&p0->w[3], 1.0f, 0.0f, 0.0f, 1.0f);
        set_rect(&p0->w[4], p0->offset - 122.0f, 29.0f, p0->offset - 104.0f, 89.0f);
        set_uv(&p0->w[4], 1.0f, 0.0f, 0.0f, 1.0f);
        set_rect(&p0->w[5], p0->offset - 98.0f, 58.0f, -120.0f, 60.0f);
        set_uv(&p0->w[5], 1.0f, 0.0f, 0.0f, 1.0f);
    }
}

extern "C" void sub_261DE8(Widget *p0)
{
    sub_261750(p0);
}
