#include "common.h"
struct CO_000DCC90_000D2760 {
    u32 w0; char c[4]; char* p;
    CO_000DCC90_000D2760(char* s);
    ~CO_000DCC90_000D2760();
    char* c_str() { return (w0 & 1) ? p : (char*)this + 1; }
};
extern "C" {
void func_00312420(void* t, s8 c);
s32 func_00324B20(s32 n);
s32 func_002173B0(void* p, char* s);
s32 func_00217440(void* p, char* s, char* t);
void func_002178B0(void* p, char* s);
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
}
extern char D_007EFF68[]; extern char D_007EFF78[]; extern char D_007EFF88[];
extern char D_007EFED0[]; extern char D_007EFED8[]; extern char D_007EFEE8[];
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
static inline void run(const CSDLIB_RCPtr_CSDLIB_CScene& a) { CSDLIB_RCPtrAbs_Construct2((void*)&a, 0); }
extern "C" void func_0039F6C0(char* self) {
    if (func_00324B20(2)) return;
    for (u32 i = 0; i < 3; i++) {
        CO_000DCC90_000D2760 s(D_007EFF68);
        func_00312420(&s, (s8)(i + 0x31));
        if (func_002173B0(*(void**)(self + 0x87C), s.c_str())) {
            if (func_00217440(*(void**)(self + 0x87C), s.c_str(), D_007EFED8) ||
                func_00217440(*(void**)(self + 0x87C), s.c_str(), D_007EFEE8)) {
                run(CSDLIB_RCPtr_CSDLIB_CScene(*(void**)(self + 0x87C), s.c_str(), D_007EFEE8));
            }
        }
    }
    if (func_002173B0(*(void**)(self + 0x87C), D_007EFF78)) {
        if (func_00217440(*(void**)(self + 0x87C), D_007EFF78, D_007EFED8) ||
            func_00217440(*(void**)(self + 0x87C), D_007EFF78, D_007EFEE8)) {
            run(CSDLIB_RCPtr_CSDLIB_CScene(*(void**)(self + 0x87C), D_007EFF78, D_007EFEE8));
        } else if (func_00217440(*(void**)(self + 0x87C), D_007EFF78, D_007EFED0) ||
                   func_00217440(*(void**)(self + 0x87C), D_007EFF78, D_007EFF88)) {
            run(CSDLIB_RCPtr_CSDLIB_CScene(*(void**)(self + 0x87C), D_007EFF78, D_007EFED0));
            func_002178B0(*(void**)(self + 0x87C), D_007EFF78);
        }
    }
}
