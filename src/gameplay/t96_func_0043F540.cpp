#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" char* D_00872CE8;
extern "C" void* func_00170A40(char*);
extern "C" void func_00440080(char*, f32*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*);
extern "C" void func_001E6D10(void*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*, f32);
extern "C" f32* func_0016EF40(void*);
extern "C" void func_0043F6B0(char*, char*, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*, s32);
extern "C" void func_0043FC20(char*, char*, char*, f32);
extern "C" void func_0043F540(char* self) {
    void* o = func_00170A40(self);
    if (*(s32*)(D_00872CE8 + 0x6F8)) {
        f32 t;
        C_0084A2C0 a;
        C_0084A2C0 b;
        C_0084A2C0 c;
        func_00440080(self, &t, &a, &b, &c);
        func_001E6D10(o, &a, &b, &c, t);
        f32 v = *(f32*)(self + 0x260) - *func_0016EF40(o);
        *(f32*)(self + 0x260) = v;
        if (v <= 0.0f) {
            func_0043F6B0(self, self + 0xE0, &a, &b, &c, 1);
            *(f32*)(self + 0x260) = 0.0f;
        } else {
            func_0043F6B0(self, self + 0xE0, &a, &b, &c, 0);
            func_0043F6B0(self, self + 0x1A0, &a, &b, &c, 0);
            func_0043FC20(self, self + 0xE0, self + 0x1A0, 1.0f - *(f32*)(self + 0x260) / *(f32*)(self + 0x264));
        }
    }
}
