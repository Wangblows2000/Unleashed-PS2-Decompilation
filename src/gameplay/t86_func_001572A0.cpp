#include "common.h"
struct Ref1572A0 { virtual void v0(); virtual void v1(); s32 cnt; };
struct H1572A0 {
    u32 flags; Ref1572A0* ptr;
    H1572A0() : flags(0x01000001), ptr(0) {}
    ~H1572A0() { if (flags & 0x08000000) { if (--ptr->cnt == 0) ptr->v1(); } }
};
struct Self1572A0 { char pad[0x30]; s32 w30; };
class UnkVirt_001572A0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual s32 v4(Self1572A0*, void*, H1572A0*); };
extern "C" s32 func_00157010(Self1572A0*, H1572A0*, s32, s32, s32, s32);
extern "C" void func_001575E0(Self1572A0*, s32);
extern "C" s32 func_001572A0(Self1572A0* self, UnkVirt_001572A0* o, void* a, s32 b, s32 c) {
    H1572A0 h;
    if (o->v4(self, a, &h) && func_00157010(self, &h, b, self->w30 - b, c, 0)) {
        func_001575E0(self, b);
        return 1;
    }
    func_001575E0(self, b);
    return 0;
}
