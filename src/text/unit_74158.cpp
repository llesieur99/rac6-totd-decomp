/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Three functions of one source file: a function here calls another as a
 * routine of its own file, and the compiler makes the call so only when it
 * has both.
 *
 * * `sub_74158`: a leaf routine.
 * * `sub_741A0`: a routine of one call.
 * * `sub_75A38`: a routine of six calls.
 *
 * Target   : disc BCUS98127 v02.00, rebuilt PPU ELF
 * Package  : not claimed
 * Symbol   : `sub_74158`
 * Address  : 0x00074158
 * Extent   : 0x00074158 .. 0x000741A0 (72 bytes, 18 instructions)
 * Symbol   : `sub_741A0`
 * Address  : 0x000741A0
 * Extent   : 0x000741A0 .. 0x00074208 (104 bytes, 26 instructions)
 * Symbol   : `sub_75A38`
 * Address  : 0x00075A38
 * Extent   : 0x00075A38 .. 0x00075B30 (248 bytes, 62 instructions)
 * Callee   : `sub_11600`, at 0x00011600 (disc)
 * Callee   : `sub_11D50`, at 0x00011D50 (disc)
 * Callee   : `sub_68428`, at 0x00068428 (disc)
 * Global   : `g_100603C8`, at 0x100603C8 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x0088AD90, 0x0088AE2C, 0x0088AE30 (disc)
 * Compiler : SCEI PPC GCC 4.1.1 (CELL 4.1.2.7, revision 1835)
 * Flags    : -O2 -falign-functions=4 -frename-registers
 *            -fno-strict-aliasing -fno-exceptions -ffunction-sections
 *
 *     python tools/verify_bodies.py --disc-only unit_74158.cpp
 *
 * The source of `sub_74158` and `sub_741A0` is by cadelass, who wrote it
 * from the European build, BCES00052 v01.00, and matched it there.  Here
 * it has the disc's addresses, and callers and callees stand in one file
 * and share their types.  The names, the types and the layouts are
 * inferences.
 *
 * The file is C++, as the game's own files are where these functions lie
 * (docs/COMPILER.md, the language of the game's files).  `extern "C"`
 * keeps the aliases as the symbols the gate places.
 */

struct Vec {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Triple {
    float x, y, z;
};

struct Target {
    char pad_0[0x20];
    Vec f_20;
    Vec pos;
    char pad_40[0x60];
    Vec f_a0;
};

struct Camera;

struct CameraTable {
    char pad_0[0x40];
    void (*update)(Camera *, Target *);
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
    char pad_4[0x5C];
    float f_60;
    char pad_64[0x10];
    Probe probe;
    Triple f_c0;
    char pad_cc[4];
    Vec f_d0;
    Vec f_e0;
    char pad_f0[0x48];
    int f_138;
    float f_13c;
};

static inline void scale_add(Triple *out, const Vec *base, const Vec *dir, float k)
{
    float x = dir->x * k + base->x;
    float y = dir->y * k + base->y;
    float z = dir->z * k + base->z;
    out->x = x;
    out->y = y;
    out->z = z;
}

extern "C" void sub_74158(Camera *, Triple *out, Target *target)
{
    scale_add(out, &target->pos, &target->f_a0, 0.4f);
}

extern "C" void sub_741A0(Camera *camera, Target *target)
{
    sub_74158(camera, &camera->f_c0, target);
    camera->f_d0 = target->f_20;
    camera->f_e0 = target->f_a0;
}

struct Model {
    char pad_0[0x50];
    unsigned int key;
};

struct Settings {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual float field_of_view();
};

extern const char g_100603C8[];

extern "C" void sub_11600(Probe *);
extern "C" Settings *sub_11D50();
extern "C" Model *sub_68428(Target *);

extern "C" void sub_75A38(Camera *camera, Target *target)
{
    Model *model = sub_68428(target);
    Probe *probe = &camera->probe;
    unsigned int key = model->key;
    probe->table = g_100603C8;
    probe->f_44 = -1;
    probe->key = key;
    probe->f_48 = 6.0f;
    sub_11600(probe);
    camera->f_13c = 0.0f;
    camera->f_138 = 0;
    sub_741A0(camera, target);
    camera->f_60 = sub_11D50()->field_of_view();
    camera->table->update(camera, target);
}
