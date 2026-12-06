#include "common.h"
extern "C" void TMainTask_Destruct();
extern "C" u8 D_00898180[], D_008981D0[];
extern "C" void TMainTask_Construct(void*);
extern "C" void func_00539F80(void*, void(*)(), void*);
extern "C" void* func_000E5540(void*, int);
extern "C" void CGameObject3D_Construct(void*, void*);
extern "C" void NNMotionObject_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void DisplayerBase_Construct2(void*);
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001F94C0(void*);
extern "C" void CMessageManager_Construct(void*);
extern "C" void CMessageManager_Destruct();
extern "C" void func_00109F00(void*, int, void*);
extern "C" void* func_001F7DA0(int);
extern "C" char* func_000FDA10(void*, int);
extern "C" void func_000DA520(void*, void*, void*);
extern "C" void func_0023AD20(void*);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" s32 func_0023AD70(void*, void*, s32, void*, void*);
extern "C" void func_0023AF90(void*, int, int);
extern "C" void func_001FA500(void*, void*, void*);
extern "C" u8 D_0087C7C0[];
extern "C" u8 D_00877120[];
extern "C" u8 D_0085AC20[], D_0085AC50[], D_0084A2C0[];
extern "C" char D_007FF1E0[];
extern "C" char D_007C2DE0[];
extern "C" void* D_008722D8;
extern "C" s8 D_00872248;
extern "C" void* D_00872D88;
extern "C" s8 D_00872D50;
extern "C" void* D_00872FA4;
static inline void* G() {
    if (!D_008722D8) {
        if (!D_00872248) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00898180);
            D_00872248 = 1;
        }
        D_008722D8 = D_00877120;
    }
    return D_008722D8;
}
static inline void* H() {
    if (!D_00872D88) {
        if (!D_00872D50) {
            CMessageManager_Construct(D_0087C7C0);
            func_00539F80(D_0087C7C0, CMessageManager_Destruct, D_008981D0);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    return D_00872D88;
}
class V50 { public: virtual void v0(); virtual void v1(); virtual void v2(void*); };
struct M64 { int w[16]; };
struct L { char p[16]; L(void* s) { func_000DCC90(this, s); } ~L() { func_000D2760(this, -1); } };
struct T { char p0[0x1C]; void* v1c; char p1[0x28]; void* v48; char p2[4]; V50 o50; };
extern "C" void* CSonicBossShot_Construct(char* s, s32 a1) {
    CGameObject3D_Construct(s, func_000E5540(G(), 7));
    *(void**)(s + 0x1C) = D_0085AC20;
    *(void**)(s + 0x48) = D_0085AC50;
    NNMotionObject_Construct(s + 0x50);
    NNTexList_Construct(s + 0x190);
    *(s32*)(s + 0x1A8) = 0;
    *(s32*)(s + 0x1AC) = a1;
    DisplayerBase_Construct2(s + 0x1B0);
    func_001FA490(s + 0x1E0, D_007C2DE0);
    func_001FA490(s + 0x220, D_007C2DE0);
    *(s32*)(s + 0x260) = -1;
    *(void**)(s + 0x27C) = D_0084A2C0;
    func_001F94C0(s + 0x270);
    *(s32*)(s + 0x280) = 0;
    *(u8*)(s + 0x284) = 0;
    char* b = s;
    if (s) b = s + 0x20;
    func_00109F00(H(), 1, b);
    void* q = func_001F7DA0(0x12);
    V50* o = (V50*)(s + 0x50);
    o->v2(*(void**)(func_000FDA10(func_000FDA10(q, 0), 0) + 0x14));
    func_000DA520(s + 0x190, s + 0x50, func_000FDA10(q, 1));
    if (a1) {
        func_0023AD20(s);
        char str[16];
        M64 l40;
        func_001FA500(&l40, s + 0x1E0, s + 0x220);
        func_000DCC90(str, D_007FF1E0);
        *(s32*)(s + 0x260) = func_0023AD70(s, &str, *(s32*)(s + 0x1AC), D_00872FA4, &l40);
        func_000D2760(str, -1);
        func_0023AF90(s, *(s32*)(s + 0x260), 0);
    }
    return s;
}
