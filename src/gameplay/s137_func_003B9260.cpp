#include "common.h"
extern "C" char D_007F1AC0[], D_007F1AD0[], D_007F1AE0[], D_007F18D0[], D_007F1B08[], D_007F1AF8[], D_007F1AF0[], D_007F18F0[];
extern f32 D_00871CE4;
extern void* D_00872F48;
extern "C" int func_001ED7D0(void*, int, int);
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_003B9100(void*);
extern "C" void func_003B9660(void*);
extern "C" void func_002180B0(void*, char*, char*, f32*, f32*);
extern "C" void func_00217F80(void*, char*, char*, f32, f32);
extern "C" void func_00681230(void*, char*, char*, int);
extern "C" void func_002191E0(void*, char*, f32, f32, f32, f32);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003B9260(char* self) {
    char* a1[4] = {D_007F1AC0, D_007F1AD0, D_007F1AE0, 0};
    char* s1;
    int i = 0;
    while ((s1 = a1[i])) {
        CSDLIB_RCPtr_CSDLIB_CScene t(self + 0x3A8, s1, D_007F18D0);
        CSDLIB_RCPtrAbs_Construct2(&t, 0);
        func_00217920(self + 0x3A8, s1);
        i++;
    }
    if (!func_001ED7D0(D_00872F48, 0, 0)) {
        CSDLIB_RCPtr_CSDLIB_CScene t(self + 0x3A8, D_007F1AC0, D_007F18D0);
        CSDLIB_RCPtrAbs_Construct2(&t, 0);
    } else {
        CSDLIB_RCPtr_CSDLIB_CScene t(self + 0x3A8, D_007F1AC0, D_007F1B08);
        CSDLIB_RCPtrAbs_Construct2(&t, 0);
    }
    func_003B9100(self);
    char* a2[3] = {D_007F1AD0, D_007F1AE0, 0};
    for (int i = 0; a2[i]; i++) {
        f32 x, y;
        func_002180B0(self + 0x3A8, a2[i], D_007F1AF8, &x, &y);
        func_00217F80(self + 0x3A8, a2[i], D_007F1AF8, x, 448.0f * D_00871CE4);
    }
    func_003B9660(self);
    for (unsigned i = 0; i < 3; i++) {
        char buf[0x20];
        func_00681230(buf, D_007F1AF0, D_007F18F0, i + 1);
        func_002191E0(*(void**)(self + 0x874), buf, 1.0f, 1.0f, 1.0f, 0.0f);
    }
    *(int*)(self + 0xD24) = 1;
    *(u8*)(self + 0xD2E) = 1;
    *(u8*)(self + 0xD2D) = 0;
}
