#include "common.h"
extern "C" char D_007D50D0[];
extern "C" char D_007D4FB0[];
extern "C" char D_0087F7B0[];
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
    char pad0[0x70]; s32 x70; char pad74[0x26]; u8 b0 : 1; u8 b1 : 1; char pad9B[0x89]; St st;
    char pad128[0x7C]; char m1A4[4];
    bool flag() { return b1; }
};
extern "C" s32 func_002173B0(void*, const char*);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" s32 func_0010D300(void*);
extern "C" CO_000DCC90_000D2760 func_00332AC0(S*, s32);
extern "C" void func_00217920(void*, const char*);
extern "C" void func_00334610(S*);
extern "C" void func_00334A30(S*);
extern "C" void func_00334B60(S*);
extern "C" void func_003352D0(S* s) {
    switch (s->st.v) {
    case 0:
        if (func_002173B0(s->m1A4, D_007D50D0)) {
            St* p = &s->st;
            if (p->v >= 0) p->v++;
            func_002C5C30(0x1303A9, 0x10, 1, 0);
            s->x70 = func_002C5C30(0x1403A9, 0x10, 1, 0);
            s32 b = s->b1 != 0;
            if (b) {
                if (!func_0010D300(D_0087F7B0)) {
                    CO_000DCC90_000D2760 n = func_00332AC0(s, 1);
                    CSDLIB_RCPtr_CSDLIB_CScene o(s->m1A4, n.c_str());
                    CSDLIB_RCPtrAbs_Construct2(&o, 0);
                    func_00217920(s->m1A4, n.c_str());
                }
            }
        }
        break;
    case 1: func_00334610(s); break;
    case 2: func_00334A30(s); break;
    case 3: func_00334B60(s); break;
    }
}
