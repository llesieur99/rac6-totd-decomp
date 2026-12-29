/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Two functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_76F18`: a routine of five calls and one branch.
 * * `sub_77098`: a routine of five calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_76F18`
 * Address  : 0x00076F18 (disc)
 * Extent   : 0x00076F18 .. 0x0007704C (308 bytes, 77 instructions)
 * Symbol   : `sub_77098`
 * Address  : 0x00077098
 * Extent   : 0x00077098 .. 0x000771D0 (312 bytes, 78 instructions)
 * Callee   : `sub_10720`, at 0x00010720 (disc)
 * Callee   : `sub_11180`, at 0x00011180 (disc)
 * Callee   : `sub_11AC0`, at 0x00011AC0 (disc)
 * Callee   : `sub_11F30`, at 0x00011F30 (disc)
 * Callee   : `sub_12F50`, at 0x00012F50 (disc)
 * Callee   : `sub_10620`, at 0x00010620 (disc)
 * Callee   : `sub_11600`, at 0x00011600 (disc)
 * Callee   : `sub_68428`, at 0x00068428 (disc)
 * Global   : `g_10060458`, at 0x10060458 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088AEB8, 0x0088AEBC, 0x0088AEC0, 0x0088AEC4,
 *            0x0088AEC8, 0x0088AECC (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_76F18.cpp
 *
 * The source of `sub_76F18` is by cadelass, who wrote it from the European
 * build, BCES00052 v01.00, and matched it there.  Here it has the disc's
 * addresses, and callers and callees stand in one file and share their
 * types.  The names, the types and the layouts are inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Camera;

struct Target {
    char pad_0[0x20F0];
    Vec look;
};

struct CameraTable {
    char pad_0[0x40];
    void (*update)(Camera *, Target *);
};

/* A spring of the camera, and what the camera avoids. */
struct Spring {
    char pad_0[0x14];
    unsigned int f_14;
    char pad_18[4];
    unsigned int f_1c;
    char pad_20[4];
    unsigned int f_24;
    char pad_28[4];
    float f_2c;
    char pad_30[4];
    unsigned int f_34;
    char pad_38[4];
    unsigned int f_3c;
    char pad_40[12];
    float f_4c;
    char pad_50[4];
    unsigned int f_54;
};

struct Probe {
    const void *table;
    unsigned int key;
    char pad_8[0x3C];
    int f_44;
    float f_48;
};

struct Camera {
    const CameraTable *table;
    char pad_4[0x70];
    Probe probe;
    Vec basis[3];
    Target *target;
    float x, vx, y, vy;
    float f_104, f_108, f_10c;
    unsigned char f_110;
};

struct Model {
    char pad_0[0x50];
    unsigned int key;
};

static inline float dot(const Vec &a, const Vec &b)
{
    return a.x*b.x + a.y*b.y + a.z*b.z;
}

extern "C" Vec sub_11AC0(const Vec *, const Vec *);
extern "C" void sub_10720(Vec *);
extern "C" float sub_11180(float);
extern "C" float sub_11F30(float);
extern "C" void sub_12F50(Vec *, Vec *, Vec *);

extern "C" void sub_76F18(Camera *camera, Vec *look)
{
    Vec *m = (Vec *)camera->target;
    Vec d;
    d = sub_11AC0(look, m + 10);
    sub_10720(&d);
    camera->x = 0;
    float angle = sub_11180(dot(*look, d));
    if (dot(*look, m[1]) > 0)
        angle = -angle;
    camera->y = sub_11F30(angle + camera->y);
    sub_12F50(camera->basis, m + 10, &d);
}

extern const char g_10060458[];

extern "C" Spring *sub_10620(Camera *);
extern "C" void sub_11600(Probe *);
extern "C" Model *sub_68428(Target *);

extern "C" void sub_77098(Camera *camera, Target *target)
{
    Spring *spring = sub_10620(camera);
    spring->f_2c = 0.1f;
    spring->f_4c = 0.25f;
    spring->f_54 = 16;
    spring->f_14 = 6;
    spring->f_34 = 6;
    spring->f_24 = 1;
    spring->f_1c = 1;
    spring->f_3c = 1;
    camera->target = target;
    camera->vx = 0.0f;
    camera->vy = 0.0f;
    sub_76F18(camera, &target->look);
    camera->f_110 = 0;
    camera->f_10c = 0.0f;
    Model *model = sub_68428(target);
    Probe *probe = &camera->probe;
    unsigned int key = model->key;
    probe->table = g_10060458;
    probe->key = key;
    probe->f_48 = 7.0f;
    probe->f_44 = -1;
    sub_11600(probe);
    camera->f_104 = 1.0f;
    camera->f_108 = 1.0f;
    camera->table->update(camera, target);
}
