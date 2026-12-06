#include "common.h"
class CO_000DCC90_000D2760 {
public:
    u32 w0; char c[4]; u32 p;
    CO_000DCC90_000D2760(const char* s);
    ~CO_000DCC90_000D2760();
};
typedef CO_000DCC90_000D2760 Str;
struct T { char pad[0x114]; void* p114; char pad2[0x120 - 0x118]; char f120[4]; };
extern "C" char D_007AE7C0[], D_007AD7E8[];
extern f32 D_00872F28;
extern f32 D_00872F2C;
extern s8 D_00872F30;
extern f32 D_00872F34;
extern s8 D_00872F38;
extern const char* D_008710AC;
extern "C" s32 func_00184920(T*);
extern "C" void* func_0016E830(T*);
extern "C" void* __dynamic_cast(void*, s32, void*, void*, s32);
extern "C" s32 func_00176C10(void*, s32);
extern "C" s32 func_00178630(void*, s32);
extern "C" s32 func_00167510(void*, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern "C" s32 func_00190040(T*, f32*, u8*, f32);
extern "C" double func_0067A650(double);
extern "C" f32 func_00689188(double);
extern "C" s32 func_0016DF70(T*, s32);
extern "C" f32 func_00184230(T*);
extern "C" void func_0016E760(T*, Str*);
static inline f32 scale(void* p, s32 id) {
    f32 k;
    s32 a;
    f32 b;
    if (func_00167510(p, &a, &b, id)) k = b * func_00167660(a);
    else k = D_00872F28;
    return k;
}
extern "C" s32 func_001D8B80(T* t) {
    u8 flag;
    f32 out;
    if (func_00184920(t)) return 0;
    void* o = __dynamic_cast(func_0016E830(t), 0, D_007AE7C0, D_007AD7E8, 0);
    if (func_00176C10(o, 7)) return 0;
    if (func_00176C10(o, 4)) return 0;
    if (func_00178630(t->f120, 0x10)) return 0;
    if (!func_00190040(t, &out, &flag, scale(t->p114, 0x119))) goto fail;
    if (!D_00872F30) {
        D_00872F2C = func_00689188(func_0067A650(0.26179933547973633));
        D_00872F30 = 1;
    }
    if (!D_00872F38) {
        D_00872F34 = func_00689188(func_0067A650(1.65806245803833));
        D_00872F38 = 1;
    }
    if (D_00872F2C < out) goto fail;
    if (out < D_00872F34) goto fail;
    if (!func_0016DF70(t, 0x4000)) goto fail;
    {
        f32 k2 = scale(t->p114, 0xA);
        if (func_00184230(t) <= k2) goto fail;
    }
    {
        Str s(D_008710AC);
        func_0016E760(t, &s);
    }
    return 1;
fail:
    return 0;
}
