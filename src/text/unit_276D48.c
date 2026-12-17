/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * An indexed record lookup and its local callers. The callers pass
 * a handle by address. Reads at 0x40 and 0x48 and a store at 0x60
 * constrain the common view of the result. See docs/LIFTING.md for
 * cross-caller evidence and the compiler controls.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_276D48`
 * Address  : 0x00276D48
 * Extent   : 0x00276D48 .. 0x00276D9C (84 bytes, 21 instructions)
 * Symbol   : `sub_277948`
 * Address  : 0x00277948
 * Extent   : 0x00277948 .. 0x00277988 (64 bytes, 16 instructions)
 * Symbol   : `sub_278150`
 * Address  : 0x00278150
 * Extent   : 0x00278150 .. 0x00278194 (68 bytes, 17 instructions)
 * Symbol   : `sub_278198`
 * Address  : 0x00278198
 * Extent   : 0x00278198 .. 0x002781DC (68 bytes, 17 instructions)
 * Symbol   : `sub_278878`
 * Address  : 0x00278878
 * Extent   : 0x00278878 .. 0x002788B4 (60 bytes, 15 instructions)
 * Symbol   : `sub_279118`
 * Address  : 0x00279118
 * Extent   : 0x00279118 .. 0x00279158 (64 bytes, 16 instructions)
 * Symbol   : `sub_279158`
 * Address  : 0x00279158
 * Extent   : 0x00279158 .. 0x002791A4 (76 bytes, 19 instructions)
 * Symbol   : `sub_279500`
 * Address  : 0x00279500
 * Extent   : 0x00279500 .. 0x00279578 (120 bytes, 30 instructions)
 * Symbol   : `sub_27E3D0`
 * Address  : 0x0027E3D0
 * Extent   : 0x0027E3D0 .. 0x0027E46C (156 bytes, 39 instructions)
 * Symbol   : `sub_27FF50`
 * Address  : 0x0027FF50
 * Extent   : 0x0027FF50 .. 0x0027FF9C (76 bytes, 19 instructions)
 * Symbol   : `sub_27FFA0`
 * Address  : 0x0027FFA0
 * Extent   : 0x0027FFA0 .. 0x0027FFEC (76 bytes, 19 instructions)
 * Symbol   : `sub_280050`
 * Address  : 0x00280050
 * Extent   : 0x00280050 .. 0x00280094 (68 bytes, 17 instructions)
 * Symbol   : `sub_280098`
 * Address  : 0x00280098
 * Extent   : 0x00280098 .. 0x002800D8 (64 bytes, 16 instructions)
 * Symbol   : `sub_2803C0`
 * Address  : 0x002803C0
 * Extent   : 0x002803C0 .. 0x00280404 (68 bytes, 17 instructions)
 * Symbol   : `sub_280408`
 * Address  : 0x00280408
 * Extent   : 0x00280408 .. 0x00280448 (64 bytes, 16 instructions)
 * Symbol   : `sub_280448`
 * Address  : 0x00280448
 * Extent   : 0x00280448 .. 0x00280498 (80 bytes, 20 instructions)
 * Symbol   : `sub_280498`
 * Address  : 0x00280498
 * Extent   : 0x00280498 .. 0x002804E8 (80 bytes, 20 instructions)
 * Symbol   : `sub_2808B8`
 * Address  : 0x002808B8
 * Extent   : 0x002808B8 .. 0x002808F8 (64 bytes, 16 instructions)
 * Symbol   : `sub_280A60`
 * Address  : 0x00280A60
 * Extent   : 0x00280A60 .. 0x00280AA0 (64 bytes, 16 instructions)
 * Symbol   : `sub_280AA0`
 * Address  : 0x00280AA0
 * Extent   : 0x00280AA0 .. 0x00280AE0 (64 bytes, 16 instructions)
 * Symbol   : `sub_280E30`
 * Address  : 0x00280E30
 * Extent   : 0x00280E30 .. 0x00280E88 (88 bytes, 22 instructions)
 * Symbol   : `sub_280F18`
 * Address  : 0x00280F18
 * Extent   : 0x00280F18 .. 0x00280F5C (68 bytes, 17 instructions)
 * Symbol   : `sub_2812F8`
 * Address  : 0x002812F8
 * Extent   : 0x002812F8 .. 0x00281340 (72 bytes, 18 instructions)
 * Symbol   : `sub_281340`
 * Address  : 0x00281340
 * Extent   : 0x00281340 .. 0x00281418 (216 bytes, 54 instructions)
 * Symbol   : `sub_277130`
 * Address  : 0x00277130
 * Extent   : 0x00277130 .. 0x00277168 (56 bytes)
 * Symbol   : `sub_277DA0`
 * Address  : 0x00277DA0
 * Extent   : 0x00277DA0 .. 0x00277E28 (136 bytes)
 * Symbol   : `sub_277E28`
 * Address  : 0x00277E28
 * Extent   : 0x00277E28 .. 0x00277EB0 (136 bytes)
 * Symbol   : `sub_2791A8`
 * Address  : 0x002791A8
 * Extent   : 0x002791A8 .. 0x00279220 (120 bytes)
 * Symbol   : `sub_279310`
 * Address  : 0x00279310
 * Extent   : 0x00279310 .. 0x002793C8 (184 bytes)
 * Symbol   : `sub_279678`
 * Address  : 0x00279678
 * Extent   : 0x00279678 .. 0x00279700 (136 bytes)
 * Symbol   : `sub_279700`
 * Address  : 0x00279700
 * Extent   : 0x00279700 .. 0x00279798 (152 bytes)
 * Symbol   : `sub_27AFD0`
 * Address  : 0x0027AFD0
 * Extent   : 0x0027AFD0 .. 0x0027B010 (64 bytes)
 * Symbol   : `sub_27B010`
 * Address  : 0x0027B010
 * Extent   : 0x0027B010 .. 0x0027B050 (64 bytes)
 * Symbol   : `sub_27B050`
 * Address  : 0x0027B050
 * Extent   : 0x0027B050 .. 0x0027B090 (64 bytes)
 * Symbol   : `sub_27F9C0`
 * Address  : 0x0027F9C0
 * Extent   : 0x0027F9C0 .. 0x0027FA40 (128 bytes)
 * Symbol   : `sub_27FA40`
 * Address  : 0x0027FA40
 * Extent   : 0x0027FA40 .. 0x0027FAD0 (144 bytes)
 * Symbol   : `sub_281A58`
 * Address  : 0x00281A58
 * Extent   : 0x00281A58 .. 0x00281B08 (176 bytes)
 * Symbol   : `sub_28F258`
 * Address  : 0x0028F258
 * Extent   : 0x0028F258 .. 0x0028F2E8 (144 bytes)
 * Symbol   : `sub_28F2E8`
 * Address  : 0x0028F2E8
 * Extent   : 0x0028F2E8 .. 0x0028F378 (144 bytes)
 * Callee   : `sub_24F098`, at 0x0024F098 (disc)
 * Callee   : `sub_24F0E8`, at 0x0024F0E8 (disc)
 * Callee   : `sub_24F1E8`, at 0x0024F1E8 (disc)
 * Callee   : `sub_24F208`, at 0x0024F208 (disc)
 * Callee   : `sub_24FBA8`, at 0x0024FBA8 (disc)
 * Callee   : `sub_250188`, at 0x00250188 (disc)
 * Callee   : `sub_2504D8`, at 0x002504D8 (disc)
 * Callee   : `sub_250E88`, at 0x00250E88 (disc)
 * Callee   : `sub_251E88`, at 0x00251E88 (disc)
 * Callee   : `sub_252E28`, at 0x00252E28 (disc)
 * Callee   : `sub_455708`, at 0x00455708 (disc)
 * Callee   : `sub_4557C0`, at 0x004557C0 (disc)
 * Callee   : `sub_24EC28`, at 0x0024EC28 (disc)
 * Callee   : `sub_24F4F8`, at 0x0024F4F8 (disc)
 * Callee   : `sub_24F658`, at 0x0024F658 (disc)
 * Callee   : `sub_24F6D8`, at 0x0024F6D8 (disc)
 * Callee   : `sub_24F8A8`, at 0x0024F8A8 (disc)
 * Callee   : `sub_24F9D8`, at 0x0024F9D8 (disc)
 * Callee   : `sub_24FB88`, at 0x0024FB88 (disc)
 * Callee   : `sub_251848`, at 0x00251848 (disc)
 * Callee   : `sub_251F08`, at 0x00251F08 (disc)
 * Callee   : `sub_251F58`, at 0x00251F58 (disc)
 * Callee   : `sub_253078`, at 0x00253078 (disc)
 * Callee   : `sub_3A1338`, at 0x003A1338 (disc)
 * Callee   : `sub_3A1A08`, at 0x003A1A08 (disc)
 * Callee   : `sub_44DA08`, at 0x0044DA08 (disc)
 * Callee   : `sub_51F9E0`, at 0x0051F9E0 (disc)
 * TOC      : 0x0089FF20 (disc), the base the module descriptor
 *            gives the functions
 * Slots    : 0x00898F3C, 0x00898FA0, 0x00898FC8, 0x00899198 (disc),
 *            the slots of the four TOC entries the file reads
 * Global   : `g_101E8190`, at 0x101E8190 (disc)
 * Global   : `g_1064FC80`, at 0x1064FC80 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, RTTI, $Rev: 1835 $),
 *            target ppu-lv2 - the published sources of the SDK 1.9.0
 *            generation
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -ffunction-sections
 * Result   : **byte-exact on the disc**, the target.  The 3820 bytes of
 *            the 39 functions are reproduced at their addresses, the
 *            linked TOC entries hold what the disc's hold at their slots
 *            and the linked strings are the disc's bytes at the addresses
 *            the entries hold.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with each claimed function's section at its address, the
 * callees and the globals at theirs, the TOC entries at their slots and
 * the TOC base at the disc's; each function is compared with the disc's
 * bytes, and so are the entries:
 *
 *     python tools/verify_bodies.py --disc-only --tsv gate.tsv unit_276D48.c
 *     All 39 sections and the shared TOC must match.
 *
 * The file
 * --------
 * The call has no `nop` after it, and a call last in a function is a
 * jump: the compiler knew that the callee binds locally, which it does
 * for a function defined in the same file, and then never leaves the
 * linker a TOC to restore.  So the functions are written in one file,
 * with each routine declared before its first use. The compiler gives
 * each function a separate section, linked at its own address.
 * With the routine
 * declared apart, in a file of its own, the call is followed by a `nop`,
 * and the function is longer.
 *
 * What the code does
 * ------------------
 * * `sub_276D48`.  It tests `g_1064FC80->f_10 >= (*p0 & 0xFFFF)`: when it
 *   holds, it returns a value; otherwise it returns `0`. It returns a
 *   `void *`.
 * * `sub_277948`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_251F08`.
 * * `sub_278150`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_24F8A8`.
 * * `sub_278198`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_24F6D8`.
 * * `sub_278878`.  It calls `sub_253078` and passes it the 16-bit field
 *   at 0x2 of its first argument. It returns a value computed from the
 *   result of the first call.
 * * `sub_279118`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_3A1338`.
 * * `sub_279158`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_3A1A08` and sets the result to `r1`; otherwise
 *   it sets the result to `0`. It returns a `char *`.
 * * `sub_279500`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls a function through a pointer and tests again.
 * * `sub_27E3D0`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_251848` and `sub_24FB88` and `sub_24F658` and
 *   writes two fields.
 * * `sub_27FF50`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_51F9E0` and writes one field.
 * * `sub_27FFA0`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_51F9E0` and writes one field.
 * * `sub_280050`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it writes one field.
 * * `sub_280098`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it writes one field.
 * * `sub_2803C0`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it writes one field.
 * * `sub_280408`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it writes one field.
 * * `sub_280448`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_24EC28`.
 * * `sub_280498`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_24F4F8`.
 * * `sub_2808B8`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it calls `sub_251F58`.
 * * `sub_280A60`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it writes one field.
 * * `sub_280AA0`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it writes one field.
 * * `sub_280E30`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it tests again; otherwise it returns `0`. It returns an `int`.
 * * `sub_280F18`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it returns a value; otherwise it returns `0`. It returns an
 *   `int`.
 * * `sub_2812F8`.  It calls `sub_276D48`. It tests `r0 != 0`: when it
 *   holds, it writes one field.
 * * `sub_281340`.  It calls `sub_278878`. It tests `r0 == 0`: when it
 *   holds, it calls `sub_24F9D8`. It calls `sub_276D48`. It tests
 *   `r1 != 0`: when it holds, it calls `sub_251848` and `sub_24F658` and
 *   writes four fields.
 *
 * Callers using RecordView share the field at 0x40. The three calls
 * to sub_24F098 pass the doubleword at 0x48 and a mode. The wrappers
 * sub_277DA0 and sub_277E28 pass the lookup result as the third
 * argument to sub_250E88 without narrowing it. sub_277130 writes a
 * single-precision value at 0x60. The order of the members in this
 * file does not determine the addresses of the linked sections.
 *
 * The TOC
 * -------
 * The functions read four entries of the TOC; they do not follow each
 * other.  The compiler writes a file's entries in the order of their
 * first use, function after function, so other functions of the game's
 * file read the entries between them first.  The gate compiles the file
 * to the compiler's assembly, gives each entry a section of its own and
 * places it at the slot whose entry holds the same value on the disc, and
 * compares the linked entries with the disc's; each one holds the address
 * of what the code names.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-frename-registers` is the file's: the same file without
 *   it fails (each of its functions differs).
 * * The aliasing rule.  `-fno-strict-aliasing` is the file's: the same
 *   file without it fails (see docs/LIFTING.md).
 * * The file.  Other functions may have shared this file. Those other
 *   functions read first the TOC entries that lie between these
 *   functions'; the gate places the file's own entries at their slots.
 * * The types and the prototypes.  The widths of the loads and stores are
 *   the code's, and a pointer and a 32-bit integer often give the same
 *   bytes; the callees' prototypes are read from what the code hands over
 *   and uses.  A pointer parameter of `sub_276D48` and `sub_278878` has
 *   the type its callers give it, which its code reads only through a
 *   cast, as bytes or as the one field of a structure: converted to
 *   another pointer type at the call, the address of a local would be
 *   extended again, which the disc does not do.  `sub_276D48` returns
 *   `void *`: each caller of the file takes its result as a pointer, and
 *   an integer converted to a pointer in the caller is tested as the
 *   integer, on which the compiler lays out the branch otherwise than the
 *   disc.
 * * The names.  Each is an alias: it says the place on the disc, the
 *   target, where the function was found.
 *
 * Reopening condition
 * -------------------
 * The source is a match; it is promoted.  If the build's compiler or its
 * flags ever change, the comparison has to be run again before the bodies
 * are counted.
 */

