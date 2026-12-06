#include "common.h"
extern "C" void func_00285400(void* d);
extern "C" s32 func_00286520(void* p);
extern "C" void* func_002864C0(void* p);
extern "C" void func_00286CF0(void* p, s32 f);
extern "C" void func_00286410(void* p);
extern "C" void CsdmRCPtr_Assign(void* p, void* q);
extern "C" void func_00286430(void* p, s32 f);
extern "C" u8 D_00850390[];
struct Bs { void* pad[2]; Bs() { func_00285400(this); } };
extern "C" s32 func_002842C0(void** t) {
    Bs l;
    if (func_00286520(&l)) {
        func_00286CF0(func_002864C0(&l), 0);
    }
    func_00286410(t);
    *t = D_00850390;
    CsdmRCPtr_Assign(t, &l);
    l.pad[0] = D_00850390;
    func_00286430(&l, 0);
    return 0;
}
