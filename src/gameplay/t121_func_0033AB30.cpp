#include "common.h"
struct CD_000D2760 {
    u32 f; char* p4; char* p;
    const char* c_str() const { return (f & 1) ? p : (char*)this + 1; }
    CD_000D2760(const CD_000D2760&);
    ~CD_000D2760();
};
extern "C" char D_007D52F8[];
extern "C" char D_007D4FB0[];
extern "C" char D_007D4FB8[];
extern "C" char D_007D5060[];
extern "C" char D_007D5070[];
extern "C" char D_007D5040[];
extern "C" char D_007D4FA0[];
extern "C" char D_007D5050[];
extern "C" void* D_00872F48;
extern "C" void func_00217340(char*, const char*);
extern "C" void func_002178B0(char*, const char*);
extern "C" u32 func_001EE370(void*);
extern "C" CD_000D2760 func_00332800(char*, u32);
extern "C" CD_000D2760 func_003328F0(char*);
extern "C" void func_00217600(char*, const char*, f32);
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, const char* a, const char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, const char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
static inline void Play(void* s, const char* a, const char* b) { CSDLIB_RCPtr_CSDLIB_CScene o(s, a, b); CSDLIB_RCPtrAbs_Construct2(&o, 0); }
extern "C" void func_0033AB30(char* s) {
    func_00217340(s + 0x18C, D_007D52F8);
    func_002178B0(s + 0x18C, D_007D52F8);
    u32 n = func_001EE370(D_00872F48);
    for (u32 i = 0; i < n; i++) {
        CD_000D2760 name = func_00332800(s, i);
        Play(s + 0x1A4, name.c_str(), D_007D4FB0);
        func_00217600(s + 0x1A4, name.c_str(), 0.0f);
        func_00217340(s + 0x1A4, name.c_str());
        *(f32*)(s + i * 4 + 0xDC) = *(f32*)(s + i * 4 + 0xFC);
    }
    CD_000D2760 t = func_003328F0(s);
    Play(s + 0x1A4, D_007D5060, t.c_str());
    func_00217600(s + 0x1A4, D_007D5060, 0.0f);
    func_00217340(s + 0x1A4, D_007D5060);
    *(f32*)(s + 0x11C) = *(f32*)(s + 0x120);
    const char* tbl[] = { D_007D5040, D_007D4FA0, D_007D5050, 0 };
    for (int j = 0; tbl[j]; j++) Play(s + 0x1A4, tbl[j], D_007D4FB8);
    Play(s + 0x1A4, D_007D5070, D_007D4FB0);
    func_00217600(s + 0x1A4, D_007D5070, 0.0f);
    func_00217340(s + 0x1A4, D_007D5070);
}
