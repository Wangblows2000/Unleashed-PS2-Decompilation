#include "common.h"
extern "C" char D_00803558[];
extern "C" char D_00803568[];
extern "C" char D_008036E8[];
extern "C" char D_00803540[];
extern "C" char D_008036D8[];
extern "C" int func_00217530(void* a, void* b, void* c);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_008036D8, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
struct Self {
    char pad0[0xCC];
    void* cc;
    u8 b0 : 1;
    u8 b1 : 1;
    u8 b2 : 1;
    char padD1[3];
    s32 d4;
    bool Busy() {
        if (b2 || b1) return true;
        return false;
    }
};
extern "C" void func_004C1E60(Self* self) {
    if (self->b0) return;
    char* names[3] = { D_00803558, D_00803568, 0 };
    for (int i = 0; names[i]; i++) {
        if (func_00217530(self->cc, names[i], D_008036E8)) self->b0 = true;
    }
    if (self->Busy()) return;
    char* s;
    for (int i = 0; (s = names[i]) != 0; i++) {
        if (func_00217530(self->cc, s, D_00803540)) {
            if (i == self->d4) {
                CSDLIB_RCPtr_CSDLIB_CScene a(self->cc, s);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
        }
    }
}
