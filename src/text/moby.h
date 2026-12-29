/* The moby an object is attached to, and the lookup of one part of its
 * model.  The names are descriptive. */
#ifndef MOBY_H
#define MOBY_H
#include "user.h"
#include "parts.h"

struct Matrix { Vec row0, row1, row2, row3; };
struct Axes { Vec row0, row1, row2; };
/* The four rows a moby keeps.  It is not the type of a local `Matrix`:
 * with one type for both, `sub_C6F50` reads axes ahead of the store of the
 * position, which the original does not do. */
struct Transform { Vec row0, row1, row2, row3; };

struct Moby {
    Transform transform;
    char pad_40[0x14];
    Model *model;
    char pad_58[0x10];
    unsigned flags;
    char pad_6c[0x2c];
    Matrix *pose;
    char pad_9c[0x34];
    float scale;

    Vec axis1() const { return transform.row1; }
    Vec position() const { return transform.row3; }
};

extern "C" void sub_14250(Moby *);
extern "C" void sub_13F70(Matrix *, const Matrix *, const void *);

static inline bool part_used(const Table *table, unsigned int index)
{
    return table->parts[index].f_240 != -1;
}

/* A failed lookup yields null. */
static inline Part *find_part(const Table *table, unsigned int index)
{
    if (index < table->count && part_used(table, index))
        return &table->parts[index];
    return 0;
}

/* The twelve floats are read before any is written. */
template <class Rows>
static inline void set_axes(Rows &axes, const Matrix &matrix)
{
    float x0 = matrix.row0.x, y0 = matrix.row0.y;
    float z0 = matrix.row0.z, w0 = matrix.row0.w;
    float x1 = matrix.row1.x, y1 = matrix.row1.y;
    float z1 = matrix.row1.z, w1 = matrix.row1.w;
    float x2 = matrix.row2.x, y2 = matrix.row2.y;
    float z2 = matrix.row2.z, w2 = matrix.row2.w;

    axes.row0.x = x0;
    axes.row0.y = y0;
    axes.row0.z = z0;
    axes.row0.w = w0;
    axes.row1.x = x1;
    axes.row1.y = y1;
    axes.row1.z = z1;
    axes.row1.w = w1;
    axes.row2.x = x2;
    axes.row2.y = y2;
    axes.row2.z = z2;
    axes.row2.w = w2;
}
#endif
