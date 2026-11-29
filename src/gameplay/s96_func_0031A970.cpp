#include "common.h"
extern "C" s32 func_00119AD0(void* L);
extern "C" s32 func_0030A710(void* out, void* L, s32 i);
extern "C" void func_000DCC90(void* s, s32 t);
extern "C" s32 func_00100740(void* s, const char* k);
extern "C" void func_00116D90(void* L, f32 v);
extern "C" void func_000D2760(void* s, s32 f);
extern "C" char D_007D3468[];
extern "C" char D_007D3470[];
extern "C" char D_007D3478[];
extern "C" char D_007D3480[];
extern "C" char D_007D3488[];
extern "C" char D_007D3490[];
extern "C" s32 func_0031A970(s32* self, void* L) {
    char s[12];
    s32 t;
    func_00119AD0(L);
    if (func_0030A710(&t, L, 2) != 0) {
    func_000DCC90(s, t);
    if (func_00100740(s, D_007D3468) == 0 || func_00100740(s, D_007D3470) == 0) {
        func_00116D90(L, *(f32*)(self[1] + 0));
        func_000D2760(s, -1);
        return 1;
    } else if (func_00100740(s, D_007D3478) == 0 || func_00100740(s, D_007D3480) == 0) {
        func_00116D90(L, *(f32*)(self[1] + 4));
        func_000D2760(s, -1);
        return 1;
    } else if (func_00100740(s, D_007D3488) == 0 || func_00100740(s, D_007D3490) == 0) {
        func_00116D90(L, *(f32*)(self[1] + 8));
        func_000D2760(s, -1);
        return 1;
    }
    func_000D2760(s, -1);
    }
    return -1;
}
