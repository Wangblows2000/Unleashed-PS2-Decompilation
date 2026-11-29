#include "common.h"
extern "C" char D_0084A2C0[];
extern "C" void func_00414500(void*, void*);
extern "C" void func_004145C0(void*, void*);
extern "C" void func_00414660(void*, int);
extern "C" int func_001F8300(void*, void*);
extern "C" void func_00413F20(void*);
struct L { char b30[0x40]; char b70[16]; };
extern "C" void func_00413C70(char* self, f32 dt) {
    L l;
    func_00414500(l.b70, self);
    func_004145C0(l.b30, self);
    func_00414660(self, 0);
    f32 f = *(f32*)(self + 0x284);
    if (f > 0.0f) {
        *(f32*)(self + 0x284) = f - dt;
        *(void**)(l.b70 + 0xC) = D_0084A2C0;
        return;
    }
    if (func_001F8300(l.b70, l.b30)) {
        func_00413F20(self);
        func_00414660(self, 1);
    }
    *(void**)(l.b70 + 0xC) = D_0084A2C0;
}
