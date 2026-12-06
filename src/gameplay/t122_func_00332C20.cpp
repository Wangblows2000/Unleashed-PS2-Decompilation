#include "common.h"
extern "C" {
extern void* D_00872F48;
extern char D_007D4FB0[], D_007D4FB8[], D_007D5060[], D_007D5070[], D_007D5040[], D_007D4FA0[], D_007D5050[];
u32 func_001EE370(void* p);
s32 func_00217440(void* a, void* b, void* c);
void func_00217920(void* a, void* b);
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
void func_000D2760(void* t, s32 f);
}
struct UnkStr {
    u32 w0; char c[4]; u32 p;
    UnkStr(const UnkStr&);
    ~UnkStr() { func_000D2760(this, -1); }
};
#define CSTR(t) ((t.w0 & 1) ? (char*)t.p : (char*)&t + 1)
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} ~CSDLIB_RCPtr_CSDLIB_CScene() { CSDLIB_RCPtrAbs_Construct2(this, 0); } virtual void v0(); char pad[0x4]; };
struct Self { char p0[0x1A4]; char m1A4[4]; };
extern "C" UnkStr func_00332800(Self* self, u32 i);
extern "C" UnkStr func_003328F0(Self* self);
inline void Arr(Self* self) {
    char* arr[4] = { D_007D5040, D_007D4FA0, D_007D5050, 0 };
    char* p;
    for (s32 j = 0; (p = arr[j]) != 0; j++) {
        if (!func_00217440(self->m1A4, p, D_007D4FB8)) {
            CSDLIB_RCPtr_CSDLIB_CScene(self->m1A4, p, D_007D4FB0);
        }
        func_00217920(self->m1A4, p);
    }
    if (func_00217440(self->m1A4, D_007D5070, 0)) {
        CSDLIB_RCPtr_CSDLIB_CScene(self->m1A4, D_007D5070, D_007D4FB0);
    }
    func_00217920(self->m1A4, D_007D5070);
}
extern "C" void func_00332C20(Self* self) {
    u32 n = func_001EE370(D_00872F48);
    for (u32 i = 0; i < n; i++) {
        UnkStr s = func_00332800(self, i);
        if (func_00217440(self->m1A4, CSTR(s), 0)) {
            CSDLIB_RCPtr_CSDLIB_CScene(self->m1A4, CSTR(s), D_007D4FB0);
        }
        func_00217920(self->m1A4, CSTR(s));
    }
    UnkStr s2 = func_003328F0(self);
    if (func_00217440(self->m1A4, D_007D5060, 0)) {
        CSDLIB_RCPtr_CSDLIB_CScene(self->m1A4, D_007D5060, CSTR(s2));
    }
    func_00217920(self->m1A4, D_007D5060);
    Arr(self);
}
