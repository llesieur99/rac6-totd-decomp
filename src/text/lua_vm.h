/*
 * Lua 5.0.2 on the PPU. Names describe the measured uses of fields.
 * Unobserved fields are left as gaps. See docs/LUA.md for provenance.
 */
#ifndef RAC_LUA_VM_H
#define RAC_LUA_VM_H

struct State;
typedef void (*Action)(struct State *, void *);

struct Value {
    int tag;
    union {
        int boolean;
        float number;
        void *pointer;
    } data;
};

struct Handler {
    struct Handler *previous;
    unsigned int context[136];
    volatile int status;
};

struct Runtime {
    char prefix[32];
    unsigned int threshold;
    unsigned int allocated;
    int (*panic)(struct State *);
    struct Value registry;
};

struct Frame {
    struct Value *base;
    struct Value *top;
    char reserved[16];
};

struct State {
    char prefix[8];
    struct Value *top;
    struct Value *base;
    struct Runtime *runtime;
    struct Frame *frame;
    struct Value *limit;
    struct Value *stack;
    int stack_size;
    struct Frame *end;
    struct Frame *frames;
    unsigned short capacity;
    unsigned short depth;
    unsigned char hooks;
    unsigned char allow;
    char gap[14];
    struct Value globals;
    char other[8];
    struct Handler *handler;
    int error_index;
};

struct Input {
    const char *text;
    unsigned char read;
};

typedef const char *(*Reader)(struct State *, struct Input *, unsigned int *);

struct Stream {
    unsigned int bytes;
    const char *cursor;
    Reader read;
    struct Input *data;
    const char *name;
};


struct Closure {
    char prefix[7];
    unsigned char count;
    char gap[8];
    struct Value values[];
};

struct DebugRecord {
    char prefix[20];
    int line;
    char gap[8];
    char source[60];
    int frame;
};

#endif
