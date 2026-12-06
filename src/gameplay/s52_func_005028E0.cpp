#include "common.h"
class UnkVirt_005028E0 { public: char pad[0x110]; virtual void v0(); virtual void v1(); virtual void v2(); };
extern "C" void CAnalysisPadBase_vfunc01(void* p);
extern "C" s32 func_0053A0B0(void* p);
extern "C" s32 func_0066E0B0(s32 a, s32 b, void* c);
extern "C" void func_00503070(void* p);
extern "C" void func_00502AF0(void* p);
extern "C" void func_00502D40(void* p);
extern "C" void CAnalysisPad_vfunc01(UnkVirt_005028E0* t) {
    char* c = (char*)t;
    CAnalysisPadBase_vfunc01(t);
    if (func_0053A0B0(c + 0x260) == 0) {
        *(s32*)(c + 0x288) = *(s32*)c;
        *(s32*)(c + 0x28C) = 0;
        if (func_0066E0B0(*(s32*)(c + 0x288), 0, c + 0x140) == 1) {
            func_00503070(t);
        }
    } else {
        func_00502AF0(t);
        func_00502D40(t);
        t->v2();
    }
}
/* CAnalysisPad_vfunc01 was func_005028E0 (address 0x005028E0); evidence: analysis/naming/names.csv */
