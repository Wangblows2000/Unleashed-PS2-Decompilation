#include "common.h"
extern "C" char D_007FA878[];
extern "C" char D_007FA868[];
extern "C" char D_007FA8C8[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00681230(char*, char*);
extern "C" s32 func_00217A50(void*, char*);
extern "C" s32 func_00217440(void*, char*, char*);
extern "C" void func_00217920(void*, char*);
extern "C" void func_003432D0(s32);
extern "C" void func_002C5C30(s32, s32, s32, s32);
extern u8 D_008736DC;
struct Bs { Bs(void* s, char* p) { func_002194A0(this, s, p, D_007FA8C8, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* p) : Bs(s, p) {} virtual void v0(); char pad[0x4]; };
struct Obj { char pad[0x264]; s32 f264; char pad268[0x5A4]; char m80C[4]; };
extern "C" void func_00442840(Obj* o) {
    char buf[0x20];
    func_00681230(buf, D_007FA878);
    if (func_00217A50(o->m80C, buf)) return;
    char* t1[2] = { D_007FA8C8, 0 };
    s32 i;
    for (i = 0; t1[i]; i++) {
        if (func_00217440(o->m80C, buf, t1[i])) return;
    }
    char* t2[3] = { D_007FA868, D_007FA878, 0 };
    char* p;
    for (i = 0; (p = t2[i]) != 0; i++) {
        CSDLIB_RCPtr_CSDLIB_CScene a(o->m80C, p);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        func_00217920(o->m80C, p);
    }
    if (D_008736DC) func_003432D0(o->f264);
    func_002C5C30(0x2403A9, 0x10, 1, 0);
}
