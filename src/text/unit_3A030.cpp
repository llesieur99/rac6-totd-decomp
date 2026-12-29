/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_3A030`: a routine of 12 calls and one branch.
 * * `sub_3A188`: a routine of eight calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_3A030`
 * Address  : 0x0003A030 (disc)
 * Extent   : 0x0003A030 .. 0x0003A188 (344 bytes, 86 instructions)
 * Symbol   : `sub_3A188`
 * Address  : 0x0003A188 (disc)
 * Extent   : 0x0003A188 .. 0x0003A264 (220 bytes, 55 instructions)
 * Callee   : `sub_12C20`, at 0x00012C20 (disc)
 * Callee   : `sub_13940`, at 0x00013940 (disc)
 * Callee   : `sub_10C10`, at 0x00010C10 (disc)
 * Callee   : `sub_11700`, at 0x00011700 (disc)
 * Callee   : `sub_14150`, at 0x00014150 (disc)
 * Callee   : `sub_11A20`, at 0x00011A20 (disc)
 * Callee   : `sub_140E0`, at 0x000140E0 (disc)
 * Callee   : `sub_11980`, at 0x00011980 (disc)
 * Callee   : `sub_3A290`, at 0x0003A290 (disc)
 * Callee   : `sub_116E0`, at 0x000116E0 (disc)
 * Callee   : `sub_10F70`, at 0x00010F70 (disc)
 * Callee   : `sub_11460`, at 0x00011460 (disc)
 * Callee   : `sub_13ED0`, at 0x00013ED0 (disc)
 * Callee   : `sub_13F00`, at 0x00013F00 (disc)
 * Callee   : `sub_140C0`, at 0x000140C0 (disc)
 * Global   : `g_101AFD88`, at 0x101AFD88 (disc)
 * Global   : `g_101E7C14`, at 0x101E7C14 (disc)
 * Global   : `g_101E7B00`, at 0x101E7B00 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00889E04, 0x00889E08, 0x00889E18, 0x00889E1C,
 *            0x00889E20 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_3A030.cpp
 *
 * The source of `sub_3A030` and `sub_3A188` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file.
 * The names, the types and the layouts are inferences; a type or a global
 * that two functions see differently is written twice.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

extern "C" int sub_12C20(void);

extern "C" int sub_13940(void);

extern "C" int sub_116E0(void);

typedef unsigned U;

typedef unsigned char B;

typedef struct { U base,size,front,back; B reverse; } Arena;

typedef struct Object Object;

typedef void (*Init)(Object *,B *,U,B *,B *);

struct Object { Init *table; };

extern Object *g_101AFD88;

extern struct { B pad[264]; B *ptr; } g_101E7C14,g_101E7B00;

extern "C" Arena *sub_14150(void);

extern "C" void *sub_10C10(void), *sub_140E0(Object *);

extern "C" void sub_11700(void *,int),sub_11A20(Object *),sub_11980(void *),sub_3A290(void *);

#define OBJ g_101AFD88

extern "C" void sub_3A030(void)
{
    sub_12C20();
    sub_13940();
    sub_11700(sub_10C10(),1);
    Arena *a=sub_14150();
    Object *p;
    if (a->reverse) {
        a->reverse=1;
        U addr=(a->base+a->size-a->back-5296)&~15U;
        a->back=a->size-(addr-a->base);
        p=(Object *)addr;
    } else {
        U offset=(a->front+15)&~15U;
        a->front=offset+5296;
        p=(Object *)(a->base+offset);
    }
    OBJ=p;
    sub_11A20(OBJ);
    p=OBJ;
    B *x=g_101E7C14.ptr;
    p->table[2](p,x+2400,((U *)x)[664],g_101E7B00.ptr+44,x+2416);
    sub_11980(sub_140E0(OBJ));
    sub_3A290(sub_140E0(OBJ));
    sub_116E0();
}

/* Ignored integer results reproduce argument scheduling (docs/COMPILER.md). */
struct Settings { int kind, index; float a, b, c; };

extern "C" int sub_13F00(int, int);

extern "C" int sub_13ED0(int, int, float, float);

extern "C" void sub_11460(struct Settings *);

extern "C" void sub_10F70(int, struct Settings *);

extern "C" void sub_140C0(struct Settings *);

extern "C" void sub_3A188(void)
{
    struct Settings settings;
    sub_13F00(2, 1);
    sub_13F00(7, 1);
    sub_13ED0(2, 0, 0.0f, 1.0f);
    sub_13ED0(7, 0, 0.0f, 1.0f);
    sub_11460(&settings);
    settings.b = 1.0f;
    settings.c = settings.a = 0.0f;
    settings.kind = 3;
    settings.index = 0;
    sub_10F70(0, &settings);
    sub_3A030();
    sub_140C0(&settings);
}
