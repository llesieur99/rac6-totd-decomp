/*
 * Ratchet & Clank Future: Tools of Destruction (PS3, USA BCUS98127)
 *
 * Functions of one source file: routines and the functions that call
 * them.
 *
 * Target   : the disc, BCUS98127 v02.00 - PS3_GAME/USRDIR/EBOOT.BIN,
 *            rebuilt PPU ELF
 * Package  : not claimed.  The package is not run for these sources, and
 *            a match there is not claimed
 * Symbol   : `sub_76F878`
 * Address  : 0x0076F878
 * Extent   : 0x0076F878 .. 0x0076F94C (212 bytes, 53 instructions)
 * Symbol   : `sub_76F94C`
 * Address  : 0x0076F94C
 * Extent   : 0x0076F94C .. 0x0076F95C (16 bytes, 4 instructions)
 * Callee   : `sub_770A30`, at 0x00770A30 (disc)
 * Compiler : SCEI PPC GCC 4.0.2 (CELL 4.1.28, $Rev: 1757 $)
 * Flags    : -O2 -falign-functions=4 -mminimal-toc -fno-exceptions
 *            -fno-rtti -ffunction-sections
 * Result   : matched on the European disc, BCES00052 v01.00. The
 *            addresses here are the US disc's, translated from that
 *            build; the gate has not been run on the US disc.
 *
 * The proof
 * ---------
 * The file is compiled once, each function in a section of its own, and
 * linked once with the functions, the callees, the globals and any TOC
 * entries at their European addresses; each function matched the bytes
 * of the European disc, 228 bytes in all. Where this header says "the
 * disc" of a comparison or of a measure of the flags, it was taken on
 * that disc.
 *
 * What the code does
 * ------------------
 * * `sub_76F878`.  If `item->id == owner->id`, looks up `item->key` in
 *   `owner->tree` via lower-bound search and passes the node (or the
 *   sentinel head) to `sub_770A30`.
 * * `sub_76F94C`.  Tail-calls `sub_76F878` with its two arguments
 *   swapped.
 *
 * What is still a hypothesis
 * --------------------------
 * * The flag.  `-mminimal-toc` is the file's: without it the file fails
 *   (1 of its 2 functions differs).
 * * The compiler.  The functions lie in the range docs/COMPILER.md
 *   gives GCC 4.0.2, and the same file with GCC 4.1.1 does not
 *   reproduce them.
 * * The language.  The file is C++, as the game's own files are. The
 *   bytes of most bodies do not tell the two languages apart.
 * * The linkage.  `extern "C"` keeps the aliases as the symbols the
 *   gate places; the authors' names are not known.
 * * The types and the prototypes.  The widths of the loads and stores
 *   are the code's; structures hold only the fields the code reaches,
 *   and the callees' prototypes are read from what the code hands over
 *   and uses.
 * * The file.  It holds the functions that show they share it; the
 *   game's file held others too, whose calls to these do not show it.
 * * The names.  Each `sub_` name is an alias: it says the place on the
 *   US disc where the function lies.
 *
 * Reopening condition
 * -------------------
 * The source matches the European disc. The gate has to be run on the
 * US disc before the bodies are proven there.
 */

struct Node {
    Node *left;
    Node *parent;
    Node *right;
    unsigned int key;
    unsigned char color;
    unsigned char nil;
};

struct Iterator {
    Node *node;

    Iterator(Node *p) : node(p) {}
    bool operator==(const Iterator &other) const { return node == other.node; }
};

struct Tree {
    unsigned int allocator;
    Node *head;

    static Node *&Left(Node *p) { return p->left; }
    static Node *&Parent(Node *p) { return p->parent; }
    static Node *&Right(Node *p) { return p->right; }
    static unsigned int &Key(Node *p) { return p->key; }
    static unsigned char &Isnil(Node *p) { return p->nil; }

    Node *Root() const { return Parent(head); }
    Iterator end() { return Iterator(head); }

    Node *Lbound(const unsigned int &key) const {
        Node *p = Root();
        Node *y = head;
        while (!Isnil(p)) {
            if (Key(p) < key)
                p = Right(p);
            else {
                y = p;
                p = Left(p);
            }
        }
        return y;
    }

    Iterator find(const unsigned int &key) {
        Iterator where(Lbound(key));
        return (where == end() || key < Key(where.node)) ? end() : where;
    }
};

struct Owner {
    char pad[0x104];
    unsigned int id;
    char gap[0x11C];
    Tree tree;
};

struct Item {
    unsigned int tag;
    unsigned int key;
    unsigned int id;
};

extern "C" {
Iterator sub_770A30(Tree *tree, Iterator where);
void sub_76F878(Owner *owner, const Item *item);
void sub_76F94C(const Item *item, Owner *owner);
}

extern "C" void sub_76F878(Owner *owner, const Item *item)
{
    if (item->id == owner->id) {
        Tree *tree = &owner->tree;
        sub_770A30(tree, tree->find(item->key));
    }
}

extern "C" void sub_76F94C(const Item *item, Owner *owner)
{
    sub_76F878(owner, item);
}
