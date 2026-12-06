#include "common.h"
extern "C" char D_00874C40[];
extern "C" char D_00897AE0[];
extern "C" void* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" u8 D_008736E0;
extern "C" s32 D_0087F7B0[];
extern "C" char D_007FA868[];
extern "C" char D_007FA8C0[];
extern "C" char D_007FA8C8[];
extern "C" char D_007FA978[];
extern "C" void func_000E1670(void* p);
extern "C" void func_000E16E0(void* p);
extern "C" void func_00539F80(void* o, void* d, void* c);
struct P1 { char pad[8]; u32 fl; };
extern "C" P1* func_000E19A0(void* p);
extern "C" void func_00442980(void* self);
extern "C" void func_00681230(char* d, const char* s);
extern "C" f32 func_002181F0(void* p, char* s);
extern "C" f32 func_00218290(void* p, char* s);
extern "C" int func_00217440(void* p, char* s, const char* t);
extern "C" int func_002173B0(void* p, char* s);
extern "C" void func_00218350(void* p, char* s, int n);
extern "C" void func_003448A0(void* p, int v, f32 f);
extern "C" void func_00343AC0(void* p, f32 f);
extern "C" void func_003249B0(int n);
extern "C" int func_00445200(void* self);
extern "C" int func_0010D340(void* p);
extern "C" void func_00216E70(void* p);
extern "C" int func_003ADD20(void* self);
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, const char* a, const char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public:
    CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, const char* b) : Bs(s, a, b) {}
    ~CSDLIB_RCPtr_CSDLIB_CScene() { CSDLIB_RCPtrAbs_Construct2(this, 0); }
    virtual void v0(); char pad[0x4]; };
struct R { char pad[4]; u16 h4; };
static inline void* g1() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_00897AE0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
static inline void play(char* self, int i, f32 r) {
    if (!D_008736E0) {
        if (*(void**)(self + 0x264)) func_003448A0(*(void**)(self + 0x264), i, r);
    } else {
        if (*(void**)(self + 0x264)) func_00343AC0(*(void**)(self + 0x264), r);
    }
}
extern "C" void func_00442D80(char* self) {
    if (!*(u8*)(self + 0xA44)) return;
    if (func_000E19A0(g1())->fl & 1) func_00442980(self);
    const char* n[2] = { D_007FA868, 0 };
    for (int i = 0; n[i]; i++) {
        char buf[0x20];
        func_00681230(buf, n[i]);
        f32 a = func_002181F0(self + 0x80C, buf);
        f32 b = func_00218290(self + 0x80C, buf);
        if (func_00217440(self + 0x80C, buf, D_007FA8C0)) {
            if (b > 0.0f) { f32 r = a / b; play(self, i, r); }
            if (func_002173B0(self + 0x80C, buf)) {
                CSDLIB_RCPtr_CSDLIB_CScene(self + 0x80C, buf, D_007FA978);
            }
        } else if (func_00217440(self + 0x80C, buf, D_007FA8C8)) {
            if (b > 0.0f) { f32 r = 1.0f - a / b; play(self, i, r); }
            if (func_002173B0(self + 0x80C, buf)) {
                func_00218350(self + 0x80C, buf, 0);
                if (i == 0) {
                    *(u8*)(self + 0xA44) = 0;
                    func_003249B0(3);
                    if (D_0087F7B0[0] == 0x2E && func_00445200(self)) {
                        if (!func_0010D340(D_0087F7B0)) func_00216E70(self + 0x80C);
                        if (func_003ADD20(self)) func_00216E70(self + 0x2C0);
                        func_00216E70(self + 0x824);
                        R* p = *(R**)(self + 0x31C);
                        if (p) { p->h4 |= 1; *(R**)(self + 0x31C) = 0; }
                        *(u8*)(self + 0xA43) = 1;
                        *(u8*)(self + 0xA7D) = 5;
                    }
                    R* q = *(R**)(self + 0x264);
                    if (q) { q->h4 |= 1; *(R**)(self + 0x264) = 0; }
                }
            }
        } else {
            play(self, i, 1.0f);
        }
    }
}