struct sub_276D48_s0;
struct sub_27E3D0_s0;
struct sub_27E3D0_s1;
struct sub_27E3D0_s2;
struct sub_27E3D0_s3;
struct sub_27E3D0_s4;
struct sub_27E3D0_s5;
struct sub_27FF50_s0;
struct sub_27FFA0_s0;
struct sub_280050_s0;
struct sub_280098_s0;
struct sub_2803C0_s0;
struct sub_280408_s0;
struct sub_281340_s0;
struct sub_281340_s1;
struct sub_281340_s2;
struct sub_281340_s3;
struct sub_281340_s4;
struct sub_281340_p1;
extern void sub_251F08(unsigned int);
extern void sub_24F8A8(char *, int);
extern void sub_24F6D8(char *, int);
extern int sub_253078(unsigned short);
extern void sub_3A1338(unsigned int);
extern char *sub_3A1A08(unsigned int);
extern void sub_44DA08(char *);
extern void sub_24EC28(char *, int);
extern void sub_24F4F8(char *, int);
extern void sub_251F58(char *);
void *sub_276D48(unsigned int *p0);
void sub_277948(unsigned int p0);
void sub_278150(unsigned int p0);
void sub_278198(unsigned int p0);
int sub_278878(struct sub_281340_p1 *p0);
void sub_279118(unsigned int p0);
char *sub_279158(unsigned int p0);
void sub_279500(unsigned int p0);
void sub_27E3D0(unsigned int p0);
void sub_27FF50(unsigned int p0);
void sub_27FFA0(unsigned int p0);
void sub_280050(unsigned int p0);
void sub_280098(unsigned int p0);
void sub_2803C0(unsigned int p0);
void sub_280408(unsigned int p0);
void sub_280448(unsigned int p0, unsigned char p1);
void sub_280498(unsigned int p0, unsigned char p1);
void sub_2808B8(unsigned int p0);
void sub_280A60(unsigned int p0);
void sub_280AA0(unsigned int p0);
int sub_280E30(unsigned int p0);
int sub_280F18(unsigned int p0);
void sub_2812F8(unsigned int p0, float f0);
void sub_281340(unsigned int p0, struct sub_281340_p1 p1, unsigned int p2);

