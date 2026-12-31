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
 * Symbol   : `sub_2F2190`
 * Address  : 0x002F2190
 * Extent   : 0x002F2190 .. 0x002F21CC (60 bytes, 15 instructions)
 * Symbol   : `sub_2F2210`
 * Address  : 0x002F2210
 * Extent   : 0x002F2210 .. 0x002F224C (60 bytes, 15 instructions)
 * Symbol   : `sub_2F2250`
 * Address  : 0x002F2250
 * Extent   : 0x002F2250 .. 0x002F2350 (256 bytes, 64 instructions)
 * Symbol   : `sub_2F2350`
 * Address  : 0x002F2350
 * Extent   : 0x002F2350 .. 0x002F24A0 (336 bytes, 84 instructions)
 * Symbol   : `sub_2F25C0`
 * Address  : 0x002F25C0
 * Extent   : 0x002F25C0 .. 0x002F25C4 (4 bytes, 1 instruction)
 * Callee   : `sub_24F5A8`, at 0x0024F5A8 (disc)
 * Callee   : `sub_24FA48`, at 0x0024FA48 (disc)
 * Callee   : `sub_251538`, at 0x00251538 (disc)
 * Callee   : `sub_252218`, at 0x00252218 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x0089FB28 (disc)
 * Global   : `g_10731D00`, at 0x10731D00 (disc)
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
 * of the European disc, 716 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_2F2190`, `sub_2F2210`. Set and clear a bit of the mask at 0x118
 *   of the object at 0x14, the bit's number read from a table.
 * * `sub_2F2250`. Returns the first found object closer than `f0`.
 * * `sub_2F2350`. Looks for that object and, when one is found, asks it
 *   for its data, sets the fields of its own state and swaps the two bits.
 * * `sub_2F25C0`. Calls the routine.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-fno-strict-aliasing` is the file's: without it the
 *   file fails (1 of its 5 functions differs).
 * * The flag.  `-frename-registers` is the file's: without it the file
 *   fails (4 of its 5 functions differ).
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The stubs.  `sub_24F5A8`, `sub_24FA48`, `sub_251538` and
 *   `sub_252218` are TOC-adjusting stubs the linker put between the
 *   functions, not functions of the game: the link step writes the TOC
 *   restore after each call, as the disc has it (docs/ABI.md).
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

struct sub_2F2350_vec4 {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_2F2350_class {
    char pad_0[0x6c];
    unsigned int f_6c;
};

struct sub_2F2350_moby {
    char pad_0[0x30];
    struct sub_2F2350_vec4 pos;
    char pad_40[0x14];
    struct sub_2F2350_class *f_54;
    char pad_58[0xc0];
    unsigned long long f_118;
};

struct sub_2F2350_info {
    char pad_0[0x8];
    float f_8;
};

struct sub_2F2350_hit {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual struct sub_2F2350_info *info(int);
    char pad_4[0x10];
    struct sub_2F2350_moby *f_14;
};

struct sub_2F2350_state {
    unsigned int f_0;
    float f_4;
    unsigned char f_8;
};

struct sub_2F2350_obj {
    char pad_0[0x14];
    struct sub_2F2350_moby *f_14;
    char pad_18[0xc];
    struct sub_2F2350_state f_24;
    struct sub_2F2350_moby *f_30;
    char pad_34[0xc];
    struct sub_2F2350_vec4 f_40;
    struct sub_2F2350_vec4 f_50;
    char pad_60[0x10];
    float f_70;
    char pad_74[0x4];
    float f_78;
    float f_7c;
    char pad_80[0x4];
    float f_84;
    char pad_88[0x2f];
    unsigned char f_b7;
    unsigned char f_b8;
};

struct sub_2F2350_tune {
    char pad_0[0xb4];
    float f_b4;
};

extern "C" {
int sub_24F5A8(void *);
int sub_24FA48(void *);
unsigned char sub_251538(void *);
struct sub_2F2350_hit *sub_252218(void *);
extern struct sub_2F2350_tune g_10731D00;
void sub_2F2190(struct sub_2F2350_obj *p0, int p1);
void sub_2F2210(struct sub_2F2350_obj *p0, int p1);
struct sub_2F2350_hit *sub_2F2250(struct sub_2F2350_obj *p0, float f0);
int sub_2F2350(struct sub_2F2350_obj *p0);
int sub_2F25C0(struct sub_2F2350_obj *p0);
}

extern "C" void sub_2F2190(struct sub_2F2350_obj *p0, int p1)
{
    if (p0->f_b8 != 0) {
        struct sub_2F2350_moby *v0 = p0->f_14;
        struct sub_2F2350_class *v1 = v0->f_54;
        v0->f_118 =
            (v0->f_118
                    | ((unsigned long long)1
                            << *(const unsigned char *)((p1 + v1->f_6c))));
    }
}

extern "C" void sub_2F2210(struct sub_2F2350_obj *p0, int p1)
{
    if (p0->f_b8 != 0) {
        struct sub_2F2350_moby *v0 = p0->f_14;
        struct sub_2F2350_class *v1 = v0->f_54;
        v0->f_118 =
            (v0->f_118
                    & (~((unsigned long long)1
                            << *(const unsigned char *)((p1 + v1->f_6c)))));
    }
}

extern "C" struct sub_2F2350_hit *sub_2F2250(struct sub_2F2350_obj *p0, float f0)
{
    char l0[16];
    int r3;
    int r0 = sub_24FA48(l0);
    while (sub_251538(l0) != 0) {
        struct sub_2F2350_hit *r2 = sub_252218(l0);
        const float *q0 = &p0->f_14->pos.x;
        struct sub_2F2350_vec4 s0 = r2->f_14->pos;
        if (!((((s0.z - q0[2]) * (s0.z - q0[2]))
                + (((s0.x - q0[0]) * (s0.x - q0[0]))
                + ((s0.y - q0[1]) * (s0.y - q0[1])))) < (f0 * f0))) {
            r3 = sub_24F5A8(l0);
        } else {
            return r2;
        }
    }
    return 0;
}

static inline void sub_2F2350_start(struct sub_2F2350_state *s, unsigned int n)
{
    s->f_0 = n;
    s->f_8 = 1;
    s->f_4 = g_10731D00.f_b4;
}

extern "C" int sub_2F2350(struct sub_2F2350_obj *p0)
{
    struct sub_2F2350_hit *hit = sub_2F2250(p0, p0->f_70);
    if (hit == 0)
        return 0;

    struct sub_2F2350_info *info = hit->info(0x6c);
    float r;
    if (info != 0)
        r = info->f_8 / 5.0f;
    else
        r = 2.0f;
    p0->f_84 = r;

    if (p0->f_b7 != 0) {
        p0->f_30 = hit->f_14;
        sub_2F2350_start(&p0->f_24, 6);
    } else {
        p0->f_50 = hit->f_14->pos;
        p0->f_7c = p0->f_78;
        p0->f_40 = p0->f_14->pos;
        sub_2F2350_start(&p0->f_24, 4);
    }
    sub_2F2210(p0, 0);
    sub_2F2190(p0, 1);
    return 1;
}

extern "C" int sub_2F25C0(struct sub_2F2350_obj *p0)
{
    return sub_2F2350(p0);
}
