#include "common.h"
extern "C" char D_007D4FB0[];
extern "C" char D_007D4FB8[];
extern "C" int func_00217530(void* a, void* b, void* c);
extern "C" int func_00217440(void* a, void* b, void* c);
extern "C" int SendMsgScenarioStageFinishReactionEnd(void* a);
extern "C" void func_00332970(void* out, void* self, int x);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_000D2760(void* p, int f);
struct Str { u32 flags; u32 pad; char* heap; };
struct Bs { Bs(void* s, void* n) { func_002194A0(this, s, n, D_007D4FB8, 3); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* n) : Bs(s, n) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_00337EC0(char* self) {
    Str s;
    func_00332970(&s, self, *(int*)(self + 0x54));
    if (func_00217530(self + 0x1A4, (s.flags & 1) ? (void*)s.heap : (void*)((char*)&s + 1), D_007D4FB0)) {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x1A4, (s.flags & 1) ? (void*)s.heap : (void*)((char*)&s + 1));
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    if (func_00217440(self + 0x1A4, (s.flags & 1) ? (void*)s.heap : (void*)((char*)&s + 1), D_007D4FB8)) {
        if (SendMsgScenarioStageFinishReactionEnd(self)) {
            int* p = (int*)(self + 0x80);
            if (*p >= 0) *p = *p + 1;
        }
    }
    func_000D2760(&s, -1);
}
