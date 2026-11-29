#include "common.h"
class Vc { public: char pad[0x0]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(int); };
struct Cx { int vt; char pad[0x110]; void* f114; };
extern "C" Vc* func_00164070(void*);
extern "C" int func_0018D430(void*);
extern "C" f32 func_0016EC60(void*);
extern "C" void func_0018D420(void*, int, f32);
extern "C" int func_00167510(void*, int*, f32*, int);
extern "C" f32 func_00167660(int);
extern "C" f32 func_00184230(void*);
extern "C" void func_0016E2C0(void*, int);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_0016E590(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_00176D50(void*);
extern "C" f32 D_00872E30;
extern void* D_00870B60;
struct St { char pad[0x70]; u8 b70; u8 b71; u8 b72; };
extern "C" void func_00176E90(St* self) {
    int s1;
    Vc* s0 = func_00164070(self);
    self->b70 = 0;
    s1 = func_0018D430(s0) & 0xFF;
    func_0018D420(s0, s1, func_0016EC60(s0));
    self->b71 = s1;
    struct { u64 pp; u64 x, y; } str;
    int a; f32 b; f32 f20;
    if (func_00167510(*(void**)((char*)s0 + 0x114), &a, &b, 0x10)) f20 = b * func_00167660(a);
    else f20 = D_00872E30;
    if (func_00184230(s0) < f20) {
        self->b72 = 0;
        if (s1) func_0016E2C0(s0, 0x12); else func_0016E2C0(s0, 0xE);
    } else {
        self->b72 = 1;
        if (s1) func_0016E2C0(s0, 0x17); else func_0016E2C0(s0, 0x16);
    }
    func_000DCC90(&str.x, D_00870B60);
    func_0016E590(s0, &str.x);
    func_000D2760(&str.x, -1);
    s0->v41(2);
    func_00176D50(self);
}
