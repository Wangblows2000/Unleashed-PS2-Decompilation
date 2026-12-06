#include "common.h"
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {}
    void set(f32 a, f32 b, f32 c) { x = a; y = b; z = c; } };
extern "C" int func_00248890(char* self, char* o) {
    CVector v;
    v.set(*(f32*)(o + 0x900) / 10.0f, *(f32*)(o + 0x904) / 10.0f, *(f32*)(o + 0x908) / 10.0f);
    *(void**)(self + 0xC) = D_0084A2C0;
    func_001F9760(self, &v);
    return 0;
}
