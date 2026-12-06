#include "common.h"
class C_0084A2C0;
extern "C" void func_001F94C0(C_0084A2C0* v);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
class UnkVirt_004DB530 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(void* a);
};
struct N { char pad[8]; char* n8; char pad2[8]; s32 n14; };
struct CO_000FD090_000FD0C0 {
    char pad[0x1C];
    s32 n1C;
    char pad20[0x10];
    CO_000FD090_000FD0C0();
    ~CO_000FD090_000FD0C0();
};
extern "C" u8 D_0084B4B0[];
extern "C" u8 D_0084BD20[];
extern "C" u8 D_0085CDA0[];
extern "C" u8 D_0084D070[];
extern "C" u8 D_0084A2C0[];
extern "C" s32 D_0087F7BC[];
extern "C" char* D_00872CE8;
extern "C" char D_008056F0[];
extern "C" char D_00805700[];
extern "C" void CStateMachineBase_CStateBase_Construct(char* s);
extern "C" void CStateMachineBase_Construct(void* p);
extern "C" void CNutsDarkGaiaEye_Construct(void* p);
extern "C" N* func_000FDA10(void* p, s32 i);
extern "C" void func_000FE160(CO_000FD090_000FD0C0* l, N* n);
extern "C" s32 func_00681AF0(const char* s);
extern "C" s32 func_00681DD8(const char* a, const char* b, s32 n);
extern "C" void func_002A3540(void* p, s32 a);
extern "C" char* CVector_Construct90(char* self) {
    CStateMachineBase_CStateBase_Construct(self);
    *(void**)self = D_0084B4B0;
    *(void**)self = D_0084BD20;
    *(s64*)(self + 0x60) = 0;
    *(void**)self = D_0085CDA0;
    char* m = self + 0x68;
    CStateMachineBase_Construct(m);
    *(void**)m = D_0084D070;
    *(void**)(self + 0xCC) = D_0084A2C0;
    func_001F94C0((C_0084A2C0*)(self + 0xC0));
    CNutsDarkGaiaEye_Construct(self + 0xD0);
    ((UnkVirt_004DB530*)(self + 0x68))->v2(self);
    *(s32*)(self + 0x184) = D_0087F7BC[0] - 1;
    s32 k;
    s32 i;
    char* t;
    t = D_00872CE8 + 0xCC;
    CO_000FD090_000FD0C0 l;
    s32 n = *(s32*)(t + 0x1C);
    k = 0;
    for (i = 0; i < n; i++) {
        char* nm = func_000FDA10(t, i)->n8;
        if (func_00681DD8(nm, D_008056F0, func_00681AF0(D_008056F0)) == 0) {
            func_000FE160(&l, func_000FDA10(t, i));
            k = l.n1C;
            break;
        }
    }
    for (s32 j = 0; j < k; j++) {
        char* nm = func_000FDA10(&l, j)->n8;
        if (func_00681DD8(nm, D_00805700, func_00681AF0(D_00805700)) == 0) {
            func_002A3540(self + 0xD0, func_000FDA10(&l, j)->n14);
            break;
        }
    }
    return self;
}
/* CVector_Construct90 was func_004DB530 (address 0x004DB530); evidence: analysis/naming/names.csv */
