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
 * Symbol   : `sub_190868`
 * Address  : 0x00190868
 * Extent   : 0x00190868 .. 0x00190A90 (552 bytes, 138 instructions)
 * Symbol   : `sub_190A90`
 * Address  : 0x00190A90
 * Extent   : 0x00190A90 .. 0x00190AC4 (52 bytes, 13 instructions)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Callee   : `sub_C1158`, at 0x000C1158 (disc)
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
 * of the European disc, 604 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_190868`.  It starts one effect or sound (message 0x83) into offset 0x644,
 *   then 3, 7 and 7 (message 0x11) into the arrays at 0x600, 0x60C and
 *   0x628.
 * * `sub_190A90`.  It calls `sub_C1158` and tail-calls `sub_190868`.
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
 * * The extent.  The last 4 bytes of `sub_190868` are a `nop` the
 *   compiler writes after its last return, inside the function's
 *   section.
 * * The helpers.  The split into helper functions is not proven: other
 *   arrangements give the same bytes.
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

struct sub_190868_msg {
    unsigned int f_0;
    char pad_4[0x60];
    unsigned int f_64;
    char pad_68[0x10];
    unsigned short f_78;
    char pad_7a[0x4];
    unsigned char f_7e;
    char pad_7f[0x1];
};

struct sub_190868_handle {
    unsigned char b[4];
    ~sub_190868_handle() {}
};

/* The head of the object: the word at 0x14 is all the message setup reads. */
struct sub_190868_owner {
    char pad_0[0x14];
    unsigned int f_14;
};

struct sub_190868_obj : sub_190868_owner {
    char pad_18[0x5E8];
    struct sub_190868_handle f_600[3];
    struct sub_190868_handle f_60c[7];
    struct sub_190868_handle f_628[7];
    struct sub_190868_handle f_644;
};

extern "C" {
extern void sub_137E0(struct sub_190868_msg *, int);
extern struct sub_190868_handle sub_11070(struct sub_190868_msg *);
extern void sub_C1158(struct sub_190868_obj *);
void sub_190868(struct sub_190868_obj *p0);
void sub_190A90(struct sub_190868_obj *p0);
}

static inline void sub_190868_init(struct sub_190868_msg *m,
                                   struct sub_190868_owner *p, int id)
{
    sub_137E0(m, id);
    m->f_7e = 1;
    m->f_0 = p->f_14;
    m->f_64 = 1;
}

static inline struct sub_190868_handle
sub_190868_start(struct sub_190868_owner *p, int id)
{
    struct sub_190868_msg m;

    sub_190868_init(&m, p, id);
    return sub_11070(&m);
}

static inline void sub_190868_fill(struct sub_190868_owner *p,
                                   struct sub_190868_handle *a, int n)
{
    for (int i = 0; i < n; i++)
        a[i] = sub_190868_start(p, 0x11);
}

extern "C" void sub_190868(struct sub_190868_obj *p0)
{
    struct sub_190868_msg msg;

    sub_137E0(&msg, 0x83);
    msg.f_78 = 0;
    msg.f_7e = 1;
    msg.f_0 = p0->f_14;
    msg.f_64 = 1;
    p0->f_644 = sub_11070(&msg);

    sub_190868_fill(p0, p0->f_600, 3);
    sub_190868_fill(p0, p0->f_60c, 7);
    sub_190868_fill(p0, p0->f_628, 7);
}

extern "C" void sub_190A90(struct sub_190868_obj *p0)
{
    sub_C1158(p0);
    sub_190868(p0);
}
