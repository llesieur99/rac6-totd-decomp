/* Two tables of pooled records and the routines that hand them out.  The
 * names are provisional. */
#ifndef RECORDPOOL_1E0128_H
#define RECORDPOOL_1E0128_H

struct Record {
    float f0;
    unsigned short f4;
    unsigned short f6;
    unsigned short f8;
    unsigned short padA;
};

struct RecordPool {
    char pad0[0x577c];
    Record records[256];
    unsigned short count;
    unsigned short small[2048];
    unsigned short large[320];
    unsigned short other[1];
};

#endif
