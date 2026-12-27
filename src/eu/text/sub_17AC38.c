/*
 * Target   : EU (BCES00052)
 * Address  : 0x0017AC38 (disc)
 * Extent   : 0x0017AC38 .. 0x0017ACE0 (168 bytes, 42 instructions)
 * Callee   : `sub_11230`, at 0x00011230 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slots    : 0x00893118, 0x00893128, 0x0089312C, 0x008931A8 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing
 *
 * Names and layouts are provisional.
 */
typedef struct { char data[32]; } Clip;
typedef struct { char pad[0x40]; Clip *clips; } Model;
typedef struct { char pad[0x54]; Model *model; } Entry;
typedef struct {
    char pad0[0x14];
    Entry *entry;
    char pad18[0x7f4];
    unsigned char kind;
} Unit;

extern void sub_11230(Entry *, Clip *, float, float, float);

float sub_17AC38(Unit *u)
{
    float time;
    int clip;
    switch (u->kind) {
    case 0:
        clip = 10;
        time = 0.5f;
        break;
    case 1:
        clip = 20;
        time = 0.35f;
        break;
    case 2:
        clip = 21;
        time = 0.35f;
        break;
    default:
        clip = 0;
        time = 0.0f;
        break;
    }
    sub_11230(u->entry, &u->entry->model->clips[clip], 0.0f, 1.0f, 0.0f);
    return time;
}
