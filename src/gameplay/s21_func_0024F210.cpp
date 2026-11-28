#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" s32 func_00251620(void* s, s32 a, void* v, s32* out);
extern "C" C_0084A2C0 func_000DB420(s32 a, void* v);
struct A24F210 { s32 f0; char pad[0xC]; s32 f10; };
extern "C" s32 func_0024F210(void* s, A24F210* a) {
    C_0084A2C0 v;
    s32 t;
    if (func_00251620(s, a->f0, &v, &t) == 0) {
        func_000DB420(a->f10, &v);
        return 1;
    }
    return 0;
}
