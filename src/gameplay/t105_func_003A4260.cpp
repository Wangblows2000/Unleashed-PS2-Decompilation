#include "common.h"
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, int n);
class CSDLIB_RCPtr_CSDLIB_CScene;
extern "C" void CSDLIB_RCPtrAbs_Construct2(const CSDLIB_RCPtr_CSDLIB_CScene& p, int f);
struct Bs { Bs(void* s, const char* a, const char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs {
public:
    CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, const char* b) : Bs(s, a, b) {}
    virtual void v0();
    char pad[0x4];
};
struct CO_000DCC90_000D2760 {
    u32 w0; u32 w4; char* p;
    const char* c_str() const { return (w0 & 1) ? p : (const char*)this + 1; }
    CO_000DCC90_000D2760(const char* s);
    ~CO_000DCC90_000D2760();
};
struct Self { char p0[0x86C]; void* x86C; char p1[0xB8C - 0x870]; s32 xB8C; s32 xB90; };
extern "C" const u8 D_00871C1C __attribute__((section(".sdata")));
extern "C" char D_007F0400[];
extern "C" char D_007F0420[];
extern "C" char D_007EFED8[];
extern "C" char D_007F0448[];
extern "C" char D_007F0450[];
extern "C" void func_00217920(void* l, const char* s);
extern "C" void func_00312420(CO_000DCC90_000D2760* s, char c);
extern "C" void func_00232C20(CO_000DCC90_000D2760* s, const char* t);
extern "C" void func_003A4260(Self* o) {
    if (D_00871C1C) {
        CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(o->x86C, D_007F0400, D_007EFED8), 0);
        func_00217920(o->x86C, D_007F0400);
        CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(o->x86C, D_007F0420, D_007EFED8), 0);
        func_00217920(o->x86C, D_007F0420);
    } else {
        CO_000DCC90_000D2760 s(D_007F0448);
        func_00312420(&s, (char)(o->xB8C + '0'));
        func_00232C20(&s, D_007F0450);
        func_00312420(&s, (char)(o->xB90 + '0'));
        func_00217920(o->x86C, D_007F0400);
        func_00217920(o->x86C, D_007F0420);
        CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(o->x86C, D_007F0400, s.c_str()), 0);
        CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(o->x86C, D_007F0420, s.c_str()), 0);
    }
}
