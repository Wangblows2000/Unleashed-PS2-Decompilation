#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH() {}
    CVector_ENM_NIGH(const void* in);
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001F9760(CVector_ENM_NIGH* out, const void* in);
inline CVector_ENM_NIGH::CVector_ENM_NIGH(const void* in) {
    func_001F9760(this, in);
}
class UnkVirt_008D0EC0 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual s32 v24();
};
extern "C" s32 func_00278A00(UnkVirt_008D0EC0*);
extern "C" s32 func_00405CD0(void*);
extern "C" s32 func_001F7B00(UnkVirt_008D0EC0*);
extern "C" s32 func_008D1090(void*, s32, const CVector_ENM_NIGH&);
extern "C" CVector_ENM_NIGH func_008D2AF0(UnkVirt_008D0EC0*);
extern "C" f32 func_001F94F0(void*, const CVector_ENM_NIGH&);
extern "C" void func_001F7C00(UnkVirt_008D0EC0*, s32);
extern "C" void func_008D47B0(UnkVirt_008D0EC0*);
extern "C" void func_0023B0D0(UnkVirt_008D0EC0*, s32);
extern "C" void func_0023B010(UnkVirt_008D0EC0*, s32);
inline bool IsNear(UnkVirt_008D0EC0* self) {
    return func_001F94F0((u8*)self + 0x520, func_008D2AF0(self)) >= 10.0f;
}
extern "C" s32 func_008D0EC0(UnkVirt_008D0EC0* self) {
    u8* s = (u8*)self;
    if (s[0xA0E] == 1) {
        if (!(u8)func_00278A00(self)) {
            return 0;
        }
        if (!func_00405CD0(s + 0x1080)) {
            return 0;
        }
        s[0xA0E] = 0;
    }
    CVector_ENM_NIGH v(s + 0x520);
    if (!func_008D1090(s + 0x1050, func_001F7B00(self), v) && IsNear(self)) {
        func_001F7C00(self, 0);
        func_008D47B0(self);
        s[0xA0F] = 0;
        func_0023B0D0(self, 0);
        func_0023B010(self, self->v24());
        return 0;
    }
    func_001F7C00(self, 1);
    s[0xA0F] = 1;
    if (s[0xA35] == 2) {
        func_008D47B0(self);
    }
    func_0023B0D0(self, 1);
    return 1;
}
