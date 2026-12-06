#include "common.h"
extern "C" char* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_00898140[];
extern "C" char* D_00872D88;
extern "C" s8 D_00872D50;
extern "C" char D_0087C7C0[];
extern "C" char D_00898150[];
extern "C" char D_0085AB90[];
extern "C" char D_0085ABC0[];
extern "C" char D_0084A2C0[];
extern "C" char D_007C2DE0[];
extern "C" void* __register_global_object(void*, void*, void*);
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void*, int);
extern "C" void CMessageManager_Construct(void*);
extern "C" void CMessageManager_Destruct(void*, int);
extern "C" int func_000E5540(void*, int);
extern "C" void CGameObject3D_Construct(void*, int);
extern "C" void NNMotionObject_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void func_0020EDC0(void*);
extern "C" void DisplayerBase_Construct2(void*);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001F94C0(void*);
extern "C" void* func_0067ECC8(void*, int, unsigned int);
extern "C" void func_00109F00(void*, int, void*);
extern "C" char* func_001F7DA0(int);
extern "C" char* func_000FDA10(char*, int);
extern "C" void func_000DA520(void*, void*, void*);
extern "C" void func_0020EE70(void*, void*, int);
extern "C" void func_0023AD20(void*);
extern "C" void BossLaser_RebuildCapsuleCollider(void*);
class UnkVirt_00489D50 { public: virtual void v0(); virtual void v1(); virtual void v2(int); };
static inline char* Inst1() {
    if (D_00872CD8 == 0) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            __register_global_object(D_00877120, (void*)TMainTask_Destruct, D_00898140);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
static inline char* Inst2() {
    if (D_00872D88 == 0) {
        if (!D_00872D50) {
            CMessageManager_Construct(D_0087C7C0);
            __register_global_object(D_0087C7C0, (void*)CMessageManager_Destruct, D_00898150);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    return D_00872D88;
}
#define VC(o, v) ((UnkVirt_00489D50*)(self + (o)))->v2(v)
extern "C" char* CSonicBossLaser_Construct(char* self, u8 flag, f32 x, f32 y) {
    CGameObject3D_Construct(self, func_000E5540(Inst1(), 7));
    *(void**)(self + 0x1C) = D_0085AB90;
    *(void**)(self + 0x48) = D_0085ABC0;
    *(u8*)(self + 0x50) = flag;
    NNMotionObject_Construct(self + 0x60);
    NNMotionObject_Construct(self + 0x1A0);
    NNTexList_Construct(self + 0x2E0);
    NNTexList_Construct(self + 0x2F8);
    func_0020EDC0(self + 0x310);
    func_0020EDC0(self + 0x31C);
    *(s32*)(self + 0x328) = 0;
    DisplayerBase_Construct2(self + 0x32C);
    func_001FA490(self + 0x360, D_007C2DE0);
    func_001FA490(self + 0x3A0, D_007C2DE0);
    func_001FA490(self + 0x3E0, D_007C2DE0);
    *(s32*)(self + 0x420) = -1;
    *(s32*)(self + 0x424) = 2;
    *(s32*)(self + 0x428) = 1;
    *(s32*)(self + 0x42C) = 0;
    *(s32*)(self + 0x430) = 0;
    *(s32*)(self + 0x434) = 0;
    *(s32*)(self + 0x438) = -1;
    *(s32*)(self + 0x43C) = -1;
    *(void**)(self + 0x44C) = D_0084A2C0;
    func_001F94C0(self + 0x440);
    *(f32*)(self + 0x450) = x;
    *(f32*)(self + 0x454) = y;
    *(s32*)(self + 0x478) = -1;
    *(s32*)(self + 0x47C) = 1;
    *(u8*)(self + 0x480) = 0;
    func_0067ECC8(self + 0x458, 0, 0x10);
    func_0067ECC8(self + 0x468, 1, 0x10);
    char* q = self;
    if (self) q = self + 0x20;
    func_00109F00(Inst2(), 1, q);
    if (*(u8*)(self + 0x50) == 0) {
        char* s = func_001F7DA0(0);
        VC(0x60, *(int*)(func_000FDA10(func_000FDA10(s, 0), 0) + 0x14));
        VC(0x1A0, *(int*)(func_000FDA10(func_000FDA10(s, 0), 1) + 0x14));
        func_000DA520(self + 0x2E0, self + 0x60, func_000FDA10(s, 1));
        func_000DA520(self + 0x2F8, self + 0x1A0, func_000FDA10(s, 1));
        func_0020EE70(self + 0x310, self + 0x60, *(int*)(func_000FDA10(func_000FDA10(s, 2), 0) + 0x14));
        func_0020EE70(self + 0x31C, self + 0x1A0, *(int*)(func_000FDA10(func_000FDA10(s, 2), 1) + 0x14));
        *(f32*)(self + 0x440) = 0.0f;
        *(f32*)(self + 0x444) = 0.0f;
        *(f32*)(self + 0x448) = 0.5f;
    } else {
        char* s = func_001F7DA0(0x10);
        VC(0x60, *(int*)(func_000FDA10(func_000FDA10(s, 0), 0) + 0x14));
        VC(0x1A0, *(int*)(func_000FDA10(func_000FDA10(s, 0), 0) + 0x14));
        func_000DA520(self + 0x2E0, self + 0x60, func_000FDA10(s, 1));
        func_000DA520(self + 0x2F8, self + 0x1A0, func_000FDA10(s, 1));
        func_0020EE70(self + 0x310, self + 0x60, *(int*)(func_000FDA10(func_000FDA10(s, 2), 0) + 0x14));
        func_0020EE70(self + 0x31C, self + 0x1A0, *(int*)(func_000FDA10(func_000FDA10(s, 2), 0) + 0x14));
        *(f32*)(self + 0x440) = 0.0f;
        *(f32*)(self + 0x444) = 0.0f;
        *(f32*)(self + 0x448) = 1.0f;
    }
    func_0023AD20(self);
    BossLaser_RebuildCapsuleCollider(self);
    return self;
}
/* CSonicBossLaser_Construct was func_00489D50 (address 0x00489D50); evidence: analysis/naming/names.csv */
