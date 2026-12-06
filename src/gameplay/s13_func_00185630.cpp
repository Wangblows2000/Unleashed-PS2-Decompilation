#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" int func_001850F0(void*, int*, f32*);
extern "C" void func_002384D0(void*, f32);
extern "C" CVector func_0016DE60(void*);
extern "C" int func_00238B30(void*);
extern "C" f32 func_00238B40(void*, int, void*);
extern "C" int func_00185630(char* self) {
    int a; f32 b;
    if (!func_001850F0(self, &a, &b)) return 0;
    func_002384D0(*(void**)(self + 0x368), b);
    f32 r;
    {
        CVector t = func_0016DE60(self);
        void* o = *(void**)(self + 0x370);
        r = func_00238B40(o, func_00238B30(*(void**)(self + 0x368)), &t);
    }
    func_002384D0(*(void**)(self + 0x370), r);
    return 1;
}
