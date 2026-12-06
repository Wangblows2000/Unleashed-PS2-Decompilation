#include "common.h"
extern "C" void* D_00872F58;
extern "C" char D_0076D680[];
extern "C" void* func_00552A30(void*, u32, u32);
extern "C" void func_005F4410(void* p);
extern "C" void func_005F4340(void* p);
extern "C" void func_005F4320(void* p);
class UnkVirt_001FABB0 { public: virtual ~UnkVirt_001FABB0(); u16 flag; s16 ref; };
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
struct Q { char pad[4]; u16 hu4; s16 h6; };
struct S { char pad[0x20]; void* p20; void* p24; char pad2[0xC]; Q* p34; };
inline void Release(S* s) {
    if (s->p24 != 0) {
        func_005F4410(s->p24);
        Q* q = s->p34;
        if (q->h6 > 0 && q->hu4 != 0) q->h6 = q->h6 + 1;
        if (s->p24 != 0) {
            func_005F4340(s->p24);
            s->p24 = 0;
        }
    }
}
inline void Set(S* self, void* p) {
    if (self->p24 != 0) {
        func_005F4340(self->p24);
        self->p24 = 0;
    }
    self->p24 = p;
    *(S**)((u8*)p + 0xC) = self;
    func_005F4320(p);
}
extern "C" void func_001FABB0(S* self, UnkVirt_001FABB0* o) {
    Release(self);
    void* p = new CC_hkpCachingShapePhantom(o, D_0076D680, 0);
    Set(self, p);
    func_005F4340(p);
    if (o->flag) {
        if (--o->ref == 0) delete o;
    }
    self->p20 = o;
    self->p34 = (Q*)o;
}
