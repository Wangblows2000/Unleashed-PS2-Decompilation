#include "common.h"
extern "C" char D_007FCC90[];
extern "C" char D_007FCCE8[];
extern "C" char D_007FCD88[];
extern "C" char D_007FCDD0[];
extern "C" s32 func_00469D10(char* s);
extern "C" void func_0046A360(char* s);
extern "C" void UiCapTime_PlayAreaEggAnim(char* s);
extern "C" void UiCapTime_PlayAreaEntAnim(char* s);
extern "C" void UiCapTime_PlayAreaLaboAnim(char* s);
extern "C" void func_00469E50(char* s);
extern "C" void func_00445DB0(char* s);
extern "C" void func_00681230(char* d, const char* s);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct Fl { u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 1; u8 b6 : 1; u8 b7 : 1; };
static inline bool busy(Fl* f) {
    if (f->b6 || f->b2 || f->b3 || f->b4 || f->b5) return true;
    return false;
}
static inline void show(char* s) {
    char buf[0x28];
    func_00681230(buf, D_007FCC90);
    if (*(s32*)(s + 0x58) == 4) {
        CSDLIB_RCPtr_CSDLIB_CScene a(s + 0x24C, buf, D_007FCCE8);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    } else {
        CSDLIB_RCPtr_CSDLIB_CScene a(s + 0x24C, buf, D_007FCD88);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
}
extern "C" void func_0046CA90(char* s) {
    if (busy((Fl*)(s + 0x2C))) return;
    if (*(s32*)(s + 0x58) != 4) {
        *(s32*)(s + 0x58) = 4;
        if (func_00469D10(s)) {
            func_0046A360(s);
            UiCapTime_PlayAreaEggAnim(s);
            UiCapTime_PlayAreaEntAnim(s);
            UiCapTime_PlayAreaLaboAnim(s);
            show(s);
            func_00469E50(s);
        }
        *(s32*)(s + 0x4C) = 9;
    } else {
        ((Fl*)(s + 0x2C))->b6 = 1;
        CSDLIB_RCPtr_CSDLIB_CScene a(s + 0x24C, D_007FCC90, D_007FCDD0);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        func_00445DB0(s);
    }
}
