#include "actor.h"
typedef struct {Word kind;HandleRef ref;Vec point;float value;} Item;
typedef struct {char pad[196];Word state;char gap[8];Vec start,end;float timer;Word count;Item items[8];Item *last;} Action;
