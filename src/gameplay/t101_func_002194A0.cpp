#include "common.h"
extern "C" char D_00850390[];
extern "C" void func_00218A10(void*);
extern "C" s32 func_00286520(void*);
extern "C" void func_00216FD0(void*, void*, void*, s32);
extern "C" void CsdmRCPtr_Assign(void*, void*);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void*, s32);
extern "C" void CSDLIB_RCPtrAbs_Construct(void*);
extern "C" void func_00219640(void*, void*, s32);
extern "C" void* func_002864C0(void*);
extern "C" void func_00286E50(void*, void*);
extern "C" f32 func_00287840(void*);
extern "C" void func_00287810(void*, f32);
extern "C" void func_00287FD0(void*);
struct L { void* vp; int pad; };
extern "C" s32 func_002194A0(void** ret, void* a, void* b, void* c, s32 d) {
    L l;
    func_00218A10(&l);
    if (!func_00286520(&l)) {
        L t;
        func_00216FD0(&t, a, b, d);
        CsdmRCPtr_Assign(&l, &t);
        t.vp = D_00850390;
        CSDLIB_RCPtrAbs_Construct2(&t, 0);
    }
    if (!func_00286520(&l)) {
        CSDLIB_RCPtrAbs_Construct(ret);
        *ret = D_00850390;
        CsdmRCPtr_Assign(ret, &l);
        l.vp = D_00850390;
        CSDLIB_RCPtrAbs_Construct2(&l, 0);
        return 0;
    }
    if (!c) c = b;
    func_00219640(a, &l, d);
    func_00286E50(func_002864C0(&l), c);
    void* p = func_002864C0(&l);
    void* q = func_002864C0(&l);
    f32 v = func_00287840(p);
    func_00287810(q, v);
    func_00287FD0(func_002864C0(&l));
    CSDLIB_RCPtrAbs_Construct(ret);
    *ret = D_00850390;
    CsdmRCPtr_Assign(ret, &l);
    l.vp = D_00850390;
    CSDLIB_RCPtrAbs_Construct2(&l, 0);
    return 0;
}
