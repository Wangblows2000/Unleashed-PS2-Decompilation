#include "common.h"
extern "C" void* D_00872F48;
class B { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32); };
class O : public B { public: char pad[0x1C]; s32 cur; char pad2[0x90 - 0x24]; s32 f90; };
extern "C" s32 func_00201C00(...);
extern "C" void func_001ECFC0(void*, void*);
extern "C" void func_001FABB0(void*, s32);
extern "C" void func_001ECFB0(void*, void*);
extern "C" void func_00201BF0(void*, s32);
extern "C" void func_00213270(O* o, s32 s) {
    if (s != o->cur) {
        s32 t = func_00201C00();
        func_001ECFC0(D_00872F48, o);
        func_001FABB0(o, s);
        func_001ECFB0(D_00872F48, o);
        func_00201BF0(o, t);
        o->v3(o->f90);
        o->cur = s;
    }
}
