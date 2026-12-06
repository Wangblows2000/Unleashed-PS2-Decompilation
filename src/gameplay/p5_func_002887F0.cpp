#include "common.h"
extern "C" void CSDLIB_RCPtrAbs_Construct(void* p);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void CsdmRCPtr_Assign(void* p, const void* o);
extern "C" u8 D_00850390[];
struct RC {
    void* vt;
    s32 x;
    RC(const RC& o) { RC* s = this; CSDLIB_RCPtrAbs_Construct(s); s->vt = D_00850390; CsdmRCPtr_Assign(s, &o); }
    ~RC() { vt = D_00850390; CSDLIB_RCPtrAbs_Construct2(this, 0); }
};
struct Pair {
    u32 first;
    RC second;
    Pair(u32 a, const RC& b) : first(a), second(b) {}
};
struct Res { s32 a, b; };
extern "C" void* func_002864C0(const RC* p);
extern "C" u32 func_00286CE0(void* p);
extern "C" Res func_002888D0(void* t, const Pair& v);
extern "C" void func_002887F0(void* t, const RC* r) {
    func_002888D0(t, (Pair)Pair(func_00286CE0(func_002864C0(r)), *r));
}
