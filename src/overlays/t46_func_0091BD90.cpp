#include "common.h"
struct H { char pad[4]; s16 sz; };
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(void* a); ~CO_008D2510_008D3660(); };
extern "C" u8 D_00865490[];
extern "C" u8 D_008654C0[];
extern "C" void* D_00872F58;
extern "C" void* D_00872FA4;
extern "C" u8 D_00944820[];
extern "C" void* D_00872CD8;
extern "C" s8 D_00873FAC;
extern "C" u8 D_009484D0[];
extern "C" u8 D_009489A0[];
extern "C" void* D_00872D88;
extern "C" s8 D_00873F8C;
extern "C" u8 D_00948130[];
extern "C" u8 D_009489B0[];
extern "C" void* D_00873234;
extern "C" s8 D_00873F90;
extern "C" u8 D_00948170[];
extern "C" u8 D_009489C0[];
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct(void* p, s32 a);
extern "C" void CMessageManager_Construct(void* p);
extern "C" void CMessageManager_Destruct(void* p, s32 a);
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400(void* p, s32 a);
extern "C" void func_00539F80(void* o, void* d, void* r);
extern "C" void* func_000E5540(void* m, s32 a);
extern "C" void CGameObject3D_Construct(void* s, void* a);
extern "C" void func_001FA490(void* d, const void* s);
extern "C" void func_00109F00(void* m, s32 a, void* b);
extern "C" H* func_00552A30(void* h, int sz, int tag);
extern "C" H* hkpSphereShape_Construct(H* p, f32 r);
extern "C" void func_0023AD20(void* s);
extern "C" s32 func_0023AD70(void* s, CO_008D2510_008D3660* c, H* h, void* f, void* m);
extern "C" s32 func_002AF780(void* m, s32 a, void* b, s32 c, s32 d);
inline void* GetMgr1() {
    if (D_00872CD8 == 0) {
        if (D_00873FAC == 0) {
            TMainTask_Construct(D_009484D0);
            func_00539F80(D_009484D0, (void*)TMainTask_Destruct, D_009489A0);
            D_00873FAC = 1;
        }
        D_00872CD8 = D_009484D0;
    }
    return D_00872CD8;
}
inline void* GetMgr2() {
    if (D_00872D88 == 0) {
        if (D_00873F8C == 0) {
            CMessageManager_Construct(D_00948130);
            func_00539F80(D_00948130, (void*)CMessageManager_Destruct, D_009489B0);
            D_00873F8C = 1;
        }
        D_00872D88 = D_00948130;
    }
    return D_00872D88;
}
inline void* GetMgr3() {
    if (D_00873234 == 0) {
        if (D_00873F90 == 0) {
            func_002AF3C0(D_00948170);
            func_00539F80(D_00948170, (void*)func_002AF400, D_009489C0);
            D_00873F90 = 1;
        }
        D_00873234 = D_00948170;
    }
    return D_00873234;
}
extern "C" u8* EnmAirChaserMissileExplode_Construct_ENM_DAY(u8* self, void* m) {
    CGameObject3D_Construct(self, func_000E5540(GetMgr1(), 7));
    *(void**)(self + 0x1C) = D_00865490;
    *(void**)(self + 0x48) = D_008654C0;
    func_001FA490(self + 0x50, m);
    *(H**)(self + 0x90) = 0;
    *(u8*)(self + 0x9C) = 0;
    u8* b = self;
    if (self) b = self + 0x20;
    func_00109F00(GetMgr2(), 1, b);
    H* u = func_00552A30(D_00872F58, 0x20, 0x26);
    u->sz = 0x20;
    if (u) u = hkpSphereShape_Construct(u, 1.0f);
    *(H**)(self + 0x90) = u;
    func_0023AD20(self);
    {
        CO_008D2510_008D3660 co(D_00944820);
        func_0023AD70(self, &co, *(H**)(self + 0x90), D_00872FA4, self + 0x50);
    }
    *(s32*)(self + 0x94) = func_002AF780(GetMgr3(), 1, self + 0x50, 0, 1);
    *(s32*)(self + 0x98) = 10;
    return self;
}
