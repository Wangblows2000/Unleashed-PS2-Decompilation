#include "common.h"
extern "C" char D_007F5928[];
extern "C" char D_007F5938[];
extern "C" char D_007F5948[];
extern "C" char D_007F5958[];
extern "C" char D_007F5960[];
extern "C" void func_00217920(void*, void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00218A70(void*, void*, void*, s32);
struct Bs { Bs(void* s, char* b) { func_002194A0(this, s, D_007F5928, b, 3); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, char* b) : Bs(s, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void TChipTalk_PlayKeyTalkScene(char* self) {
    func_00217920(self + 0x70, D_007F5928);
    if (*(int*)(self + 0xA8) == 0) {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x70, D_007F5938);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    } else {
        CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x70, D_007F5948);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
    }
    func_00218A70(self + 0x70, D_007F5928, D_007F5958, 0);
    func_00218A70(self + 0x70, D_007F5928, D_007F5960, 0);
}
/* TChipTalk_PlayKeyTalkScene was func_003F5730 (address 0x003F5730); evidence: analysis/naming/names.csv */
