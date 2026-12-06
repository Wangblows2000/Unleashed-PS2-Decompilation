#include "common.h"
extern "C" char D_007F58E0[];
extern "C" char D_007F5900[];
extern "C" char D_007F5920[];
extern "C" void func_00219E90(void* d, void* s, void* a, void* b);
extern "C" f32 func_00317420(void*);
extern "C" f32 func_00317410(void*);
extern "C" f32 func_00317400(void*);
extern "C" void CVectorSq_Destruct(void*, s32);
extern "C" u8 D_0084A2C0[];
struct V { f32 x, y, z; void* vp; };
struct Bs { char pad[0x8]; Bs(void* s, char* a) { func_00219E90(this, s, a, D_007F5920); } };
extern "C" s32 TChipTalk_GetInfoWinPosition(V* out, u8* obj) {
    if (*(s32*)(obj + 0xA8) == 0) {
        Bs l(obj + 0x70, D_007F58E0);
        f32 z = func_00317420(&l);
        f32 y = func_00317410(&l);
        f32 x = func_00317400(&l);
        out->vp = D_0084A2C0; out->x = x; out->y = y; out->z = z;
        CVectorSq_Destruct(&l, -1);
        return 0;
    } else {
        Bs l(obj + 0x70, D_007F5900);
        f32 z = func_00317420(&l);
        f32 y = func_00317410(&l);
        f32 x = func_00317400(&l);
        out->vp = D_0084A2C0; out->x = x; out->y = y; out->z = z;
        CVectorSq_Destruct(&l, -1);
    }
    return 0;
}
/* TChipTalk_GetInfoWinPosition was func_003F54C0 (address 0x003F54C0); evidence: analysis/naming/names.csv */
