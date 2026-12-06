/* t10: ENM_NIGH 0x008E57A0, 356 bytes. Per-frame check: abort when a global pause flag is set; wait for a pending animation/sequence; when not locked and the target is at least 10 units away, release the hold (state 0), reset collision and orientation and return 0; otherwise enter hold (state 1) and return 1; roles TENTATIVE. */
#include "common.h"
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    virtual ~CVector_ENM_NIGH() {}
};
class UnkVirt_008E57A0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
typedef UnkVirt_008E57A0 O;
extern "C" s32 D_00873108;
extern "C" s32 func_00278A00(O* o);
extern "C" s32 func_00405CD0(void* p);
extern "C" s32 func_001F7B00(O* o);
extern "C" CVector_ENM_NIGH func_008DFEF0(O* o);
extern "C" f32 func_001F94F0(void* a, CVector_ENM_NIGH* b);
extern "C" void func_001F7C00(O* o, s32 a);
extern "C" void func_0023B0D0(O* o, s32 a);
extern "C" void func_008DFF40(O* o);
extern "C" void func_002152F0(void* a, void* b);
extern "C" void func_00278B20(O* o, void* a);
extern "C" bool func_008E57A0(O* o) {
    u8* p = (u8*)o;
    if (D_00873108) {
        *(u16*)(p + 4) |= 1;
        return false;
    }
    if (*(u8*)(p + 0xB90) == 1) {
        if (!(u8)func_00278A00(o)) return false;
        if (!func_00405CD0(p + 0xA90)) return false;
        *(u8*)(p + 0xB90) = 0;
    }
    if (!func_001F7B00(o)) {
        bool far;
        {
            CVector_ENM_NIGH t = func_008DFEF0(o);
            far = func_001F94F0(p + 0x520, &t) >= 10.0f;
        }
        if (far) {
            func_001F7C00(o, 0);
            *(s32*)(p + 0xBC0) = 0;
            func_0023B0D0(o, 0);
            func_008DFF40(o);
            if (*(void**)(p + 0x990)) {
                func_002152F0(*(void**)(p + 0x990), o->v24());
            }
            func_00278B20(o, p + 0x9A4);
            *(s32*)(p + 0xC80) = 0;
            *(s32*)(p + 0xC8C) = 0;
            return false;
        }
    }
    func_001F7C00(o, 1);
    *(s32*)(p + 0xBC0) = 1;
    func_0023B0D0(o, 1);
    return true;
}
