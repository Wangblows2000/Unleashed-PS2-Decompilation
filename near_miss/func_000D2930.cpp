// near miss: 12/23, global vector base pointer kept in register not reproduced
#include "common.h"
struct V3 { f32 x, y, z; };
extern "C" {
extern V3 D_008A4618;
extern u8 D_0084A1A0[];
void Displayer_Construct2(void* p);
}
struct DB {
    char pad[0x18];
    void* vt;
    f32 x, y, z;
    s32 m28;
};
extern "C" DB* DisplayerBase_Construct2(DB* p) {
    Displayer_Construct2(p);
    f32 x = D_008A4618.x;
    p->vt = D_0084A1A0;
    V3* s = &D_008A4618;
    f32 y = s->y;
    f32 z = s->z;
    p->x = x;
    p->y = y;
    p->z = z;
    p->m28 = 0;
    return p;
}
/* DisplayerBase_Construct2 was func_000D2930 (address 0x000D2930); evidence: analysis/naming/names.csv */
