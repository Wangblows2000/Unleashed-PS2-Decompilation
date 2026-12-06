#include "common.h"
extern "C" char D_007FCBA8[];
extern f32 D_00765CD0[];
extern f32 D_00765CD4[];
extern f32 D_00765CD8[];
extern "C" void* func_00364F90();
extern "C" int func_00367270(void*, int);
extern "C" void func_00367100(void*, int, int);
extern "C" int func_00681890(void*, int);
extern "C" int func_002C5C30(int, int, int, int);
extern "C" void func_00217920(void*, void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00468400(char* t, int k, char* str) {
    if (func_00367270(func_00364F90(), k) == 2) {
        func_00367100(func_00364F90(), k, 3);
        f32 af[3];
        af[0] = D_00765CD0[0];
        af[1] = D_00765CD4[0];
        af[2] = D_00765CD8[0];
        int idx = -1;
        int i = 0;
        while (((int*)af)[i]) {
            if (func_00681890(str, ((int*)af)[i]) == 0) {
                idx = i;
                break;
            }
            i++;
        }
        if (idx >= 0) {
            if (idx == 0) {
                *(int*)(t + 0x30) = func_002C5C30(0x2804A9, 0x10, 1, 0);
            } else {
                *(int*)(t + 0x34) = func_002C5C30(0x2804A9, 0x10, 1, 0);
            }
        }
        func_00217920(t + 0x24C, str);
        CSDLIB_RCPtr_CSDLIB_CScene a(t + 0x24C, str, D_007FCBA8);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
}
