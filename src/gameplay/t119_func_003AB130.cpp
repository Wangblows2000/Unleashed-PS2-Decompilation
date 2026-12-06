#include "common.h"
extern "C" char D_007EFED0[];
extern "C" char D_007F0580[], D_007F05A0[], D_007F09A8[], D_007F09B8[], D_007F09C8[], D_007F09D8[], D_007F09E8[];
extern "C" char D_007F0590[], D_007F0620[], D_007EFF78[], D_007F03D8[];
extern "C" s32 D_0087F7B0[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_002178B0(void* s, void* a);
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_007EFED0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
#define PLAY(name) { CSDLIB_RCPtr_CSDLIB_CScene o(*(void**)(self + 0x87C), name); CSDLIB_RCPtrAbs_Construct2(&o, 0); }
extern "C" void func_003AB130(char* self) {
    if (D_0087F7B0[0] == 0x58) {
        PLAY(D_007F0580)
        PLAY(D_007F05A0)
        PLAY(D_007F09A8)
        PLAY(D_007F09B8)
        PLAY(D_007F09C8)
        PLAY(D_007F09D8)
        PLAY(D_007F09E8)
        func_002178B0(*(void**)(self + 0x87C), D_007F0590);
        func_002178B0(*(void**)(self + 0x87C), D_007F0620);
        PLAY(D_007EFF78)
    } else if (D_0087F7B0[0] == 0x2E) {
        PLAY(D_007F03D8)
    }
}
