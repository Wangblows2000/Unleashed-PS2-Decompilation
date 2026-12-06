#include "common.h"
extern "C" u8 D_00872730;
extern "C" char D_00803520[];
extern "C" char D_00803530[];
extern "C" char D_00803540[];
extern "C" char D_00803548[];
extern "C" char D_00803558[];
extern "C" char D_00803568[];
extern "C" void LoadNcpFilesFromArchive(void* p, void* a);
extern "C" void* func_00222FE0(void* p, void* a);
extern "C" void* func_000D6BD0(int n);
extern "C" void* func_00216C70(void* p);
extern "C" void CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(void* p, int a);
extern "C" void func_00216E00(void* p, void* a);
extern "C" void func_00216F00(void* p);
extern "C" void func_00217140(void* p);
extern "C" void func_00217220(void* p);
extern "C" void func_002172B0(void* p);
extern "C" void func_004C14E0(void* p);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a) { func_002194A0(this, s, a, D_00803540, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a) : Bs(s, a) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_004C1300(char* self) {
    char* o = *(char**)(self + 4);
    char* a = o + 0xB8;
    void** slot = (void**)(o + 0xCC);
    LoadNcpFilesFromArchive(a, o + 4);
    void* p = func_000D6BD0(0x18);
    if (p) p = func_00216C70(p);
    if (*slot != p) {
        CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(*slot, 1);
        *slot = p;
    }
    void* q = *slot;
    if (q == 0) return;
    func_00216E00(q, func_00222FE0(a, D_00803520));
    func_00216F00(*slot);
    func_00217140(*slot);
    func_00217220(*slot);
    func_002172B0(*slot);
    func_004C14E0(*(void**)(self + 4));
    if (D_00872730) {
        { CSDLIB_RCPtr_CSDLIB_CScene l(*slot, D_00803530); CSDLIB_RCPtrAbs_Construct2(&l, 0); }
        { CSDLIB_RCPtr_CSDLIB_CScene l(*slot, D_00803548); CSDLIB_RCPtrAbs_Construct2(&l, 0); }
        { CSDLIB_RCPtr_CSDLIB_CScene l(*slot, D_00803558); CSDLIB_RCPtrAbs_Construct2(&l, 0); }
        { CSDLIB_RCPtr_CSDLIB_CScene l(*slot, D_00803568); CSDLIB_RCPtrAbs_Construct2(&l, 0); }
    } else {
        func_00216F00(*slot);
    }
}
