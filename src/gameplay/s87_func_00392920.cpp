#include "common.h"
class UnkVirt_00392920 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(int); virtual void v4(); virtual void v5(); };
struct W { char b[0x40]; };
extern "C" char D_007C2DE0[];
extern "C" f32 D_008708A0;
extern "C" int D_00872F94;
extern "C" void func_001FA490(W* o, void* p);
extern "C" void func_00392A00(void* a, W* w);
extern "C" void func_00108E40(void* a, int b, f32 x, f32 y, f32 z);
extern "C" void* func_001090D0(void* a, int n);
extern "C" void func_00215630(void* a, int n);
extern "C" void func_002152F0(void* a, W* w);
extern "C" void func_00392920(char* self) {
    W w;
    func_001FA490(&w, D_007C2DE0);
    func_00392A00(self, &w);
    func_00108E40(self, *(int*)(self + 0x1B4), 1.0f, 0.5f, D_008708A0);
    func_00215630(func_001090D0(self, 0), 0);
    ((UnkVirt_00392920*)func_001090D0(self, 0))->v3(D_00872F94);
    func_002152F0(func_001090D0(self, 0), &w);
}
