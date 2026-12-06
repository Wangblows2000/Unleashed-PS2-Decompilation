#include "common.h"
extern "C" char D_007EFF30[];
extern "C" char D_007EFED8[];
extern "C" char D_007EFEE8[];
extern "C" int func_00324B20(int);
extern "C" int func_002173B0(void* a, void* b);
extern "C" int func_00217440(void* a, void* b, void* c);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_000DCC90(void* t, void* s);
extern "C" void func_00312420(void* t, s8 c);
extern "C" void func_000D2760(void* t, int f);
struct S16 { u32 w0; char c[4]; u32 p; };
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
#define CSTR(t) ((t.w0 & 1) ? (void*)t.p : (void*)((char*)&t + 1))
extern "C" void func_003B1A00(char* self) {
    if (!func_00324B20(2)) {
        unsigned i = 0;
        do {
            S16 t;
            func_000DCC90(&t, D_007EFF30);
            func_00312420(&t, (s8)(i + 0x31));
            if (func_002173B0(self + 0x7C4, CSTR(t))) {
                if ((func_00217440(self + 0x7C4, CSTR(t), D_007EFED8) || func_00217440(self + 0x7C4, CSTR(t), D_007EFEE8)) && !*(u8*)(self + 0xB88)) {
                    CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x7C4, CSTR(t), D_007EFEE8);
                    CSDLIB_RCPtrAbs_Construct2(&a, 0);
                }
            }
            func_000D2760(&t, -1);
            i++;
        } while (i < 8);
    }
}
