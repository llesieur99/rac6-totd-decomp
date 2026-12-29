/* A list of places a crowd of actors spreads over: each place is taken by a
 * bounded number of them, and a list of tickets says who holds which. */
#ifndef PLACES_H
#define PLACES_H
#include "node.h"
struct Place {
    unsigned node;
    u8 rank, room, used, f_7;
    Place(unsigned n, u8 a, u8 b, u8 c, u8 d) : node(n), rank(a), room(b), used(c), f_7(d) {}
};
struct Ticket { unsigned holder; char pad_4[4]; unsigned node; Ticket *next; };
struct Tickets { char pad_0[12]; };
struct Places {
    void *table;
    char pad_4[0x10];
    Tickets tickets;
    Place places[15];
    u8 count;
};
extern "C" bool sub_13C20(Tickets *);
extern "C" Ticket *sub_13C70(Tickets *);
extern "C" void sub_128E0(Tickets *, Ticket *);
extern "C" Ticket *sub_104B0(Tickets *, Node *);
#endif
