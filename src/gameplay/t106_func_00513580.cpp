#include "common.h"
extern "C" char* D_00816550[];
extern "C" char D_00816580[];
extern "C" char D_00816730[];
extern "C" char D_00816728[];
extern "C" char D_008166D8[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" s32 func_00217530(void*, void*, void*);
extern "C" s32 func_00217440(void*, void*, void*);
struct Bs { Bs(void* s, void* a, void* b, int n) { func_002194A0(this, s, a, b, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b, int n) : Bs(s, a, b, n) {} virtual void v0(); char pad[0x4]; };
struct T513580 { char pad0[0xD8]; s8 ids[4]; char padDC[0x6B0 - 0xDC]; char o6B0[4]; };
extern "C" void FileSelect_UpdateItemSelectMotions(T513580* s, u8 sel) {
    for (u32 i = 0; i < 4; i++) {
        if (s->ids[i] == -1) continue;
        char* name = D_00816550[s->ids[i]];
        if (func_00217530(s->o6B0, name, D_00816580)) {
            CSDLIB_RCPtr_CSDLIB_CScene a(s->o6B0, name, D_00816730, 3);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
        if (func_00217440(s->o6B0, name, D_00816730) && i == sel) {
            CSDLIB_RCPtr_CSDLIB_CScene a(s->o6B0, name, D_00816728, 1);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
        if (func_00217530(s->o6B0, name, D_00816728) && i != sel) {
            CSDLIB_RCPtr_CSDLIB_CScene a(s->o6B0, name, D_00816730, 1);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
        if (func_00217530(s->o6B0, name, D_008166D8)) {
            CSDLIB_RCPtr_CSDLIB_CScene a(s->o6B0, name, D_00816730, 3);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
        }
    }
}
/* FileSelect_UpdateItemSelectMotions was func_00513580 (address 0x00513580); evidence: analysis/naming/names.csv */
