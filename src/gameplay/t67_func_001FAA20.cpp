#include "common.h"
extern "C" void* D_00872F58;
extern "C" char D_0076D680[];
extern "C" void* func_00552A30(void*, u32, u32);
extern "C" void func_001FAB60(void*, void*);
extern "C" void func_005F4340(void*);
class UnkVirt_001FAA20 { public: virtual ~UnkVirt_001FAA20(); u16 flag; s16 ref; };
class CC_hkpCachingShapePhantom {
public:
    char pad[0x160];
    CC_hkpCachingShapePhantom(void*, void*, s32);
    static void* operator new(unsigned int n) {
        void* p = func_00552A30(D_00872F58, n, 0x30);
        ((s16*)p)[2] = n;
        return p;
    }
};
extern "C" void func_001FAA20(char* self, UnkVirt_001FAA20* o) {
    CC_hkpCachingShapePhantom* p = new CC_hkpCachingShapePhantom(o, D_0076D680, 0);
    func_001FAB60(self, p);
    func_005F4340(p);
    if (o->flag) {
        if (--o->ref == 0) delete o;
    }
    *(UnkVirt_001FAA20**)(self + 0x20) = o;
    *(UnkVirt_001FAA20**)(self + 0x34) = o;
}
