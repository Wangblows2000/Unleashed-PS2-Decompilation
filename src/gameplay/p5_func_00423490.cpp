#include "common.h"
extern "C" {
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
void func_0010D210(void* p, int n);
}
extern "C" char D_0087F7B0[];
extern "C" char D_007F8720[];
extern "C" char D_007F8730[];
extern "C" char D_007F8740[];
extern "C" const u8 D_00872034 __attribute__((section(".sdata")));
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
static inline void run(const CSDLIB_RCPtr_CSDLIB_CScene& a) { CSDLIB_RCPtrAbs_Construct2((void*)&a, 0); }
struct I423490 { char pad[0x68]; void* x68; };
struct O423490 {
    char pad0[4];
    u8 b0 : 1;
    u8 b1 : 1;
    char pad5[3];
    s32 x8;
    char padC[4];
    s32 x10;
    char pad14[4];
    I423490* x18;
};
extern "C" void func_00423490(O423490* self) {
    if (self->x8 < 0) return;
    if (self->b0) return;
    if (self->x8 == 0) {
        run(CSDLIB_RCPtr_CSDLIB_CScene(self->x18->x68, D_007F8720, D_007F8740));
        func_0010D210(D_0087F7B0, 0x12);
    } else {
        run(CSDLIB_RCPtr_CSDLIB_CScene(self->x18->x68, D_007F8730, D_007F8740));
        func_0010D210(D_0087F7B0, 0x3C);
    }
    self->x10 = 0;
    self->b0 = 1;
    if (D_00872034) self->b1 = 1;
}