struct sub_276D48_s0 {
    unsigned int f_0;
    char pad_4[0xC];
    unsigned int f_10;
};
extern struct sub_276D48_s0 g_1064FC80[];

void *sub_276D48(unsigned int *p0)
{
    if (g_1064FC80->f_10 >= (*p0 & 0xFFFF)) {
        return (void *)(((((*p0 & 0xFFFF) * 0x180) + g_1064FC80->f_0)
                & (~((int)((*(const unsigned int *)((((*p0 & 0xFFFF)
                * 0x180) + g_1064FC80->f_0) + 0x64) - *p0)
                | (*p0
                - *(const unsigned int *)((((*p0 & 0xFFFF) * 0x180)
                + g_1064FC80->f_0) + 0x64))) >> 0x1F))));
    } else {
        return 0;
    }
}

void sub_277948(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        sub_251F08(*(const unsigned int *)(r0 + 0x40));
    }
}

void sub_278150(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        sub_24F8A8(r0, 0);
    }
}

void sub_278198(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        sub_24F6D8(r0, 0);
    }
}

int sub_278878(struct sub_281340_p1 *p0)
{
    int r0 = sub_253078(*(const unsigned short *)((char *)p0 + 0x2));
    return (_Bool)r0;
}

void sub_279118(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        sub_3A1338(*(const unsigned int *)(r0 + 0x40));
    }
}

