#include "common.h"
struct D3C40D0 { char pad[0x20]; void* p20; };
extern "C" D3C40D0* D_008734C8;
class UnkVirt_003C40D0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* p); };
extern "C" void func_00108E40(void* self, void* p, f32 a, f32 b, f32 c);
extern "C" void* func_001090D0(void* self, s32 a);
extern "C" void func_00215630(void* p, s32 a);
extern "C" void func_002152F0(void* p, void* q);
extern "C" void* func_001FE730(void* t, s32 n);
extern "C" void* func_001FE6E0(void* t);
extern "C" void* func_001FEE70(void* a, void* b);
struct T3C40D0 { char b[0x10]; };
extern "C" void func_003C40D0(char* self) {
    T3C40D0 t50;
    T3C40D0 t40;
    func_00108E40(self, D_008734C8->p20, 1.0f, 0.5f, 0.4f);
    func_00215630(func_001090D0(self, 0), 0);
    UnkVirt_003C40D0* o = (UnkVirt_003C40D0*)func_001090D0(self, 0);
    void* a = func_001FE730(&t50, 0x2D);
    o->v3(func_001FEE70(a, func_001FE6E0(&t40)));
    func_002152F0(func_001090D0(self, 0), self + 0xC0);
}
