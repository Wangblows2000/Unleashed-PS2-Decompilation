#include "common.h"
class UnkVirt_00112C90 { public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(f32 f);
};
extern "C" void func_00112D70(void* t, f32 f);
extern "C" void func_001140B0(void* t);
extern "C" void func_00114120(void* t);
extern "C" void func_0020EF40(void* t, f32 f, s32 a);
extern "C" void func_00112C90(char* t, f32 f) {
    func_00112D70(t, f);
    if (*(u8*)(t + 0x28) == 0) {
        func_001140B0(t);
        return;
    }
    func_00114120(t);
    s32* p = *(s32**)(t + 0x48);
    if (p) {
        if (*p == 1) *(u8*)(t + 0x2E) = 1;
        else *(u8*)(t + 0x2E) = 0;
    }
    *(s32*)(t + 0x38) = *(s32*)(t + 0x38) + 1;
    if (*(u32*)(t + 0x24) & 1) func_0020EF40(t + 0x110, 2.0f, *(s32*)(t + 0x68));
    if (*(u32*)(t + 0x24) & 2) (*(UnkVirt_00112C90**)(t + 0x70))->v11(f);
}
