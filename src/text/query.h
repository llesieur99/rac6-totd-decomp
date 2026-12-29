/* The swept queries of an entry: types shared by their callers.
 * The names of the types and fields are provisional. */
#ifndef QUERY_H
#define QUERY_H

#include "vec4.h"

struct Origin {
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual Vec4 position();
};

struct Unit {
    char pad0[0x550];
    Origin *origin;
};

struct QueryEntry {
    char pad0[16];
    Vec4 direction;
    char pad20[32];
    Unit *unit;
    char pad44[76];
    int flags;

    inline Vec4 get_direction() const { return direction; }
};

struct QueryContext {
    QueryContext(int, int, int);
    ~QueryContext();
    char pad0[16];
    QueryEntry *entry;
    int flags;
    char pad18[16];
};

struct EntryQuery : QueryContext {
    EntryQuery() : QueryContext(1, 0, 0) {}
    inline void set(QueryEntry *e, int f) { entry = e; flags = f; }
};

struct QueryHandle {
    int id;
};

// After the query at 0x44: the handles of sub_C5498, then of sub_C4F38
// and of sub_C46A8.
struct QueryState {
    float elapsed;
    char pad04[12];
    float previous;
    char pad14[12];
    Vec4 target;
    char pad30[20];
    QueryHandle query;
    QueryHandle narrow[2];
    QueryHandle side[2];
    QueryHandle back[2];
};

extern "C" QueryHandle sub_13040(const Vec4 *, const Vec4 *, float,
                                 QueryContext *);

static inline Vec4 operator+(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    r.w = a.w + b.w;
    return r;
}

static inline Vec4 operator*(const Vec4 &a, float f)
{
    Vec4 r;
    r.x = a.x * f;
    r.y = a.y * f;
    r.z = a.z * f;
    r.w = a.w * f;
    return r;
}

static inline Vec4 operator-(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    r.w = a.w - b.w;
    return r;
}

/* The fourth component is the first operand's. */
static inline Vec4 cross(const Vec4 &a, const Vec4 &b)
{
    Vec4 r;
    r.x = a.y * b.z - a.z * b.y;
    r.y = a.z * b.x - a.x * b.z;
    r.z = a.x * b.y - a.y * b.x;
    r.w = a.w;
    return r;
}

#endif
