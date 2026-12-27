typedef struct {char pad[72]; Word a,b;} Resource;
typedef struct {
    char pad[48]; Vec pos; char gap[16]; unsigned short index;
    char gap2[2]; Resource *resource; char gap3[40];
    Word a,b,c; char gap4[12]; Word d; char gap5[52]; float scale;
} Render;
extern void sub_10770(Word,Word,Word);
extern void sub_12980(Word,Word,Word,Word,Render *,Vec *,float,Word);
static inline void refresh(Unit *u)
{
    Render *r=(Render *)u->entry;
    if(r->index!=65535){
        sub_10770(r->a,r->b,r->c);
        sub_12980(r->a,r->resource->a,r->c,r->resource->b,r,&r->pos,r->scale,r->d);
    }
}
