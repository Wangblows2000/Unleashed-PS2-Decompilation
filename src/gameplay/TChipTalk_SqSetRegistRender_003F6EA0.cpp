#include "common.h"
extern "C" char D_007F5A30[];
extern "C" s32 func_00119AD0(void* a);
extern "C" s32 sq_throwerror(void* a, void* s);
extern "C" s32 func_0030A6E0(s32* o, void* a, s32 k);
extern "C" s32 TChipTalk_SqSetRegistRender(char* self, void* a) {
    s32 t = func_00119AD0(a);
    if (t != 2 && t != 3) return sq_throwerror(a, D_007F5A30);
    if (t == 2) {
        s32 x;
        if (!func_0030A6E0(&x, a, 2)) return sq_throwerror(a, D_007F5A30);
        *(u8*)(self + 0x8C) = x != 0;
        *(s32*)(self + 0x90) = 0;
    } else {
        s32 x, y;
        if (!func_0030A6E0(&x, a, 2)) return sq_throwerror(a, D_007F5A30);
        if (!func_0030A6E0(&y, a, 3)) return sq_throwerror(a, D_007F5A30);
        s32 v = y;
        *(u8*)(self + 0x8C) = x != 0;
        *(s32*)(self + 0x90) = v;
    }
    return 0;
}
/* TChipTalk_SqSetRegistRender was func_003F6EA0 (address 0x003F6EA0); evidence: analysis/naming/names.csv */
