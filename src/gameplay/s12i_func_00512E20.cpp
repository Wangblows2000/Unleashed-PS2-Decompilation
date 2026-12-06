#include "common.h"
extern "C" char D_00816580[];
extern "C" char D_00816728[];
extern "C" char D_00816730[];
extern "C" int D_00815EB8[];
extern "C" int D_00815ED0[];
extern "C" int D_00815F00[];
extern "C" int D_008160C8[];
extern "C" int D_00815F18[];
extern "C" int D_00815EE8[];
extern "C" int D_00816020[];
extern "C" int D_00816038[];
extern "C" int func_00217530(void* s, int id, void* k);
extern "C" void func_002194A0(void* d, void* s, int id, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_005133C0(void* self, int a, int b, int c);
extern "C" void func_005126A0(void* self, int a, u8 b);
struct Bs { Bs(void* s, int id) { func_002194A0(this, s, id, D_00816730, 3); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, int id) : Bs(s, id) {} virtual void v0(); char pad[0x4]; };
static inline void Mk(char* self, int id) { CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x6B0, id); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
extern "C" void func_00512E20(char* self, int a, int b, int c) {
    int id;
    id = D_00815EB8[0];
    if (func_00217530(self + 0x6B0, id, D_00816580)) Mk(self, id);
    id = D_00815ED0[0];
    if (func_00217530(self + 0x6B0, id, D_00816580)) Mk(self, id);
    id = D_00815F00[0];
    if (func_00217530(self + 0x6B0, id, D_00816580)) { Mk(self, id); Mk(self, D_008160C8[0]); }
    id = D_00815F18[0];
    if (func_00217530(self + 0x6B0, id, D_00816580)) Mk(self, id);
    id = D_00815EE8[0];
    if (func_00217530(self + 0x6B0, id, D_00816580)) Mk(self, id);
    int id2 = D_00816020[0];
    if (func_00217530(self + 0x6B0, id2, D_00816580)) Mk(self, id2);
    if (func_00217530(self + 0x6B0, id2, D_00816728)) { Mk(self, id2); Mk(self, D_00816038[0]); }
    id = D_00816038[0];
    if (func_00217530(self + 0x6B0, id, D_00816580)) Mk(self, id);
    if (func_00217530(self + 0x6B0, id, D_00816728)) { Mk(self, id2); Mk(self, id); }
    func_005133C0(self, a, b, c);
    func_005126A0(self, 0, (u8)(*(s8*)(self + 0x9C) + *(s8*)(self + 0x9F)));
}