char *sub_279158(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    char *rv0;
    if (r0 != 0) {
        char *r1 = sub_3A1A08(*(const unsigned int *)(r0 + 0x40));
        rv0 = r1;
    } else {
        rv0 = 0;
    }
    return rv0;
}

void sub_279500(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        char *v0 = *(char *const *)(r0 + 0x40);
        char *v1 = *(char *const *)v0;
        char *v2 = *(char *const *)(v1 + 0x24);
        char *r1 = ((char *(*)(char *, int))v2)(v0, 0x3E6);
        if (r1 != 0) {
            sub_44DA08(r1);
        }
    }
}

struct sub_27E3D0_s0 {
    char pad_0[0x40];
    struct sub_27E3D0_s4 *f_40;
};
struct sub_27E3D0_s1 {
    char pad_0[0x10];
    unsigned long long f_10;
};
struct sub_27E3D0_s2 {
    char pad_0[0x14];
    struct sub_27E3D0_s3 *f_14;
};
struct sub_27E3D0_s3 {
    char pad_0[0x48];
    unsigned long long f_48;
};
struct sub_27E3D0_s4 {
    char pad_0[0x14];
    struct sub_27E3D0_s5 *f_14;
};
struct sub_27E3D0_s5 {
    char pad_0[0x68];
    unsigned int f_68;
};

