/* What an object is doing, since when, and whether it has just begun. */
#ifndef MODE_H
#define MODE_H
struct Clock { char pad_0[0xB4]; float now; };
extern "C" Clock g_10731D00;
struct Mode {
    int kind;
    float since;
    bool fresh;
    inline void set(int k)
    {
        kind = k;
        fresh = true;
        since = g_10731D00.now;
    }
};
#endif
