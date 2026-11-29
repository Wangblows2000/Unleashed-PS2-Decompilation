#include "common.h"
extern "C" void* func_00164070();
extern "C" int func_0018A7D0(void*);
extern "C" void func_00185AB0(void*, f32);
extern "C" int func_00182E50(void*);
extern "C" void func_0016E2C0(void*, int);
extern "C" f32 func_0017F480(void*);
extern "C" void func_001F9840(void*, void*, f32, f32);
extern "C" void func_001832D0(void*, void*);
extern "C" int func_0016E260(void*);
extern "C" f32 func_00184230(void*);
extern "C" void func_000DCC90(void*, int);
extern "C" void func_0016E760(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" char D_007C2DD0[];
extern "C" f32 D_008701CC;
extern "C" int D_00871B98;
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_00183250(void*);
struct Str { char b[0xC]; Str(int v) { func_000DCC90(this, v); } ~Str() { func_000D2760(this, -1); } };
struct O { char pad[0x68]; int st; };
extern "C" void func_00392E80(O* t) {
    void* s = func_00164070();
    if (!func_0018A7D0(s)) func_00185AB0(s, -1.0f);
    switch (t->st) {
    case 0:
        if (func_00182E50(s)) {
            func_0016E2C0(s, 0x47);
            t->st = 1;
        }
        break;
    case 1: {
        {
            C_0084A2C0 v = func_00183250(s);
            f32 f = func_0017F480(s);
            func_001F9840(&v, D_007C2DD0, 4.5f, f);
            func_001832D0(s, &v);
        }
        if (func_0016E260(s)) {
            if (func_00184230(s) < D_008701CC) {
                func_0016E2C0(s, 0x4B);
                t->st = 2;
            }
        }
        break;
    }
    case 2:
        if (func_0016E260(s)) {
            Str str(D_00871B98);
            func_0016E760(s, &str);
        }
        break;
    }
}
