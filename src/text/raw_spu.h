/* Shared layout inferred from the raw SPU setup and parameter access.
 * The setup bounds the index at 15. Both routines use a stride of 0x280
 * and read or write the image pointer at 0x80. Only the observed fields
 * are named. The descriptor prefix occupies 0x30 bytes before the payload.
 */
#ifndef RAW_SPU_H
#define RAW_SPU_H

struct RawImage {
    char pad_0[4];
    unsigned int marker;
    char reserved[8];
    unsigned int entry;
    char pad_14[12];
    unsigned int params;
    unsigned int bytes;
    char pad_28[8];
};

struct Instance {
    char name[128];
    struct RawImage *image;
    unsigned int field_84;
    unsigned int size;
    char gap[0x1c];
    unsigned int entry;
    int field_ac;
    char tail[0x1d0];
};

struct Registry {
    struct Instance instances[16];
    char gap[0x80];
    int count;
};

extern struct Registry g_106766E8;

#endif
