#include "common.h"
struct T { char pad[0xB0]; int fB0; };
extern "C" u8 D_00850390[];
extern "C" void CsdmProject_GetSceneByKey(void* d, void* p, int a);
extern "C" int func_00286520(void* a);
extern "C" T* func_002864C0(void* a);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct L {
    void* vt;
    char pad[4];
    L(void* p, int a) { CsdmProject_GetSceneByKey(this, p, a); }
    bool atEnd() { return !(func_00286520(this) != 0); }
    ~L() { vt = D_00850390; CSDLIB_RCPtrAbs_Construct2(this, 0); }
};
struct S { void* f0; };
extern "C" bool func_002173B0(S* s, int a) {
    if (s->f0 != 0) {
        L o(s->f0, a);
        bool r = true;
        if (!o.atEnd()) {
            if (func_002864C0(&o)->fB0 == 0) r = false;
        }
        return r;
    }
    return true;
}
