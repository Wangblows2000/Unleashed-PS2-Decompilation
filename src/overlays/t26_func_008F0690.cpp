/* t26: ENM_NIGH 0x008F0690, 424 bytes. Proximity check step: copies the position, waits for a gate, then toggles a state flag when near; roles TENTATIVE. */
#include "common.h"
class CVector_ENM_NIGH {
public:
    f32 x, y, z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH* in);
    virtual ~CVector_ENM_NIGH() {}
};
extern "C" void func_001F9760(CVector_ENM_NIGH* out, const CVector_ENM_NIGH* in);
inline CVector_ENM_NIGH::CVector_ENM_NIGH(const CVector_ENM_NIGH* in) {
    func_001F9760(this, in);
}
class UnkVirt_008F0690 {
public:
    u8 pad0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
extern "C" s32 D_00873108;
extern "C" s32 func_00278A00(UnkVirt_008F0690* self);
extern "C" s32 func_00405CD0(void* p);
extern "C" s32 func_001F7B00(UnkVirt_008F0690* self);
extern "C" CVector_ENM_NIGH func_008F0CC0(UnkVirt_008F0690* self);
extern "C" f32 func_001F94F0(void* a, const CVector_ENM_NIGH& b);
extern "C" void func_001F7C00(UnkVirt_008F0690* self, s32 a);
extern "C" void func_0023B0D0(UnkVirt_008F0690* self, s32 a);
extern "C" void func_0023B010(UnkVirt_008F0690* self, void* m);
extern "C" void func_00278B20(UnkVirt_008F0690* self, void* p);
extern "C" void func_008F25C0(UnkVirt_008F0690* self, s32 a);
extern "C" s32 func_008F0690(UnkVirt_008F0690* self) {
    u8* s = (u8*)self;
    if (D_00873108) {
        *(u16*)(s + 4) |= 1;
        return 0;
    }
    CVector_ENM_NIGH pos((CVector_ENM_NIGH*)(s + 0x520));
    if (*(u8*)(s + 0xB00) == 1) {
        if (!(u8)func_00278A00(self)) return 0;
        if (!func_00405CD0(s + 0xBC8)) return 0;
        *(u8*)(s + 0xB00) = 0;
    }
    if (func_001F7B00(self) == 0) {
        bool far = func_001F94F0(s + 0x520, func_008F0CC0(self)) >= 10.0f;
        if (far) {
            func_001F7C00(self, 0);
            *(s32*)(s + 0xA20) = 0;
            func_0023B0D0(self, 0);
            func_0023B010(self, self->v24());
            func_00278B20(self, s + 0x99C);
            func_008F25C0(self, 1);
            return 0;
        }
    }
    func_001F7C00(self, 1);
    *(s32*)(s + 0xA20) = 1;
    func_0023B0D0(self, 1);
    func_008F25C0(self, 0);
    return 1;
}