extern void sub_24F658(char *, char *);
extern char *sub_24FB88(void);
extern char *sub_251848(int);

void sub_27E3D0(unsigned int p0)
{
    struct sub_27E3D0_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        struct sub_27E3D0_s4 *v0 = r0->f_40;
        struct sub_27E3D0_s1 *r1 = sub_251848(0x4EB);
        struct sub_27E3D0_s2 *r2 = sub_24FB88();
        struct sub_27E3D0_s3 *v1 = r2->f_14;
        char *q0 = (char *)v0 + 0x8;
        r1->f_10 = v1->f_48;
        struct sub_27E3D0_s5 *v2 = v0->f_14;
        v2->f_68 = (v2->f_68 | 0x4000000);
        sub_24F658(q0, r1);
    }
}

struct sub_27FF50_s0 {
    char pad_0[0x118];
    unsigned long long f_118;
};

extern void sub_51F9E0(char *);

void sub_27FF50(unsigned int p0)
{
    struct sub_27FF50_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        r0->f_118 = ((unsigned long long)r0->f_118 & 0xFFFFFFFFFFFFFFFEULL);
        sub_51F9E0(r0);
    }
}

struct sub_27FFA0_s0 {
    char pad_0[0x118];
    unsigned long long f_118;
};

extern void sub_51F9E0(char *);

void sub_27FFA0(unsigned int p0)
{
    struct sub_27FFA0_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        r0->f_118 = (r0->f_118 | 1);
        sub_51F9E0(r0);
    }
}

struct sub_280050_s0 {
    char pad_0[0x68];
    unsigned int f_68;
};

void sub_280050(unsigned int p0)
{
    struct sub_280050_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        r0->f_68 = (r0->f_68 & 0xFFF7FFFF);
    }
}

struct sub_280098_s0 {
    char pad_0[0x68];
    unsigned int f_68;
};

void sub_280098(unsigned int p0)
{
    struct sub_280098_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        r0->f_68 = (r0->f_68 | 0x80000);
    }
}

