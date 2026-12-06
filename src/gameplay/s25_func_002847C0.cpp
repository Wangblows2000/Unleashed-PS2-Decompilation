#include "common.h"
extern "C" void func_00285690(void* d, void* a, void* b, void* c, void* e, void* f);
extern "C" void* func_002864C0(void* p);
extern "C" void func_00286CF0(void* p, s32 f);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, s32 f);
extern "C" u8 D_00850390[];
struct Bs { void* pad[2]; Bs(void* a, void* b, void* c, void* d, void* e) { func_00285690(this, a, b, c, d, e); } };
extern "C" void func_002847C0(void* a, void* b, void* c, void* d, void* e) {
    Bs l(a, b, c, d, e);
    func_00286CF0(func_002864C0(&l), 0);
    l.pad[0] = D_00850390;
    CSDLIB_RCPtrAbs_Construct2(&l, 0);
}
