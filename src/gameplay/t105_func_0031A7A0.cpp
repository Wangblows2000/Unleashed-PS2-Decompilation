#include "common.h"
struct CO_000DCC90_000D2760 {
    u32 w0; u32 w4; char* p;
    CO_000DCC90_000D2760(const char* s);
    ~CO_000DCC90_000D2760();
};
struct Self { void* p0; f32* v; };
extern "C" char D_007D3468[];
extern "C" char D_007D3470[];
extern "C" char D_007D3478[];
extern "C" char D_007D3480[];
extern "C" char D_007D3488[];
extern "C" char D_007D3490[];
extern "C" s32 func_00119AD0(void* L);
extern "C" s32 func_0030A710(const char** k, void* L, s32 i);
extern "C" s32 func_00100740(CO_000DCC90_000D2760* s, const char* t);
extern "C" void func_001191F0(void* L, s32 i, f32* v);
extern "C" void func_00116D90(void* L, f32 v);
extern "C" s32 func_0031A7A0(Self* self, void* L) {
    const char* key;
    s32 n = func_00119AD0(L);
    if (func_0030A710(&key, L, 2)) {
    CO_000DCC90_000D2760 s(key);
    if (!func_00100740(&s, D_007D3468) || !func_00100740(&s, D_007D3470)) {
        f32 v = 0.0f;
        if (n >= 3) func_001191F0(L, 3, &v);
        func_00116D90(L, self->v[0] = v);
        return 1;
    }
    if (!func_00100740(&s, D_007D3478) || !func_00100740(&s, D_007D3480)) {
        f32 v = 0.0f;
        if (n >= 3) func_001191F0(L, 3, &v);
        func_00116D90(L, self->v[1] = v);
        return 1;
    }
    if (!func_00100740(&s, D_007D3488) || !func_00100740(&s, D_007D3490)) {
        f32 v = 0.0f;
        if (n >= 3) func_001191F0(L, 3, &v);
        func_00116D90(L, self->v[2] = v);
        return 1;
    }
    return -1;
    }
    return -1;
}
