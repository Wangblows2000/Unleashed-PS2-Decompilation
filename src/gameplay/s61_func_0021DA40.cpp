#include "common.h"
extern "C" void CSDLIB_RCPtrAbs_Construct(void* d);
extern "C" void func_002865A0(void* d, int f);
extern "C" void CsdmRCPtr_Assign(void* d, void* s);
extern "C" int func_00286520(void* p);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void* func_002864C0(void* p);
extern "C" void func_00287870(void* d, void* s, void* t);
extern "C" void HeapStack_Push(int n);
extern "C" void HeapStack_Pop(void);
extern "C" void func_00282910(void* a, void* b);
extern "C" u8 D_00850380[];
struct Loc { void* vp; int p; };
extern "C" void func_0021DA40(void* self, void* o, void* u) {
    Loc a;
    CSDLIB_RCPtrAbs_Construct(&a);
    a.vp = D_00850380;
    func_002865A0(&a, 0);
    {
        Loc b;
        func_00287870(&b, func_002864C0(self), o);
        CsdmRCPtr_Assign(&a, &b);
        b.vp = D_00850380;
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
    }
    if (!func_00286520(&a)) {
        a.vp = D_00850380;
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        return;
    }
    HeapStack_Push(4);
    func_00282910(func_002864C0(&a), u);
    HeapStack_Pop();
    a.vp = D_00850380;
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
}
