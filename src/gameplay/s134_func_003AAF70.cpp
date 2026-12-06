#include "common.h"
extern "C" char D_007F0998[];
extern "C" char D_007F0638[];
extern "C" char D_007F0658[];
extern "C" char D_007F0988[];
extern "C" char D_007F0668[];
extern "C" char D_007EFED0[];
extern "C" char D_007EFED8[];
extern "C" void func_000DCC90(void* a, void* b);
extern "C" void BasicString_AssignCStr(void* a, void* b);
extern "C" void func_00312420(void* a, s8 c);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00217600(void* a, void* b, f32 f);
extern "C" void func_000D2760(void* a, int n);
struct Bt { Bt(void* s, void* a2, void* a3, int n) { func_002194A0(this, s, a2, a3, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bt { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a2, void* a3, int n) : Bt(s, a2, a3, n) {} virtual void v0(); char pad[4]; };
struct Str { unsigned f; char pad[4]; char* p; };
#define SP(b) (((b).f & 1) ? (b).p : (char*)&(b) + 1)
extern "C" void func_003AAF70(char* self) {
    Str buf;
    func_000DCC90(&buf, D_007F0998);
    func_00312420(&buf, *(int*)(self + 0xAF4) - *(int*)(self + 0xAF8) + 0x30);
    { CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x86C), D_007F0638, SP(buf), 1); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
    { CSDLIB_RCPtr_CSDLIB_CScene b(*(void**)(self + 0x86C), D_007F0658, SP(buf), 1); CSDLIB_RCPtrAbs_Construct2(&b, 0); }
    { CSDLIB_RCPtr_CSDLIB_CScene c(*(void**)(self + 0x86C), D_007F0988, D_007EFED0, 1); CSDLIB_RCPtrAbs_Construct2(&c, 0); }
    for (u32 i = 0; i < 6; i++) {
        BasicString_AssignCStr(&buf, D_007F0668);
        func_00312420(&buf, i + 0x31);
        { CSDLIB_RCPtr_CSDLIB_CScene d(*(void**)(self + 0x86C), SP(buf), D_007EFED8, 5); CSDLIB_RCPtrAbs_Construct2(&d, 0); }
        func_00217600(*(void**)(self + 0x86C), SP(buf), 0.0f);
    }
    func_000D2760(&buf, -1);
}
