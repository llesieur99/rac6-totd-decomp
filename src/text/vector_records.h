#ifndef VECTOR_RECORDS_H
#define VECTOR_RECORDS_H

typedef struct { float x, y, z, w; } __attribute__((aligned(16))) Vec;
typedef struct { float x, y, z; } Triple;

/* The record the two objects take their vectors from. */
typedef struct {
    char pad_0[0x20];
    Vec f_20;
    Vec f_30;
    char pad_40[0x60];
    Vec f_a0;
} Source;

/* The object sub_74158 and sub_741A0 work on. */
typedef struct {
    char pad_0[0xc0];
    Triple f_c0;
    Vec f_d0;
    Vec f_e0;
} Target;

#endif
