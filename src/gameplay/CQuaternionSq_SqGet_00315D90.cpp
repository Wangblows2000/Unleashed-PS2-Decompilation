#include "common.h"
extern "C" s32 func_00119AD0(void* L);
extern "C" s32 func_0030A710(void* out, void* L, s32 i);
extern "C" s32 func_0030A6E0(void* out, void* L, s32 i);
extern "C" void func_00116D90(void* L, f32 v);
extern "C" s32 sq_throwerror(void* L, const char* s);
extern "C" char D_007D3200[];
extern "C" s32 CQuaternionSq_SqGet(f32** self, void* L) {
    func_00119AD0(L);
    s8* t = 0;
    s32 u = 0;
    if (func_0030A710(&t, L, 2) == 0 && func_0030A6E0(&u, L, 2) == 0) goto err;
    if (t != 0) {
        s32 c = t[0];
        if (c == 0) goto err;
        if (t[1] != 0) goto err;
        u = (s8)c;
    }
    switch (u) {
    case 0:
    case 'x':
        func_00116D90(L, (*self)[0]);
        return 1;
    case 1:
    case 'y':
        func_00116D90(L, (*self)[1]);
        return 1;
    case 2:
    case 'z':
        func_00116D90(L, (*self)[2]);
        return 1;
    case 3:
    case 'w':
        func_00116D90(L, (*self)[3]);
        return 1;
    default:
        break;
    }
err:
    return sq_throwerror(L, D_007D3200);
}
/* CQuaternionSq_SqGet was func_00315D90 (address 0x00315D90); evidence: analysis/naming/names.csv */
