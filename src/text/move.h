#ifndef MOVE_H
#define MOVE_H
#ifndef __cplusplus
#define bool _Bool
#endif

typedef struct __attribute__((aligned(16))) {
    float x, y, z, w;
} Vec;

struct Target {
    Vec *position;
};

typedef struct {
    char pad0[4];
    struct Body *body;
    char pad8[36];
    float rate;
    char pad30[16];
    struct Target *target;
    char pad44[28];
    float time;
    char pad64[13];
    bool fixed, lead;
} Seeker;

typedef struct Body {
    char pad0[48];
    Vec position;
} Body;

static inline Vec vec_sub(const Vec *a, const Vec *b)
{
    Vec r;
    r.x = a->x - b->x;
    r.y = a->y - b->y;
    r.z = a->z - b->z;
    r.w = a->w - b->w;
    return r;
}

static inline Vec vec_lerp(const Vec *a, const Vec *b, float t)
{
    Vec r;
    r.x = t * (b->x - a->x) + a->x;
    r.y = t * (b->y - a->y) + a->y;
    r.z = t * (b->z - a->z) + a->z;
    r.w = a->w;
    return r;
}

#endif
