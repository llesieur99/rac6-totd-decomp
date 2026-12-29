/* The actor an object drives, and the step that hands a pair of points to
 * the actor's target and calls the actor's virtual function at 0x74.  The
 * names are descriptive. */
#ifndef ACTOR_BOUNDS_H
#define ACTOR_BOUNDS_H

typedef struct { float x, y, z; } Point;
typedef struct { Point a, b; } Segment;

typedef struct {
    char pad_0[0x1C4];
    Point a;
    char pad_1d0[4];
    Point b;
} AimTarget;

typedef struct Body Body;
typedef struct { float x, y, z, w; } __attribute__((aligned(16))) BodyPosition;
struct BodyMoby {
    char pad_0[0x30];
    BodyPosition position;
};
struct BodyTable {
    char pad_0[0x74];
    void (*set_mode)(Body *, int);
};
struct Body {
    struct BodyTable *table;
    char pad_4[0x14 - 4];
    struct BodyMoby *moby;
    char pad_18[0x4F4 - 0x18];
    int path;
    char pad_4f8[0x550 - 0x4F8];
    AimTarget *target;
    char pad_554[0x580 - 0x554];
    Segment f_580;
    Segment f_598;
    int mode;
    char pad_5b4[0x80E - 0x5B4];
    unsigned char f_80e;
    unsigned char f_80f;
};

static inline void aim(Body *body, const Segment *segment, int mode)
{
    body->mode = mode;
    if (body->target) {
        Point *to = &body->target->a;
        float x = segment->a.x, y = segment->a.y, z = segment->a.z;
        to->x = x;
        to->y = y;
        to->z = z;
        to = &body->target->b;
        x = segment->b.x;
        y = segment->b.y;
        z = segment->b.z;
        to->x = x;
        to->y = y;
        to->z = z;
    }
    body->table->set_mode(body, mode);
}

#endif
