/* t12: ENM_NIGH 0x008FBA20, 376 bytes. Activation check: despawn when the global stop flag is set; otherwise wait for the spawn handshake, then activate (return 1) unless the target is 10 or more units away, in which case reset to the dormant pose (return 0); roles TENTATIVE. */
#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct M40 { f32 m[16]; };
class CVector_ENM_NIGH { public: f32 x, y, z; virtual ~CVector_ENM_NIGH() {} };
class UnkVirt_008FBA20 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual const M40& v24();
};
extern "C" {
extern s32 D_00873108;
s32 func_00278A00(UnkVirt_008FBA20* self);
s32 func_00405CD0(void* p);
s32 func_001F7B00(UnkVirt_008FBA20* self);
CVector_ENM_NIGH func_008DFEF0(UnkVirt_008FBA20* self);
f32 func_001F94F0(const CVector_ENM_NIGH& a, const CVector_ENM_NIGH& b);
void func_001F7C00(UnkVirt_008FBA20* self, s32 on);
void func_0023B0D0(UnkVirt_008FBA20* self, s32 on);
void func_0023B010(UnkVirt_008FBA20* self, const M40& m);
void func_002152F0(void* p, const M40& m);
void func_00278B20(UnkVirt_008FBA20* self, void* p);
}
extern "C" s32 func_008FBA20(UnkVirt_008FBA20* self) {
    u8* s = (u8*)self;
    if (D_00873108 != 0) {
        *(u16*)(s + 0x4) |= 1;
        return 0;
    }
    if (s[0xB90] == 1) {
        if (!(u8)func_00278A00(self)) return 0;
        if (!func_00405CD0(s + 0xA90)) return 0;
        s[0xB90] = 0;
    }
    if (!func_001F7B00(self)) {
        bool far = func_001F94F0(*(CVector_ENM_NIGH*)(s + 0x520), func_008DFEF0(self)) >= 10.0f;
        if (far) {
            func_001F7C00(self, 0);
            *(s32*)(s + 0xBC0) = 0;
            func_0023B0D0(self, 0);
            func_0023B010(self, self->v24());
            if (*(void**)(s + 0x990) != 0) func_002152F0(*(void**)(s + 0x990), self->v24());
            func_00278B20(self, s + 0x9A4);
            *(s32*)(s + 0xC80) = 0;
            *(s32*)(s + 0xC8C) = 0;
            return 0;
        }
    }
    func_001F7C00(self, 1);
    *(s32*)(s + 0xBC0) = 1;
    func_0023B0D0(self, 1);
    return 1;
}
