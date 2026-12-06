#include "common.h"
extern "C" char D_007FA868[];
extern "C" char D_007FA878[];
extern "C" char D_007FA888[];
extern "C" char D_007FA890[];
extern "C" char D_007FA8A0[];
extern "C" char D_007FA8B0[];
extern "C" char D_007FA8C0[];
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00324900(int);
extern "C" void func_00216F00(void*);
extern "C" void func_00217140(void*);
extern "C" void func_00217220(void*);
extern "C" void func_00217920(void*, const char*);
extern "C" void func_00217990(void*, const char*, const char*);
extern "C" void func_00442640(void*);
struct Bs { Bs(void* s, const char* n) { func_002194A0(this, s, n, D_007FA8C0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* n) : Bs(s, n) {} virtual void v0(); char pad[0x4]; };
struct O { char p[0x80C]; char m[0xA44 - 0x80C]; u8 bA44; char q[5]; u8 bA4A; };
extern "C" void func_004424F0(O* self) {
    int i;
    if (self->bA44 == 0) {
        self->bA44 = 1;
        func_00324900(3);
        self->bA4A = 0;
        func_00216F00(self->m);
        func_00217140(self->m);
        func_00217220(self->m);
        const char* a[3] = { D_007FA868, D_007FA878, 0 };
        const char* n;
        for (i = 0; (n = a[i]) != 0; i++) {
            CSDLIB_RCPtr_CSDLIB_CScene l(self->m, n);
            CSDLIB_RCPtrAbs_Construct2(&l, 0);
            func_00217920(self->m, n);
        }
        const char* b[5] = { D_007FA888, D_007FA890, D_007FA8A0, D_007FA8B0, 0 };
        for (i = 0; b[i] != 0; i++) {
            func_00217990(self->m, D_007FA868, b[i]);
        }
        func_00442640(self);
    }
}
