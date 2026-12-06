#include "common.h"
extern "C" {
void func_000D2760(void* t, int f);
s32 func_0010D300(void* p);
s32 func_00217440(void* p, const char* a, const char* b);
void func_00217920(void* p, const char* s);
void func_002194A0(void* d, void* s, const char* a, const char* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
void func_00335C30(void* self);
extern char D_0087F7B0[];
extern char D_007D4FB8[];
extern char D_007D4FB0[];
}
struct Str {
    u32 w0;
    char c[4];
    char* p;
    const char* c_str() const { return (w0 & 1) ? p : (const char*)this + 1; }
    Str(const Str&);
    ~Str() { func_000D2760(this, -1); }
};
struct Bs { Bs(void* s, const char* a, const char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, const char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
static inline void run(const CSDLIB_RCPtr_CSDLIB_CScene& a) { CSDLIB_RCPtrAbs_Construct2((void*)&a, 0); }
struct Cnt { s32 n; };
struct Obj338070 {
    char pad0[0x5C];
    void* p5C;
    char pad60[0x70 - 0x60];
    s32 f70;
    char pad74[0x80 - 0x74];
    Cnt c80;
    char pad84[0x1BC - 0x84];
    char scene[4];
};
extern "C" Str func_00332790(Obj338070* self, u32 i);
extern "C" void func_00338070(Obj338070* self) {
    if (func_0010D300(D_0087F7B0)) {
        if (self->p5C) {
            for (u32 i = 0; i < 3; i++) {
                Str s = func_00332790(self, i);
                if (!func_00217440(self->scene, s.c_str(), D_007D4FB8)) {
                    run(CSDLIB_RCPtr_CSDLIB_CScene(self->scene, s.c_str(), D_007D4FB0));
                }
                if (i == 1) func_00217920(self->scene, s.c_str());
            }
        }
    } else {
        func_00335C30(self);
    }
    self->f70 = -1;
    Cnt& c = self->c80;
    if (c.n >= 0) c.n++;
}
