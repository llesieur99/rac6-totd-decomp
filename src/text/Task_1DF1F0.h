/* The object of the routines at 0x001DF1F0 to 0x001DFCD8.  The names are
 * provisional. */
#ifndef TASK_1DF1F0_H
#define TASK_1DF1F0_H

struct Clock {
    char pad0[0xa4];
    float step;
    char pada8[12];
    float now;
};

struct Phase {
    int state;
    float since;
    bool entered;

    void set(int next);
};

extern "C" Clock g_10731D00;
extern "C" char g_10731DA0[];

inline void Phase::set(int next)
{
    state = next;
    entered = true;
    since = g_10731D00.now;
}

struct Body;
struct Held;

struct Task {
    char pad0[0x14];
    Body *body;
    char pad18[4];
    bool active;
    Phase phase;
    Phase other;
    char pad38[0x260 - 0x38];
    int handle;
    int index;
    float turn;
    int f26c;
    float f270;
    float f274;
    float timer;
    unsigned char next;
    unsigned char ready;
    unsigned char f27e;
};

extern "C" bool sub_14000(char *, float *, float);

#endif
