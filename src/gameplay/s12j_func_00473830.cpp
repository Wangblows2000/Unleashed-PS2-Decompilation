#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(void* src);
    virtual ~C_0084A2C0() {}
};
extern "C" void func_00517E30(C_0084A2C0* d, void* s);
inline C_0084A2C0::C_0084A2C0(void* src) { func_00517E30(this, src); }
struct Q { f32 a, b, c, d; };
struct B48 { int w[12]; };
struct Str { u32 w0; char pad[4]; char* data; };
struct Loc { char pad[0x14]; int v; char pad2[0x18]; };
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" void* D_00872D88;
extern "C" s8 D_00872D50;
extern "C" void* D_008737E0;
extern "C" char D_00877120[];
extern "C" char D_0087C7C0[];
extern "C" char D_00897F30[];
extern "C" char D_00897F40[];
extern "C" char D_0085A3C0[];
extern "C" char D_0085A3F0[];
extern "C" char D_0085A460[];
extern "C" char D_0084A2C0[];
extern "C" char D_007FDA00[];
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void);
extern "C" void CMessageManager_Construct(void*);
extern "C" void CMessageManager_Destruct(void);
extern "C" void func_00539F80(void*, void (*)(void), void*);
extern "C" int func_000E5540(void*, int);
extern "C" void CTransformGimmickOpt_Construct(void*, void*, int, int);
extern "C" void CStateMachineBase_Construct(void*);
extern "C" void DisplayerBase_Construct2(void*);
extern "C" void func_002F37A0(void*);
extern "C" void CVector_Construct49(void*);
extern "C" void func_001F94C0(void*);
extern "C" void func_004CC6D0(void*);
extern "C" void CNutsSonicShrineRobo_Construct(void*);
extern "C" void func_00109F00(void*, int, void*);
extern "C" void* func_001F7D20(int);
extern "C" void func_000DCC90(Str*, const char*);
extern "C" void func_000D2760(Str*, int);
extern "C" void* func_000FDA10(void*, int);
extern "C" int func_000FE040(void*, const char*);
extern "C" void func_000FE1A0(Loc*, void*);
extern "C" void func_000FD0C0(Loc*, int);
extern "C" void func_002A3540(void*, int);
extern "C" void func_00473F10(void*, void*);
extern "C" void func_00473F90(void*, void*);
extern "C" void func_00473140(void*, f32, f32, f32);
extern "C" Q func_00516E40(void*);
extern "C" void func_00473150(void*, const Q&);
extern "C" void func_00473110(void*, void*);
extern "C" void func_001FA130(void*, const C_0084A2C0&, const Q&, const C_0084A2C0&);
extern "C" void* func_000D6BD0(u32);
extern "C" void* CVector_Construct88(void*, void*);
extern "C" void* func_004CC7D0(void*);
extern "C" void func_004CC750(void*);
extern "C" void func_0067ECC8(void*, int, int);
extern "C" char* GimSonicShrineRobo_Construct(char* t, B48* src) {
    if (D_00872CD8 == 0) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00897F30);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    CTransformGimmickOpt_Construct(t, src, func_000E5540(D_00872CD8, 6), 1);
    *(void**)(t + 0x1C) = D_0085A3C0;
    *(void**)(t + 0x48) = D_0085A3F0;
    *(u8*)(t + 0x4D0) = 0;
    *(B48*)(t + 0x4D4) = *src;
    char* m = t + 0x504;
    CStateMachineBase_Construct(m);
    *(void**)m = D_0085A460;
    *(s32*)(t + 0x55C) = 0;
    *(u8*)(t + 0x568) = 0;
    *(u8*)(t + 0x569) = 0;
    *(u8*)(t + 0x56A) = 3;
    *(u8*)(t + 0x56B) = 3;
    *(u8*)(t + 0x56C) = 3;
    *(u8*)(t + 0x56E) = 0;
    DisplayerBase_Construct2(t + 0x57C);
    *(s32*)(t + 0x5AC) = 0;
    *(f32*)(t + 0x5B0) = 0.2f;
    *(s32*)(t + 0x5B4) = 0;
    *(u8*)(t + 0x5B8) = 0;
    func_002F37A0(t + 0x5BA);
    CVector_Construct49(t + 0x5C0);
    *(s32*)(t + 0x5F8) = 0;
    *(u8*)(t + 0x600) = 0;
    *(void**)(t + 0x63C) = D_0084A2C0;
    func_001F94C0(t + 0x630);
    *(s32*)(t + 0x640) = 0;
    *(s32*)(t + 0x644) = 0;
    *(s32*)(t + 0x648) = 0;
    *(u8*)(t + 0x64C) = 0;
    *(u8*)(t + 0x64D) = 0;
    *(u8*)(t + 0x64E) = 0;
    func_004CC6D0(t + 0x650);
    CNutsSonicShrineRobo_Construct(t + 0x680);
    *(s32*)(t + 0x6E8) = 0;
    D_008737E0 = t;
    char* b = t;
    if (t) b = t + 0x20;
    if (D_00872D88 == 0) {
        if (!D_00872D50) {
            CMessageManager_Construct(D_0087C7C0);
            func_00539F80(D_0087C7C0, CMessageManager_Destruct, D_00897F40);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    func_00109F00(D_00872D88, 1, b);
    void* r = func_001F7D20(0x259);
    Str str;
    func_000DCC90(&str, D_007FDA00);
    const char* cs = (str.w0 & 1) ? str.data : (char*)&str + 1;
    int idx = func_000FE040(func_000FDA10(r, 4), cs);
    if (idx >= 0) {
        Loc l;
        func_000FE1A0(&l, func_000FDA10(func_000FDA10(r, 4), idx));
        func_002A3540(t + 0x680, l.v);
        func_000FD0C0(&l, -1);
    }
    func_00473F10(t, r);
    func_00473F90(t, r);
    *(char**)(t + 0x374) = t + 0x380;
    func_000D2760(&str, -1);
    f32 f = *(f32*)(t + 0x500);
    func_00473140(t, f, f, f);
    func_00473150(t, func_00516E40(t + 0x4E8));
    func_00473110(t, t + 0x4DC);
    f32 g;
    func_001FA130(t + 0xC0, C_0084A2C0(t + 0x4DC), func_00516E40(t + 0x4E8), C_0084A2C0(g = *(f32*)(t + 0x500), g, g));
    void* p = func_000D6BD0(0xC0);
    if (p) p = CVector_Construct88(p, t);
    *(void**)(t + 0x5A8) = p;
    func_0067ECC8(t + 0x674, 0, 0xC);
    func_0067ECC8(t + 0x668, 0, 0xC);
    p = func_000D6BD0(0x300);
    if (p) p = func_004CC7D0(p);
    *(void**)(t + 0x664) = p;
    func_004CC750(t + 0x650);
    *(u8*)(t + 0x56F) = 0;
    *(u8*)(t + 0x570) = 0;
    *(u8*)(t + 0x571) = 0;
    *(u8*)(t + 0x572) = 0;
    *(u8*)(t + 0x573) = 0;
    *(u8*)(t + 0x574) = 0;
    func_0067ECC8(t + 0x575, 0, 2);
    func_0067ECC8(t + 0x577, 0, 2);
    *(f32*)(t + 0x5F4) = 100.0f;
    *(f32*)(t + 0x5F0) = 100.0f;
    *(f32*)(t + 0x560) = 420.0f;
    *(f32*)(t + 0x5FC) = 1.0f / *(f32*)(t + 0x5F4);
    func_0067ECC8(t + 0x604, -1, 0x24);
    return t;
}
/* GimSonicShrineRobo_Construct was func_00473830 (address 0x00473830); evidence: analysis/naming/names.csv */
