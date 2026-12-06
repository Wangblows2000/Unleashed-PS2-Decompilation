#include "common.h"
extern "C" char D_007D4FB0[];
extern "C" void SendMsgScenarioStageFinishAction(void* a, int b);
extern "C" void func_002C5C30(int a, int b, int c, int d);
extern "C" void func_00332970(void* out, void* self, int x);
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_000D2760(void* p, int f);
struct Str { u32 flags; u32 pad; char* heap; };
struct Bs { Bs(void* s, void* n) { func_002194A0(this, s, n, D_007D4FB0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* n) : Bs(s, n) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00337DF0(char* self) {
    SendMsgScenarioStageFinishAction(self, *(int*)(self + 0x54));
    func_002C5C30(0x1703A9, 0x10, 1, 0);
    Str s;
    func_00332970(&s, self, *(int*)(self + 0x54));
    func_00217920(self + 0x1A4, (s.flags & 1) ? (void*)s.heap : (void*)((char*)&s + 1));
    {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x1A4, (s.flags & 1) ? (void*)s.heap : (void*)((char*)&s + 1));
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    func_000D2760(&s, -1);
    int* p = (int*)(self + 0x80);
    if (*p >= 0) *p = *p + 1;
}
