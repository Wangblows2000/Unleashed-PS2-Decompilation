#include "common.h"
class C_0084B620 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31();
};
class UnkSPB_0016A780 {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
};
extern "C" u8 D_0084B620[];
extern "C" u8 D_0084B650[];
extern "C" u8 D_0084B500[];
extern "C" u8 D_0084B520[];
extern "C" u8 D_0084B550[];
extern "C" u8 D_0084A2C0[];
extern "C" s32 D_00872E10;
extern "C" s8 D_00872E0C;
extern "C" u8 D_0087FD50[];
extern "C" void func_000FAF80(void* p);
extern "C" void func_000F5240(void* p, int f);
extern "C" void CStateMachineBase_Destruct(void* p, int f);
extern "C" void CGameObject3D_Destruct(void* p, int f);
extern "C" void func_000D6BF0(void* p);
inline void relSP(char* sp) {
    if (sp) {
        if (sp + 4) {
            UnkSPB_0016A780* p = *(UnkSPB_0016A780**)(sp + 4);
            if (p) {
                if (--p->use == 0) {
                    p->dispose();
                    if (--p->weak == 0) p->destroy();
                }
            }
        }
    }
}
inline void dtA(char* p) { if (p) func_000F5240(p, 0); }
inline void dtB(char* p) { if (p) { *(void**)p = D_0084B500; CStateMachineBase_Destruct(p, 0); } }
extern "C" char* CTransformObject_Destruct2(char* t, s16 flag) {
    if (t) {
        *(void**)(t + 0x1C) = D_0084B620;
        *(void**)(t + 0x48) = D_0084B650;
        ((C_0084B620*)t)->v31();
        if (((u8*)t)[0x110]) {
            if (D_00872E10 > 0) {
                if (--D_00872E10 == 0) {
                    func_000FAF80(D_0087FD50);
                    D_00872E0C = 0;
                }
                t[0x110] = 0;
            }
        }
        relSP(t + 0x368);
        relSP(t + 0x360);
        dtA(t + 0x328);
        dtA(t + 0x2F0);
        dtB(t + 0x298);
        dtB(t + 0x240);
        dtA(t + 0x208);
        dtA(t + 0x1D0);
        dtB(t + 0x178);
        relSP(t + 0x170);
        if (t) {
            *(void**)(t + 0x1C) = D_0084B520;
            *(void**)(t + 0x48) = D_0084B550;
            if (t + 0x70) *(void**)(t + 0x7C) = D_0084A2C0;
            if (t + 0x50) *(void**)(t + 0x5C) = D_0084A2C0;
            CGameObject3D_Destruct(t, 0);
        }
        if (flag > 0) func_000D6BF0(t);
    }
    return t;
}
/* CTransformObject_Destruct2 was func_0016A780 (address 0x0016A780); evidence: analysis/naming/names.csv */
