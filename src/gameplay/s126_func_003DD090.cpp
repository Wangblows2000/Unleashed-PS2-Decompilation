#include "common.h"
struct V16 { char b[16]; };
extern f32 D_00871EC4;
extern f32 D_00870108;
extern s32 D_00871EC0;
extern "C" void* func_00170A40(void*);
extern "C" f32 func_0017F480(void*);
extern "C" void func_001873A0(void*, f32, f32);
extern "C" void func_001F94C0(void*);
extern "C" void func_001699C0(void*, void*);
extern "C" void func_00170A50(void*, void*, int, f32, f32, f32, f32);
extern "C" int func_00182E50(void*);
extern "C" int func_001856C0(void*, int);
extern "C" void func_000DCC90(void*, int);
extern "C" void func_0016E580(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" void func_00261160(void*);
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" void func_003DD090(void* t) {
    V16 a;
    V16 b;
    void* s = func_00170A40(t);
    func_001873A0(s, func_0017F480(s), D_00870108);
    C_0084A2C0 v;
    func_001699C0(t, &v);
    f32 w = func_0017F480(s);
    func_00170A50(t, &v, 0, D_00871EC4, 360.0f, 0.0f, w);
    if (func_00182E50(s)) {
        func_000DCC90(&a, D_00871EC0);
        func_0016E580(s, &a);
        func_000D2760(&a, -1);
    }
    if (!func_001856C0(s, 0x23)) {
        func_000DCC90(&b, D_00871EC0);
        func_0016E580(s, &b);
        func_000D2760(&b, -1);
    }
    func_00261160(t);
}
