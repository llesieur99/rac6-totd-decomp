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
 * Symbol   : `sub_2FCCB8`
 * Address  : 0x002FCCB8
 * Extent   : 0x002FCCB8 .. 0x002FCE28 (368 bytes, 92 instructions)
 * Symbol   : `sub_2FCE28`
 * Address  : 0x002FCE28
 * Extent   : 0x002FCE28 .. 0x002FCE74 (76 bytes, 19 instructions)
 * Callee   : `sub_24F6C8`, at 0x0024F6C8 (disc)
 * Callee   : `sub_250D48`, at 0x00250D48 (disc)
 * Callee   : `sub_252DC8`, at 0x00252DC8 (disc)
 * Callee   : `sub_250918`, at 0x00250918 (disc)
 * Callee   : `sub_24F988`, at 0x0024F988 (disc)
 * Callee   : `sub_24F1B8`, at 0x0024F1B8 (disc)
 * Callee   : `sub_51F9E0`, at 0x0051F9E0 (disc)
 * Callee   : `sub_252E88`, at 0x00252E88 (disc)
 * TOC      : 0x0089FF20 (disc)
 * Slot     : 0x0089FDCC (disc)
 * Global   : `g_100292B4`, at 0x100292B4 (disc)
 * Global   : `g_10731DA0`, at 0x10731DA0 (disc)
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
 * of the European disc, 444 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_2FCCB8`. Unless the object at 0xc8 is absent or in one state,
 *   turns the angle at 0x680 and places up to 3 parts of that object at the
 *   vectors from 0x690, raised by a step of the frame time.
 * * `sub_2FCE28`. Calls the routine and two more.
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

struct sub_2FCCB8_vec {
    float x;
    float y;
    float z;
    float w;
} __attribute__((aligned(16)));

struct sub_2FCCB8_part {
    char pad_0[0x30];
    float x;
    float y;
    float z;
};

struct sub_2FCCB8_model {
    char pad_0[0x1a5];
    unsigned char f_1a5;
};

struct sub_2FCCB8_moby {
    char pad_0[0xc8];
    char *f_c8;
};

struct sub_2FCCB8_obj {
    char pad_0[0x14];
    struct sub_2FCCB8_moby *f_14;
    char pad_18[0x668];
    float f_680;
    char pad_684[0xc];
    struct sub_2FCCB8_vec f_690[3];
    char f_6c0[0x10];
};

extern "C" {
int sub_24F6C8(char *);
float sub_250D48(char *, float, float);
float sub_252DC8(float);
float sub_250918(void);
struct sub_2FCCB8_model *sub_24F988(char *);
struct sub_2FCCB8_part *sub_24F1B8(struct sub_2FCCB8_model *, unsigned int);
void sub_51F9E0(struct sub_2FCCB8_moby *);
void sub_252E88(char *);
extern int g_100292B4;
extern char g_10731DA0[];
void sub_2FCCB8(struct sub_2FCCB8_obj *p0);
void sub_2FCE28(struct sub_2FCCB8_obj *p0);
}

static inline int sub_2FCCB8_min(int a, int b)
{
    int d = b - a;
    return a + (d & (d >> 31));
}

static inline int sub_2FCCB8_on(char *h)
{
    if (h == 0)
        return 0;
    return sub_24F6C8(h) != g_100292B4;
}

extern "C" void sub_2FCCB8(struct sub_2FCCB8_obj *p0)
{
    char *h = p0->f_14->f_c8;

    if (!sub_2FCCB8_on(h))
        return;
    {
        float a = p0->f_680;
        p0->f_680 = sub_252DC8(a + sub_250D48(g_10731DA0, 2.7f, 1.0f));
        float t = sub_250918();
        struct sub_2FCCB8_model *m = sub_24F988(p0->f_14->f_c8);
        int n = sub_2FCCB8_min(m->f_1a5, 3);
        if (n != 0) {
            float s = t * 0.1f;
            float ox = s * 0.0f;
            for (unsigned int i = 0; i != n; i++) {
                struct sub_2FCCB8_part *part = sub_24F1B8(m, i);
                struct sub_2FCCB8_vec *v = &p0->f_690[i];
                float x = ox + v->x;
                float y = s + v->y;
                float z = ox + v->z;
                part->x = x;
                part->y = y;
                part->z = z;
            }
        }
    }
}

extern "C" void sub_2FCE28(struct sub_2FCCB8_obj *p0)
{
    sub_2FCCB8(p0);
    sub_51F9E0(p0->f_14);
    sub_252E88(p0->f_6c0);
}
