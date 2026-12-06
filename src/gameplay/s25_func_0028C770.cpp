#include "common.h"
extern "C" void CSDLIB_RCPtrAbs_Construct(void* p);
extern "C" void func_002865A0(void* p, void* q);
extern "C" u8 D_0084A120[];
struct S25N {
    s32 a, b, c;
    void* sub[2];
    s32 z0, m1, m2, m3, m4, m5, z1, z2;
    s32 arr1[3]; s32 arr2[3];
};
extern "C" S25N* func_0028C770(S25N* t) {
    t->a = 0; t->b = 0; t->c = 0;
    void** s = t->sub;
    CSDLIB_RCPtrAbs_Construct(s);
    *s = D_0084A120;
    func_002865A0(s, 0);
    t->z0 = 0;
    t->m1 = -1; t->m2 = -1; t->m3 = -1; t->m4 = -1; t->m5 = -1;
    t->z1 = 0; t->z2 = 0;
    for (int n = 0; n < 3; n++) { t->arr2[n] = 0; t->arr1[n] = 0; }
    return t;
}
