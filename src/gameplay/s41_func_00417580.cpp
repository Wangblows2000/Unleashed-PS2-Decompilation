#include "common.h"
class UnkVirt_00417580 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(f32 f); virtual void v12(); virtual void v13(f32 f); };
extern "C" void func_002AEAF0(void* a, void* b);
extern "C" void func_002AEB30(void* a, void* b);
extern "C" void func_002AEB60(void* a);
extern "C" void func_002AEBC0(void* a);
extern "C" void func_00417580(char* s) {
    void* a = *(void**)(s + 0xD8);
    if (a) {
        func_002AEAF0(*(void**)(s + 0xD8), s + 0x520);
        func_002AEB30(*(void**)(s + 0xD8), s + 0x530);
        func_002AEB60(*(void**)(s + 0xD8));
        func_002AEBC0(*(void**)(s + 0xD8));
    }
    UnkVirt_00417580* v = *(UnkVirt_00417580**)(s + 0x594);
    if (v) {
        if (*(int*)(s + 0xC0)) v->v13(*(f32*)(s + 0xCC));
        else v->v11(*(f32*)(s + 0xCC));
    }
}
