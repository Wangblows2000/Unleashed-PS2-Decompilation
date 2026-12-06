#include "common.h"
extern "C" char D_007F0160[];
extern "C" char D_007F0F10[];
extern "C" char D_007F0F30[];
extern "C" char D_007F0F50[];
extern "C" char D_007F0F70[];
extern "C" char D_007F0200[];
extern "C" char D_007F0208[];
extern "C" void func_00217BD0(void*, void*, void*, float*, float*);
extern "C" void func_00217E20(void*, void*, void*, float, float);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct P { float y; float x; };
extern "C" void func_003B1420(char* self, int mode) {
    P p;
    if (mode == 1) {
        func_00217BD0(*(void**)(self + 0x870), D_007F0160, D_007F0F10, &p.x, &p.y);
        CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x870), D_007F0160, D_007F0200);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    } else {
        func_00217BD0(*(void**)(self + 0x870), D_007F0160, D_007F0F50, &p.x, &p.y);
        CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x870), D_007F0160, D_007F0208);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    func_00217E20(*(void**)(self + 0x870), D_007F0160, D_007F0F10, p.x, p.y);
    func_00217E20(*(void**)(self + 0x870), D_007F0160, D_007F0F30, p.x, p.y);
    func_00217E20(*(void**)(self + 0x870), D_007F0160, D_007F0F50, p.x, p.y);
    func_00217E20(*(void**)(self + 0x870), D_007F0160, D_007F0F70, p.x, p.y);
}
