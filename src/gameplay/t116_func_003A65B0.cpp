#include "common.h"
extern "C" char D_007EFF08[];
extern "C" char D_007F04A8[];
extern "C" char D_007F0678[];
extern "C" char D_007F0688[];
extern "C" char D_007F0698[];
extern "C" char D_007F06A8[];
extern "C" char D_0087F7B0[];
extern "C" char* D_00872F48;
extern "C" void func_002194A0(void* d, int s, const char* a, const char* b, int n);
extern "C" int func_0010D330(void*);
extern "C" int func_00217440(int, const char*, const char*);
extern "C" int func_001ED7D0(char*, int, int);
extern "C" void func_003AB390(char*);
extern "C" void func_003AC430(char*);
struct Bs { Bs(int s, const char* a, const char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(int s, const char* a, const char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void CSDLIB_RCPtrAbs_Construct2(const CSDLIB_RCPtr_CSDLIB_CScene& p, int f);
static inline bool canX(char* self) {
    if (func_0010D330(D_0087F7B0)) {
        if (func_00217440((int)(self + 0x854), D_007EFF08, D_007F04A8)) return true;
    } else {
        if (func_00217440(*(int*)(self + 0x86C), D_007EFF08, D_007F04A8)) return true;
    }
    return false;
}
static inline bool can(char* self) {
    int n = *(int*)(D_00872F48 + 0x164) - 1;
    if (n != *(int*)(self + 0xA54)) {
        if (*(int*)(self + 0xA54) < n) return true;
        if (canX(self)) return true;
    }
    return false;
}
extern "C" void func_003A65B0(char* self) {
    if (!can(self)) return;
    if (!func_001ED7D0(D_00872F48, 0, 0)) {
        int n = *(int*)(D_00872F48 + 0x164) - 1;
        if (*(int*)(self + 0xA54) < n) {
            CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(*(int*)(self + 0x86C), D_007F0678, D_007F0698), 0);
        } else if (n < 0) {
            func_003AB390(self);
            *(u8*)(self + 0xA45) = 0;
        } else {
            CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(*(int*)(self + 0x86C), D_007F0678, D_007F06A8), 0);
        }
    } else {
        int n = *(int*)(D_00872F48 + 0x164) - 1;
        if (*(int*)(self + 0xA54) < n) {
            CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(*(int*)(self + 0x86C), D_007F0688, D_007F0698), 0);
        } else if (n < 0) {
            func_003AC430(self);
            *(u8*)(self + 0xA45) = 0;
        } else {
            CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(*(int*)(self + 0x86C), D_007F0688, D_007F06A8), 0);
        }
    }
}
