/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * A routine of two calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_D53A0`
 * Address  : 0x000D53A0 (disc)
 * Extent   : 0x000D53A0 .. 0x000D545C (188 bytes, 47 instructions)
 * Callee   : `sub_137E0`, at 0x000137E0 (disc)
 * Callee   : `sub_11070`, at 0x00011070 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only sub_D53A0.cpp
 *
 * The source is by cadelass, who wrote it from the European build,
 * BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses and is written in C++.  The names, the types and the layouts
 * are inferences.
 *
 * The file is C++, as the game's own files are where this function lies
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

typedef struct { float v[4]; } __attribute__((aligned(16))) Vec;
typedef struct {
    char pad[20];
    unsigned owner;
    char gap[104];
    Vec a, b;
    float x, y, z;
} Object;
typedef struct {
    unsigned owner;
    Vec a;
    char gap[68];
    int count;
    char tail[20];
    bool flag;
} Request;
extern "C" void sub_137E0(Request *, int);
extern "C" void sub_11070(int *, Request *);

static inline void setup(Object *self, const Vec *a, const Vec *b)
{
    self->a = *a;
    self->b = *b;
}

extern "C" void sub_D53A0(Object *self, const Vec *a, const Vec *b, float t, float x)
{
    Request req;
    int result;

    setup(self, a, b);
    self->x = x;
    self->z = self->y = t;
    sub_137E0(&req, 12);
    req.a = *a;
    req.flag = 1;
    req.owner = self->owner;
    req.count = 1;
    sub_11070(&result, &req);
}
