#include "common.h"
extern "C" char D_007D50E0[];
extern "C" char D_007D4FB0[];
extern "C" char D_007D5178[];
extern "C" char D_007D5180[];
extern "C" char D_0087F7B0[];
extern "C" f32 D_00871A80;
extern "C" f32 D_00871A7C;
struct CO_000DCC90_000D2760 {
    u32 unk0, unk4; char* unk8;
    CO_000DCC90_000D2760(const CO_000DCC90_000D2760&);
    ~CO_000DCC90_000D2760();
    const char* c_str() { return (unk0 & 1) ? unk8 : (char*)this + 1; }
};
extern "C" void func_002194A0(void* d, void* s, const char* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, const char* n) { func_002194A0(this, s, n, D_007D4FB0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* n) : Bs(s, n) {} virtual void v0(); char pad[0x4]; };
struct St { s32 v; void next() { if (v >= 0) v++; } };
struct S {
    char pad0[0x9A]; u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; char pad9B[0x8D]; St st;
    char pad12C[0x18]; f32 f144; f32 f148; char pad14C[0x58]; char m1A4[4];
};
extern "C" s32 func_002173B0(void*, const char*);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" s32 func_0010D300(void*);
extern "C" CO_000DCC90_000D2760 func_00332AC0(S*, s32);
extern "C" CO_000DCC90_000D2760 func_00332B70(S*, s32);
extern "C" void func_00217920(void*, const char*);
extern "C" s32 func_00333040(S*, s32);
extern "C" void func_00334D50(S*);
extern "C" f32 func_0067B530(f32, f32);
extern "C" f32 func_001EC4E0(f32);
extern "C" void func_00681230(char*, const char*, ...);
extern "C" void func_00218D20(void*, const char*, const char*, char*);
extern "C" void func_00335460(S* s) {
    if (func_0010D300(D_0087F7B0)) return;
    switch (s->st.v) {
    case 0:
        if (func_002173B0(s->m1A4, D_007D50E0)) {
            St* p = &s->st;
            if (p->v >= 0) p->v++;
            func_002C5C30(0x1303A9, 0x10, 1, 0);
            s32 b = s->b2 != 0;
            if (b) {
                if (!func_0010D300(D_0087F7B0)) {
                    CO_000DCC90_000D2760 n = func_00332AC0(s, 2);
                    CSDLIB_RCPtr_CSDLIB_CScene o(s->m1A4, n.c_str());
                    CSDLIB_RCPtrAbs_Construct2(&o, 0);
                    func_00217920(s->m1A4, n.c_str());
                }
            }
        }
        break;
    case 1: {
        for (u32 i = 0; i < 10; i++) {
            f32 e = (f32)(i + 1);
            if (s->f144 < func_0067B530(10.0f, e)) {
                s->f144 += func_001EC4E0(D_00871A7C * func_0067B530(D_00871A80, e));
                break;
            }
        }
        if (!(s->f144 < s->f148)) s->f144 = s->f148;
        char buf[0x20];
        func_00681230(buf, D_007D5178, (u32)s->f144);
        func_00218D20(s->m1A4, D_007D50E0, D_007D5180, buf);
        if (!(s->f144 < s->f148)) { St* p = &s->st; if (p->v >= 0) p->v++; }
        break;
    }
    case 2:
        if (func_00333040(s, 1)) {
            CO_000DCC90_000D2760 n = func_00332B70(s, 1);
            func_00217920(s->m1A4, n.c_str());
            CSDLIB_RCPtr_CSDLIB_CScene o(s->m1A4, n.c_str());
            CSDLIB_RCPtrAbs_Construct2(&o, 0);
            func_002C5C30(0x1503A9, 0x10, 1, 0);
        }
        { St* p = &s->st; if (p->v >= 0) p->v++; }
        break;
    case 3: func_00334D50(s); break;
    }
}
