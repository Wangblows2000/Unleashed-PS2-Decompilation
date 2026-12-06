#include "common.h"
extern "C" char D_0087F7B0[];
extern "C" char D_007EFF08[];
extern "C" char D_007F04A8[];
extern "C" char D_007F0638[];
extern "C" char D_007F0648[];
extern "C" char D_007F0658[];
extern "C" char D_007F0668[];
extern u32 D_00872F48;
extern "C" int func_0010D330(void* a);
extern "C" int func_001ED7D0(u32 a, int b, int c);
extern "C" int func_001ED970(u32 a);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_000DCC90(void* a, void* b);
extern "C" void func_00312420(void* a, s8 c);
extern "C" void func_002178B0(void* a, void* b);
extern "C" void func_000D2760(void* a, int n);
extern "C" void func_003A5E60(int a, int b);
struct Bt { Bt(void* s, void* a2, void* a3) { func_002194A0(this, s, a2, a3, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bt { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a2, void* a3) : Bt(s, a2, a3) {} virtual void v0(); char pad[4]; };
struct Str { unsigned f; char pad[4]; char* p; };
extern "C" void func_003A5CA0(u8* self) {
    Str buf;
    self[0xA47] = 0;
    if (func_0010D330(D_0087F7B0)) {
        CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x854, D_007EFF08, D_007F04A8); CSDLIB_RCPtrAbs_Construct2(&a, 0);
    } else {
        CSDLIB_RCPtr_CSDLIB_CScene a(*(void**)(self + 0x86C), D_007EFF08, D_007F04A8); CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    if (!func_001ED7D0(D_00872F48, 0, 0)) {
        CSDLIB_RCPtr_CSDLIB_CScene b(*(void**)(self + 0x86C), D_007F0638, D_007F0648); CSDLIB_RCPtrAbs_Construct2(&b, 0);
        CSDLIB_RCPtr_CSDLIB_CScene c(*(void**)(self + 0x86C), D_007F0658, D_007F0648); CSDLIB_RCPtrAbs_Construct2(&c, 0);
        for (u32 i = 0; i < 6; i++) {
            func_000DCC90(&buf, D_007F0668);
            func_00312420(&buf, i + 0x31);
            func_002178B0(*(void**)(self + 0x86C), (buf.f & 1) ? buf.p : (char*)&buf + 1);
            func_000D2760(&buf, -1);
        }
    }
    func_003A5E60(func_001ED970(D_00872F48), 0);
}
