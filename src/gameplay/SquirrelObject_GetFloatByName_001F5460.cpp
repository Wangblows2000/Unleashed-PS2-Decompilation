#include "common.h"
extern "C" void sq_pushobject(void* p, u64 v);
extern "C" void sq_pushstring(void* p, int v, int w);
extern "C" int sq_get(void* p, int v);
extern "C" void func_001191F0(void* p, int v, f32* r);
extern "C" void func_00119B60(void* p, int v);
extern void* D_00872F70;
struct U { int p; u64 b __attribute__((packed)); } __attribute__((packed));
extern "C" f32 SquirrelObject_GetFloatByName(U* x, int a) {
    f32 r = 0;
    sq_pushobject(D_00872F70, x->b);
    sq_pushstring(D_00872F70, a, -1);
    int ok = (sq_get(D_00872F70, -2) < 0) ^ 1;
    if (ok) {
        func_001191F0(D_00872F70, -1, &r);
        func_00119B60(D_00872F70, 1);
    }
    func_00119B60(D_00872F70, 1);
    return r;
}
/* SquirrelObject_GetFloatByName was func_001F5460 (address 0x001F5460); evidence: analysis/naming/names.csv */
