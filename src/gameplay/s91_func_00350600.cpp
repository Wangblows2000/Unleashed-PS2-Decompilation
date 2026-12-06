#include "common.h"
struct G91 { char pad[0x20]; int a; int b; };
class UnkVirt_00350600 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void* x); };
extern "C" G91* D_00873388;
extern "C" void* D_00872F94;
extern "C" f32 D_008708A0;
extern "C" void func_00108E40(void* self, int a, f32 f1, f32 f2, f32 f3);
extern "C" UnkVirt_00350600* func_001090D0(void* self, int i);
extern "C" UnkVirt_00350600* func_00109540(void* self, int i);
extern "C" void AddShapeCollision(void* self, int a);
extern "C" void func_002152F0(void* a, void* b);
extern "C" void func_001FE260(void* a, void* b);
extern "C" void func_00350600(char* self) {
    func_00108E40(self, D_00873388->a, 1.0f, 0.5f, D_008708A0);
    func_001090D0(self, 0)->v3(D_00872F94);
    func_002152F0(func_001090D0(self, 0), self + 0xC0);
    AddShapeCollision(self, D_00873388->b);
    func_00109540(self, 0)->v3(D_00872F94);
    func_001FE260(func_00109540(self, 0), self + 0xC0);
}
