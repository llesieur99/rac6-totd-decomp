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
 * Symbol   : `sub_31C240`
 * Address  : 0x0031C240
 * Extent   : 0x0031C240 .. 0x0031C6A8 (1128 bytes, 282 instructions)
 * Symbol   : `sub_31DB08`
 * Address  : 0x0031DB08
 * Extent   : 0x0031DB08 .. 0x0031DB90 (136 bytes, 34 instructions)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_252B28`, at 0x00252B28 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_252F58`, at 0x00252F58 (disc)
 * Callee   : `sub_3ABE18`, at 0x003ABE18 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor gives
 *            the functions
 * Slots    : 0x008A08A0, 0x008A08A8, 0x008A08FC, 0x008A0904,
 *            0x008A0920, 0x008A0924, 0x008A0928, 0x008A092C,
 *            0x008A0930, 0x008A0934, 0x008A0938 (disc), the TOC entries
 *            the file reads
 * Global   : `g_106755B0`, at 0x106755B0 (disc)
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
 * of the European disc, 1264 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_31C240`.  Picks 8 to 11 random directions, each with a random
 *   horizontal offset, and spawns an effect via `sub_3ABE18`.
 * * `sub_31DB08`.  Initializes a request, calls `sub_24F0E8`, `sub_31C240`, and
 *   `sub_252F58`.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 2 functions differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (2 of its 2 functions differ).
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

struct Vec4A {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct Handle {
    unsigned int f_0[4];
};

struct ObjData {
    char pad_0[0x10];
    Vec4A f_10;
    char pad_20[0x10];
    Vec4A f_30;
};

struct Obj {
    char pad_0[0x14];
    ObjData *f_14;
    char pad_18[0x378];
    Vec4A f_390;
};

struct Req {
    unsigned int f_0;
    char pad_4[0x60];
    unsigned int f_64;
    char pad_68[0x10];
    unsigned short f_78;
    char pad_7a[0x6];
} __attribute__((aligned(16)));

extern "C" {
extern unsigned int g_106755B0;
extern void sub_24F0E8(Handle *, Req *);
extern void sub_252B28(float *, float *, float);
extern void sub_252E28(Req *, int);
extern void sub_252F58(Obj *);
extern void sub_3ABE18(Vec4A, Vec4A, float, float);
void sub_31C240(Obj *p0);
void sub_31DB08(Obj *p0);
}

static inline unsigned int rand_next()
{
    g_106755B0 = (g_106755B0 * 214013u + 2531011u) >> 1;
    return g_106755B0;
}

static inline float rand_01()
{
    return (float)((rand_next() >> 7) & 0xFFFFFFu) * (1.0f / 16777216.0f);
}

static inline float rand_range(float lo, float hi)
{
    return rand_01() * (hi - lo) + lo;
}

static inline Vec4A add(Vec4A a, const Vec4A &b)
{
    Vec4A r;
    r.x = b.x + a.x;
    r.y = b.y + a.y;
    r.z = b.z + a.z;
    r.w = b.w + a.w;
    return r;
}

static inline Vec4A direction(float az, float el, float len)
{
    float s1, c1;
    sub_252B28(&s1, &c1, az);
    float s2, c2;
    sub_252B28(&s2, &c2, el);
    Vec4A v = { (c2 * s1) * len, s2 * len, (c2 * c1) * len, 0.0f };
    return v;
}

static inline Vec4A ring(float ang, float r)
{
    float s, c;
    sub_252B28(&s, &c, ang);
    Vec4A v = { r * s, 0.0f, r * c, 0.0f };
    return v;
}

extern "C" void sub_31C240(Obj *p0)
{
    int count = (int)(rand_next() & 3) + 8;
    while (count != 0) {
        float speed = rand_range(0.1f, 0.9f);
        float az = (float)((int)(rand_next() & 0xFFFu) - 2048) * 3.14159274f * (1.0f / 2048.0f);
        float el = rand_01() * 3.14159274f - 1.57079637f;

        Vec4A v = direction(az, el, speed);
        float r = rand_01() + 0.4f;
        float ang = (float)((int)(rand_next() & 0xFFFu) - 2048) * 3.14159274f * (1.0f / 2048.0f);
        Vec4A o = ring(ang, r);

        float ox = o.x + v.x;
        float oy = v.y + o.y;
        float oz = o.z + v.z;

        ObjData *d = p0->f_14;
        Vec4A pos = add(d->f_10, d->f_30);

        Vec4A a, b;
        a.x = ox + pos.x;
        a.y = oy + pos.y;
        a.z = oz + pos.z;
        a.w = pos.w + 0.0f;

        Vec4A &base = p0->f_390;
        b.x = ox + base.x;
        b.y = oy + base.y;
        b.z = oz + base.z;
        b.w = base.w + 0.0f;

        sub_3ABE18(a, b, 5.0f, 1.0f);
        count--;
    }
}

extern "C" void sub_31DB08(Obj *p0)
{
    Handle l0;
    Req l1;
    sub_252E28(&l1, 0x28);
    l1.f_0 = (unsigned int)(unsigned long)p0->f_14;
    l1.f_64 = 1;
    sub_24F0E8(&l0, &l1);
    sub_31C240(p0);
    sub_252F58(p0);
}
