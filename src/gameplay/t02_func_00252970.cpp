#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {}
    void set(f32 a, f32 b, f32 c) { x = a; y = b; z = c; } };
struct S252970 { int on; f32 x, y, z; };
extern "C" int func_00252970(char* self, S252970* src) {
    C_0084A2C0 v;
    if (src->on) {
        v.set(src->x, src->y, src->z);
    } else {
        v.set(0.0f, 0.0f, 0.0f);
    }
    *(void**)(self + 0xC) = D_0084A2C0;
    func_001F9760(self, &v);
    return 0;
}
