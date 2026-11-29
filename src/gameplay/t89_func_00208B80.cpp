#include "common.h"
extern "C" void func_000DCC90(void*, char*);
extern "C" void func_000D2760(void*, s32);
struct CO_000DCC90_000D2760 {
    char b[0xC];
    CO_000DCC90_000D2760(char* s) { func_000DCC90(this, s); }
    ~CO_000DCC90_000D2760() { func_000D2760(this, -1); }
};
extern "C" void* func_00164070(void*);
extern "C" f32 func_00164080(void*);
extern "C" void func_0018A3D0(void*, f32, f32);
extern "C" s32 func_00182E50(void*);
extern "C" void func_0016E760(void*, const CO_000DCC90_000D2760&);
extern char* D_008712A4;
extern char* D_008712A0;
extern "C" void func_00208B80(void* o) {
    void* p = func_00164070(func_00164070(o));
    void* q = func_00164070(func_00164070(o));
    f32 t = (0.1f - func_00164080(o)) / 0.1f;
    f32 m = (1.0f < t) ? 1.0f : t;
    f32 c = (0.0f > m) ? 0.0f : m;
    func_0018A3D0(p, (1.0f - c) + 0.075f * c, -1.0f);
    if (func_00164080(o) > 0.1f) {
        func_0016E760(q, CO_000DCC90_000D2760(D_008712A4));
    } else if (func_00182E50(p)) {
        func_0016E760(q, CO_000DCC90_000D2760(D_008712A0));
    }
}
