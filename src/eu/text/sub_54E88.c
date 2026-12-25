/*
 * Target   : EU (BCES00052)
 * Symbol   : `sub_54E88`
 * Address  : 0x00054E88 (disc)
 * Extent   : 0x00054E88 .. 0x00054F80 (248 bytes, 62 instructions)
 * Callee   : `sub_53460`, at 0x00053460 (disc)
 * Callee   : `sub_C6E08`, at 0x000C6E08 (disc)
 * TOC      : 0x0088FF38 (disc)
 * Slot     : 0x0088A174 (disc)
 * Flags    : -O2 -falign-functions=4 -frename-registers -fno-strict-aliasing -ffunction-sections
 *
 * Enters the moving state while the channel block's second value is above
 * zero, clears the flag that holds it off once the value has fallen, and
 * updates the channels.  Names are provisional.
 */

struct Channels {
    float f_0;
    float speed;
};

struct Object {
    char pad_0[0x14];
    void *moby;
    char pad_18[0x318];
    struct Channels channels;
    char pad_338[0x424];
    unsigned int flags;
    char pad_760[2];
    unsigned char state;
};

extern void sub_53460(struct Object *, int) __attribute__((visibility("hidden")));
extern void sub_C6E08(struct Channels *, void *);

static inline _Bool moving_of(const struct Channels *c)
{
    return c->speed > 0.0f;
}

static inline _Bool may_start(struct Object *p, int moving)
{
    if (p->state > 13)
        return 0;
    if (p->state == 5)
        return 0;
    if (p->state == 6)
        return 0;
    return moving;
}

void sub_54E88(struct Object *p)
{
    struct Channels *channels = &p->channels;
    int moving = moving_of(channels);

    if (may_start(p, moving)) {
        if (!(p->flags & 0x2000)) {
            if (p->state >= 8 && p->state <= 11)
                sub_53460(p, 1);
            else
                sub_53460(p, 14);
        }
    }
    if ((p->flags & 0x2000) && !moving)
        p->flags &= ~0x2000;
    sub_C6E08(channels, p->moby);
}
