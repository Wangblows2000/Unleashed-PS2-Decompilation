#include "common.h"
struct S54 { u32 w[21]; };
struct F3 { f32 x, y, z; };
struct Q4 { f32 x, y, z, w; };
class C_0084A2C0;
extern "C" void func_00517E30(C_0084A2C0* v, const F3* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(const F3& s) { func_00517E30(this, &s); }
    virtual ~C_0084A2C0() {}
};
extern "C" u8 D_0085CAA0[];
extern "C" u8 D_0085CAD0[];
extern "C" u8 D_0085CB40[];
extern "C" char D_007C2DE0[];
extern "C" void* D_00872D88;
extern "C" char D_00872D50;
extern "C" char D_0087C7C0[];
extern "C" char D_008987A0[];
extern "C" void CMessageManager_Construct(void* p);
extern "C" void CMessageManager_Destruct();
extern "C" void func_00539F80(void* p, void (*f)(), void* o);
extern "C" void Enemy_Construct2(char* s, s32 a, f32 b, f32 c);
extern "C" void CStateMachineBase_Construct(void* p);
extern "C" void func_0020EDC0(void* p);
extern "C" void NNMotionObject_Construct(void* p);
extern "C" void NNTexList_Construct(void* p);
extern "C" void func_00109F00(void* p, s32 a, void* b);
extern "C" Q4 func_00516E40(const void* p);
extern "C" void func_001FA0B0(void* m, const C_0084A2C0* v);
extern "C" void func_001F9E80(void* m, const Q4* q);
extern "C" void func_00278B40(char* s, const C_0084A2C0* v);
extern "C" void func_00278BB0(char* s, const Q4* q);
extern "C" void func_001FA490(void* m, const char* s);
extern "C" void func_001FA090(void* m, f32 a, f32 b, f32 c);
extern "C" char* EnmDarkGaiaEye_Construct(char* self, S54* a) {
    Enemy_Construct2(self, 1, 1.0f, 0.0f);
    *(void**)(self + 0x1C) = D_0085CAA0;
    *(void**)(self + 0x48) = D_0085CAD0;
    *(u8*)(self + 0x590) = 0;
    *(S54*)(self + 0x594) = *a;
    char* m = self + 0x5E8;
    CStateMachineBase_Construct(m);
    *(void**)m = D_0085CB40;
    *(s32*)(self + 0x640) = 0;
    *(s32*)(self + 0x644) = 0;
    *(s32*)(self + 0x648) = 0;
    func_0020EDC0(self + 0x6D0);
    *(s32*)(self + 0x6DC) = 1;
    *(s32*)(self + 0x6E0) = 0;
    *(s32*)(self + 0x6E4) = 0;
    *(s32*)(self + 0x6E8) = 0;
    NNMotionObject_Construct(self + 0x6F0);
    NNTexList_Construct(self + 0x830);
    char* b = self;
    if (b) b = self + 0x20;
    if (D_00872D88 == 0) {
        if (D_00872D50 == 0) {
            CMessageManager_Construct(D_0087C7C0);
            func_00539F80(D_0087C7C0, CMessageManager_Destruct, D_008987A0);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    func_00109F00(D_00872D88, 7, b);
    C_0084A2C0 v(*(F3*)(self + 0x59C));
    const Q4& q = func_00516E40(self + 0x5A8);
    func_001FA0B0(self + 0x4D0, &v);
    func_001F9E80(self + 0x4D0, &q);
    func_00278B40(self, &v);
    func_00278BB0(self, &q);
    func_001FA490(self + 0x650, D_007C2DE0);
    func_001FA0B0(self + 0x650, &v);
    func_001F9E80(self + 0x650, &q);
    func_001FA490(self + 0x690, D_007C2DE0);
    func_001FA0B0(self + 0x690, &C_0084A2C0(*(F3*)(self + 0x5C8)));
    func_001F9E80(self + 0x690, &func_00516E40(self + 0x5D4));
    f32 s = *(f32*)(self + 0x5E4);
    func_001FA090(self + 0x690, s, s, s);
    return self;
}
/* EnmDarkGaiaEye_Construct was func_004D7840 (address 0x004D7840); evidence: analysis/naming/names.csv */
