typedef struct { float x,y,z,w; } __attribute__((aligned(16))) Vector;
typedef struct { char pad[48]; Vector pos; char tail[80]; } Point;
typedef struct { char pad[532]; float y,x; } Values;
typedef struct {
    char pad[20];
    Point *entry;
    char gap[1336];
    Values *values;
    char gap2[860];
    unsigned flags;
    int first,second;
    Vector delta;
} Object;
extern Point *g_10723AC0;
extern float g_101D3D68[];
extern "C" void sub_13960(Point *);
static inline Point *point(Object *p)
{
    int i=(p->flags&256) ? p->first : p->second;
    return i==-1 ? 0 : &g_10723AC0[i];
}