struct sub_2803C0_s0 {
    char pad_0[0x68];
    unsigned int f_68;
};

void sub_2803C0(unsigned int p0)
{
    struct sub_2803C0_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        r0->f_68 = (r0->f_68 & 0xFFFFFFFD);
    }
}

struct sub_280408_s0 {
    char pad_0[0x68];
    unsigned int f_68;
};

void sub_280408(unsigned int p0)
{
    struct sub_280408_s0 *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        r0->f_68 = (r0->f_68 | 2);
    }
}

void sub_280448(unsigned int p0, unsigned char p1)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        sub_24EC28(r0, (unsigned char)p1);
    }
}

void sub_280498(unsigned int p0, unsigned char p1)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        sub_24F4F8(r0, (unsigned char)p1);
    }
}

void sub_2808B8(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        sub_251F58(r0);
    }
}

void sub_280A60(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        char *v0 = *(char *const *)(r0 + 0x40);
        *(unsigned char *)(v0 + 0x1C) = 0;
    }
}

void sub_280AA0(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        char *v0 = *(char *const *)(r0 + 0x40);
        *(unsigned char *)(v0 + 0x1C) = 1;
    }
}

int sub_280E30(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        if (*(const unsigned char *)(r0 + 0x6E) != 0) {
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}

int sub_280F18(unsigned int p0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        char *v0 = *(char *const *)(r0 + 0x40);
        return *(const unsigned char *)(v0 + 0x1C);
    } else {
        return 0;
    }
}

void sub_2812F8(unsigned int p0, float f0)
{
    char *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        char *v0 = *(char *const *)(r0 + 0x40);
        *(float *)(v0 + 0xEC) = f0;
    }
}

struct sub_281340_p1 {
    unsigned int f_0;
    char pad_4[4];
};

struct sub_281340_s0 {
    char pad_0[0x40];
    struct sub_281340_s3 *f_40;
};
struct sub_281340_s1 {
    char pad_0[0x10];
    unsigned int f_10;
    unsigned int f_14;
    unsigned int f_18;
};
struct sub_281340_s2 {
    char pad_0[0x4];
    unsigned int f_4;
};
struct sub_281340_s3 {
    char pad_0[0x14];
    struct sub_281340_s4 *f_14;
};
struct sub_281340_s4 {
    char pad_0[0x68];
    unsigned int f_68;
};

extern struct sub_281340_s2 g_101E8190[];
extern void sub_24F658(char *, char *);
extern void sub_24F9D8(unsigned int, char *, char *);
extern char *sub_251848(int);

void sub_281340(unsigned int p0, struct sub_281340_p1 p1, unsigned int p2)
{
    unsigned char r0 = sub_278878(&p1);
    if (r0 == 0) {
        sub_24F9D8(g_101E8190->f_4,
                   "%s: Invalid pod handle.",
                   "pirate_campfirestory");
    }
    struct sub_281340_s0 *r1 = sub_276D48(&p0);
    if (r1 != 0) {
        struct sub_281340_s1 *r2 = sub_251848(0x650);
        r2->f_14 = p2;
        r2->f_18 = 1;
        r2->f_10 = p1.f_0;
        struct sub_281340_s3 *v0 = r1->f_40;
        char *q0 = (char *)v0 + 0x8;
        struct sub_281340_s4 *v1 = v0->f_14;
        v1->f_68 = (v1->f_68 | 0x4000000);
        sub_24F658(q0, r2);
    }
}

struct RecordView {
    char prefix[0x40];
    void *object;
    char pad_44[4];
    unsigned long long value;
    char pad_50[16];
    float scale;
};

extern void sub_24F098(unsigned long long, int, int, int);
extern void sub_24F0E8(void *, void *);
extern char *sub_24F1E8(int);
extern unsigned char sub_24F208(void *, int);
extern void sub_24FBA8(void *, int, int);
extern void sub_250188(void *, int);
extern void sub_2504D8(void *);
extern void sub_250E88(char *, int, void *, int, int, int, int, int, int, int);
extern void sub_251E88(void *);
extern void sub_252E28(void *, void *);
extern void sub_455708(void *);
extern unsigned char sub_4557C0(void *);

void sub_277130(unsigned int p0, float f0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    r0->scale = f0;
}

void sub_27AFD0(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    sub_24F098(r0->value, 2, 0, 0);
}

void sub_27B010(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    sub_24F098(r0->value, 4, 0, 0);
}

