#include "common.h"
class UnkVirtA { public: char pad[0x10]; virtual ~UnkVirtA() {} };
class UnkVirtB { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32); };
extern "C" UnkVirtB* func_000E5920();
extern "C" void func_000E5460(UnkVirtB*);
extern "C" void func_004A4B70(char* self) {
    UnkVirtA* p = *(UnkVirtA**)(self + 8);
    if (p) { delete p; *(UnkVirtA**)(self + 8) = 0; }
    if (*(int*)(self + 0xC) != 3) *(int*)(self + 0xC) = 3;
    func_000E5920()->v3(1.0f);
    func_000E5460(func_000E5920());
}
