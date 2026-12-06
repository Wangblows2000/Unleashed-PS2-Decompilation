#include "common.h"
extern "C" u8 D_008522E0[];
extern "C" u8 D_00852310[];
extern "C" u8 D_0084B520[];
extern "C" u8 D_0084B550[];
extern "C" u8 D_0084A2C0[];
extern "C" void func_000D2760(char* p, int f);
extern "C" void func_0029F480(char* p, int f);
extern "C" void func_000DF610(char* p, int f);
extern "C" void DisplayerBase_Destruct(char* p, int f);
extern "C" void func_0020EE00(char* p, int f);
extern "C" void NNTexList_Destruct(char* p, int f);
extern "C" void NNMotionObject_Destruct(char* p, int f);
extern "C" void func_002E1CD0(char* p, int f);
extern "C" void func_000D6BF0(void* p);
extern "C" void CGameObject3D_Destruct(char* p, int f);
static inline void vdt(char* p) { if (p) *(void**)(p + 0xC) = D_0084A2C0; }
static inline void impl_dt(char* p) {
    if (p) {
        func_000D2760(p + 0x1F4, -1);
        func_0029F480(p + 0x1E8, -1);
        func_000DF610(p + 0x1DC, -1);
        DisplayerBase_Destruct(p + 0x1B0, -1);
        DisplayerBase_Destruct(p + 0x184, -1);
        func_0020EE00(p + 0x178, -1);
        NNTexList_Destruct(p + 0x160, -1);
        NNMotionObject_Destruct(p + 0x20, -1);
        func_002E1CD0(p + 0x14, -1);
        func_002E1CD0(p + 0x10, -1);
        func_002E1CD0(p + 0xC, -1);
        func_000D6BF0(p);
    }
}
static inline void base_dt(char* s) {
    if (s) {
        *(void**)(s + 0x1C) = D_0084B520;
        *(void**)(s + 0x48) = D_0084B550;
        vdt(s + 0x70);
        vdt(s + 0x50);
        CGameObject3D_Destruct(s, 0);
    }
}
extern "C" char* CTransformObject_Destruct4(char* self, s16 flag) {
    if (self) {
        *(void**)(self + 0x1C) = D_008522E0;
        *(void**)(self + 0x48) = D_00852310;
        impl_dt(*(char**)(self + 0x110));
        base_dt(self);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* CTransformObject_Destruct4 was func_0029F5C0 (address 0x0029F5C0); evidence: analysis/naming/names.csv */