void sub_27B050(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    sub_24F098(r0->value, 3, 0, 0);
}

void sub_2791A8(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        unsigned char r1 = sub_24F208(r0->object, 0x3bf);
        if (r1 != 0) {
            sub_251E88(r0->object);
        }
    }
}

void sub_27F9C0(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        void *v0 = r0->object;
        unsigned char r1 = sub_24F208(v0, 0x655);
        if (r1 != 0) {
            sub_455708(v0);
        }
    }
}

void sub_277DA0(int p0, unsigned int p1)
{
    char *r0 = sub_24F1E8(0);
    void *r1 = sub_276D48(&p1);
    sub_250E88(r0, (int)p0, r1, 0, 0, 0, 0, 0, 0, 0xff);
}

void sub_277E28(int p0, unsigned int p1)
{
    char *r0 = sub_24F1E8(1);
    void *r1 = sub_276D48(&p1);
    sub_250E88(r0, (int)p0, r1, 0, 0, 0, 0, 0, 0, 0xff);
}

int sub_279678(unsigned int p0, unsigned char p1, unsigned char p2)
{
    struct RecordView *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        char *v0 = r0->object;
        char *v1 = *(char *const *)(v0 + 0x0);
        char *v2 = *(char *const *)(v1 + 0x48);
        unsigned char r1 = ((unsigned char (*)(char *, int, int))v2)(
            v0, (unsigned char)p1, (unsigned char)p2);
        return (unsigned char)r1;
    } else {
        return 0;
    }
}

int sub_27FA40(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        void *v0 = r0->object;
        unsigned char r1 = sub_24F208(v0, 0x655);
        if (r1 == 0) {
            return 0;
        } else {
            unsigned char r2 = sub_4557C0(v0);
            return (unsigned char)r2;
        }
    } else {
        return 0;
    }
}

struct sub_28F258_s1;
struct sub_28F258_s1 {
    char pad_0[0x51];
    unsigned char f_51;
};

int sub_28F258(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    _Bool c0 = !(r0 != 0 && r0->object != 0) ||
               sub_24F208(r0->object, 0x2b0) == 0;
    if (c0)
        goto e0;
    {
        struct sub_28F258_s1 *v0 = r0->object;
        return v0->f_51;
    }
e0:
    return 0;
}

struct sub_28F2E8_s1;
struct sub_28F2E8_s1 {
    char pad_0[0x9b];
    unsigned char f_9b;
};

int sub_28F2E8(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    _Bool c0 = !(r0 != 0 && r0->object != 0) ||
               sub_24F208(r0->object, 0x31d) == 0;
    if (c0)
        goto e0;
    {
        struct sub_28F2E8_s1 *v0 = r0->object;
        return v0->f_9b;
    }
e0:
    return 0;
}

void sub_279700(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        sub_24F8A8((char *)r0, 0);
        void *v0 = r0->object;
        unsigned char r2 = sub_24F208(v0, 0xe9);
        if (r2 != 0) {
            sub_24FBA8(v0, 0x639, 1);
        }
    }
}

struct sub_281A58_l1 {
    unsigned int f_0;
    char pad_4[88];
    unsigned int f_5c;
    char pad_60[4];
    unsigned int f_64;
    char pad_68[16];
    unsigned short f_78;
    char pad_7a[6];
};

void sub_281A58(void *p0, unsigned int p1, unsigned int p2, unsigned short p3)
{
    char l0[16];
    struct sub_281A58_l1 l1;
    struct RecordView *r0 = sub_276D48(&p1);
    if (r0 != 0) {
        sub_252E28(&l1, p0);
        l1.f_5c = p2;
        l1.f_78 = p3;
        struct RecordView *r2 = sub_276D48(&p1);
        char *v0 = r2->object;
        unsigned int v1 = *(unsigned int const *)(v0 + 0x14);
        l1.f_64 = 1;
        l1.f_0 = v1;
        sub_24F0E8(l0, &l1);
    }
}

void sub_279310(unsigned int p0)
{
    struct RecordView *r0 = sub_276D48(&p0);
    if (r0 != 0) {
        unsigned char r1 = sub_24F208(r0->object, 0x3bf);
        if (r1 != 0) {
            sub_250188(r0->object, 0x415);
        } else {
            unsigned char r2 = sub_24F208(r0->object, 0x415);
            if (r2 != 0) {
                sub_2504D8(r0->object);
            }
        }
    }
}
