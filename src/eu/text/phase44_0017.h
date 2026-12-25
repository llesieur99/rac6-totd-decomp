/* The state of an object and the effect it shows at its node, used by the
 * routines at 0x000D7108 and 0x000D6F48.  The names are provisional. */
#ifndef EU_PHASE44_H
#define EU_PHASE44_H

#include "react44_0017.h"

struct Clock {
    char pad0[0xb4];
    float now;
};

struct Key {
    unsigned int value;
};

struct EffectRequest {
    Node *node;
    char pad4[96];
    int attached;
    char pad68[22];
    bool enabled;
} __attribute__((aligned(16)));

extern "C" {
extern Clock g_10731D00;
void sub_137E0(EffectRequest *, int);
void sub_11070(Key *, EffectRequest *);
}

struct Owner {
    char pad0[20];
    Node *node;
};

static inline Key show_effect(Owner *owner, int id)
{
    EffectRequest request;
    Key key;
    sub_137E0(&request, id);
    request.node = owner->node;
    request.attached = 1;
    sub_11070(&key, &request);
    return key;
}

struct Phase {
    int state;
    float since;
    bool entered;

    bool take()
    {
        bool old = entered;
        entered = false;
        return old;
    }
    void set(int next)
    {
        state = next;
        entered = true;
        since = g_10731D00.now;
    }
    float elapsed() const { return g_10731D00.now - since; }
};

#endif
