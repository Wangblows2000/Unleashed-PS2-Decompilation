#include "common.h"
extern "C" char D_00802D58[], D_00802D40[], D_00802D60[], D_00802D70[], D_00802D78[], D_00802D90[];
extern "C" void func_00217920(void*, void*);
extern "C" void func_00218A70(void*, void*, void*, int);
extern "C" void func_00218D20(void*, void*, void*, void*);
extern "C" void func_004B1E10(void*, void*);
extern "C" void func_004B58F0(void*);
extern "C" void func_004B5E80(void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void MediaViewer_OpenBaseScenes(char* s) {
    func_00217920(s + 0x1CC, D_00802D58);
    func_00217920(s + 0x1CC, D_00802D40);
    func_00217920(s + 0x1CC, D_00802D60);
    CSDLIB_RCPtr_CSDLIB_CScene a(s + 0x1CC, D_00802D58, D_00802D70);
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
    CSDLIB_RCPtr_CSDLIB_CScene b(s + 0x1CC, D_00802D40, D_00802D70);
    CSDLIB_RCPtrAbs_Construct2(&b, 0);
    CSDLIB_RCPtr_CSDLIB_CScene c(s + 0x1CC, D_00802D60, D_00802D70);
    CSDLIB_RCPtrAbs_Construct2(&c, 0);
    func_00218A70(s + 0x1CC, D_00802D40, D_00802D78, *(s16*)(s + 0x678));
    char buf[16] = {0};
    func_004B1E10(s, buf);
    func_00218D20(s + 0x1CC, D_00802D60, D_00802D90, buf);
    func_004B58F0(s);
    func_004B5E80(s);
}
/* MediaViewer_OpenBaseScenes was func_004AF880 (address 0x004AF880); evidence: analysis/naming/names.csv */
