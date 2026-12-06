#include "common.h"
extern "C" char* D_00816550[];
extern "C" char D_008166D8[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b, int n) { func_002194A0(this, s, a, b, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b, int n) : Bs(s, a, b, n) {} virtual void v0(); char pad[0x4]; };
struct T50E390 {
    char pad0[0x96];
    u8 st;
    char pad97[0x9E - 0x97];
    s8 b9E;
    char pad9F[0xD8 - 0x9F];
    s8 ids[4];
    char padDC[0x6B0 - 0xDC];
    char o6B0[4];
};
extern "C" s32 func_0050FCC0(T50E390*);
extern "C" s32 func_00513B90(T50E390*, s8*, s32, s32, s32, s32, s32);
extern "C" void func_00445C80(T50E390*);
extern "C" s32 func_00514570(void*, char*);
extern "C" void func_0050FBE0(T50E390*);
extern "C" s32 func_005104D0(T50E390*);
extern "C" void func_00513B40(T50E390*, s32);
extern "C" void func_005142D0(T50E390*, s32);
extern "C" void FileSelect_UpdateItemSelectMotions(T50E390*, u8);
extern "C" void func_0050E390(T50E390* s) {
    switch (s->st) {
    case 0:
        s->st++;
        break;
    case 1:
        if (!(u8)func_0050FCC0(s)) s->st++;
        break;
    case 2:
        if (func_00513B90(s, &s->b9E, 0x40, 0x80, 0, 1, 0) == 1) {
            s32 id = s->ids[s->b9E];
            func_00445C80(s);
            CSDLIB_RCPtr_CSDLIB_CScene a(s->o6B0, D_00816550[id], D_008166D8, 1);
            CSDLIB_RCPtrAbs_Construct2(&a, 0);
            s->st++;
        }
        break;
    case 3:
        if (func_00514570(s->o6B0, D_00816550[s->ids[s->b9E]])) {
            func_0050FBE0(s);
            s->st++;
        }
        break;
    case 4:
        if (!(u8)func_005104D0(s)) s->st++;
        break;
    case 5:
        switch (s->b9E) {
        case 0:
            func_00513B40(s, 1);
            func_005142D0(s, 0);
            break;
        case 1:
            func_00513B40(s, 0x18);
            break;
        }
        break;
    }
    FileSelect_UpdateItemSelectMotions(s, s->b9E);
}
