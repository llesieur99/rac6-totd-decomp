#ifndef EU_EMITTER_0032_H
#define EU_EMITTER_0032_H

struct Vec4 {
    float x, y, z, w;
} __attribute__((aligned(16)));

struct Basis {
    vector float r0, r1, r2;
};

struct Body {
    Basis basis;
    Vec4 pos;
};

struct Record {
    char pad_00[8];
    Body *body;
    char pad_0c[0x50];
    float f_5c;
};

struct Source;

struct Shape {
    char pad_00[0x50];
    int f_50;
};

struct Emitter {
    const void *f_00;
    int f_04;
    char pad_08[0x3C];
    int f_44;
    float f_48;
    inline void init(const void *name, int id) { f_00 = name; f_04 = id; f_48 = 4.0f; f_44 = -1; }
};

struct Object {
    void **vtable;
    char pad_04[0xC];
    Basis basis;
    Vec4 pos;
    char pad_50[0x10];
    float f_60;
    char pad_64[0x10];
    Emitter emitter;
    inline void setPosition(const Vec4 &v) { pos = v; }
    inline void setBasis(const Basis &b) { basis = b; }
};

#endif
