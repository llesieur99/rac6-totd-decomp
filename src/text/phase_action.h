typedef struct {
    char pad[4];
    Entry *entry;
    char pad8[8];
    Unit *unit;
    char pad14[0x24];
    Phase phase;
    char pad44[8];
    unsigned char step;
    char pad4d[0x13];
    char f60[16];
    float f70, f74;
    float rate;
} Action;

extern "C" void sub_11230(Entry *, Clip *, float, float, float);
