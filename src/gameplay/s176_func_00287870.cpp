#include "common.h"
extern "C" u8 D_00850380[];
extern "C" void CSDLIB_RCPtrAbs_Construct(void*);
extern "C" void func_00286560(void*, int);
struct R {
    char b[0x10];
    R() { CSDLIB_RCPtrAbs_Construct(this); *(void**)this = D_00850380; func_00286560(this, 0); }
    R(const R&);
};
struct T { f32 x, y, z; };
extern "C" T func_00287900(void*);
extern "C" R CsdmScene_GetOrCreateNode(void*, const T&);
extern "C" R func_00287870(void* a) {
    T t = func_00287900(a);
    if (*(int*)&t.x) return CsdmScene_GetOrCreateNode(a, t);
    return R();
}

