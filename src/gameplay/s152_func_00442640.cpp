#include "common.h"
extern "C" {
extern s32 D_0087F7B0[];
extern u16 D_0087F838[];
extern u8 D_008736D8;
extern char D_007FA878[];
extern char D_007FA8C0[];
extern f32 D_0087212C, D_00872130, D_00872134, D_00872138, D_0087213C, D_00872140;
void func_003432D0(void*);
s32 func_0010D340(void*);
void func_002178B0(void*, const char*);
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
void func_00348710(void*, s32, s32, s32, f32, f32);
void func_00348E40(void*, s32, s32, f32);
void func_00348BB0(void*, s32, s32, f32);
void* func_0047D8A0();
s8 func_0047DAA0(void*);
}
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_007FA8C0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00442640(char* t) {
    func_003432D0(*(void**)(t + 0x264));
    if (D_008736D8) {
        CSDLIB_RCPtr_CSDLIB_CScene a(t + 0x80C, D_007FA878);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        func_002178B0(t + 0x80C, D_007FA878);
    }
    s32 h = 0;
    f32 k = 448.0f;
    if (func_0010D340(D_0087F7B0)) h = D_0087F838[0];
    f32 m = k * D_0087213C;
    f32 n = k * D_00872140;
    t[0xA4A] = t[0xA4A] + 1;
    func_00348710(*(void**)(t + 0x264), h, 0, 1, 256.0f, n);
    func_00348710(*(void**)(t + 0x264), h, t[0xA4A], 1, 256.0f, m);
    if (func_0047DAA0(func_0047D8A0()) == 0) {
        func_00348E40(*(void**)(t + 0x264), h, 0, D_0087212C);
        func_00348BB0(*(void**)(t + 0x264), h, 0, D_00872130);
    } else {
        func_00348E40(*(void**)(t + 0x264), h, 0, D_00872134);
        func_00348BB0(*(void**)(t + 0x264), h, 0, D_00872138);
    }
    if (func_0047DAA0(func_0047D8A0()) == 0) {
        func_00348E40(*(void**)(t + 0x264), h, t[0xA4A], D_0087212C);
        func_00348BB0(*(void**)(t + 0x264), h, t[0xA4A], D_00872130);
    } else {
        func_00348E40(*(void**)(t + 0x264), h, t[0xA4A], D_00872134);
        func_00348BB0(*(void**)(t + 0x264), h, t[0xA4A], D_00872138);
    }
}
