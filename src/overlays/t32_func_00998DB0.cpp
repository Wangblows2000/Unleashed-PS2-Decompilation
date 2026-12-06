#include "common.h"
class CVector_PHOENIX {
public:
    f32 x, y, z;
    virtual ~CVector_PHOENIX() {}
};
struct Q { u8 b[0x40]; };
struct O {
    u8 p0[0x520]; u8 u520[0x74]; void* u594; u8 p1[0x9BC - 0x598]; s32 u9BC; u8 p2[0xA90 - 0x9C0]; s32 uA90;
    u8 p3[0xC18 - 0xA94]; s32 uC18; u8 p4[0xC50 - 0xC1C]; u32 uC50; u8 p5[0x10F0 - 0xC54]; s32 u10F0;
};
extern "C" Q D_007C2DE0;
extern "C" void func_001FA490(Q*, const Q*);
extern "C" void func_001FA090(Q*, f32, f32, f32);
extern "C" void func_009875B0(O*, s32, Q*);
extern "C" CVector_PHOENIX func_001F9D00(const Q&);
extern "C" void func_001F9D70(Q*, const CVector_PHOENIX&);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32, void*, s32, s32);
extern void* D_00873234;
extern s8 D_008742D4;
extern u8 D_0099FE70[];
extern u8 D_009A0160[];
extern "C" void func_009913C0(O*);
extern "C" u32 func_0098AA50(O*);
extern "C" void func_00988A70(O*, s32);
extern "C" void func_00987D60(O*, s32, void*, s32);
extern "C" s32 func_0039CC40(void*);
extern "C" void func_009867B0(O*, s32);
extern "C" void func_0098E5D0(O*, s32, s32, s32, f32);
extern "C" void func_0039C070(void*, f32);
extern "C" void func_00417580(O*);
extern "C" void func_00987E00(O*, s32, s32, s32);
static inline void* GetMgr() {
    if (!D_00873234) {
        if (!D_008742D4) {
            func_002AF3C0(D_0099FE70);
            __register_global_object(D_0099FE70, (void*)func_002AF400, D_009A0160);
            D_008742D4 = 1;
        }
        D_00873234 = D_0099FE70;
    }
    return D_00873234;
}
extern "C" void func_00998DB0(O* s) {
    if (s->uA90) {
        func_009913C0(s);
        s->uA90 = 0;
    }
    s->uC18 = 0;
    if (s->uC50 >= func_0098AA50(s)) {
        Q bone;
        Q m;
        func_001FA490(&m, &D_007C2DE0);
        func_001FA090(&m, 1.5f, 1.5f, 1.5f);
        func_009875B0(s, 0x13, &bone);
        func_001F9D70(&m, func_001F9D00(bone));
        func_002AF780(GetMgr(), 0x8A, &m, 0, 1);
        func_009875B0(s, 2, &bone);
        func_001F9D70(&m, func_001F9D00(bone));
        func_002AF780(GetMgr(), 0x8A, &m, 0, 1);
        func_009875B0(s, 6, &bone);
        func_001F9D70(&m, func_001F9D00(bone));
        func_002AF780(GetMgr(), 0x8A, &m, 0, 1);
        func_00988A70(s, 0);
        func_00987D60(s, 0x10, s->u520, 0);
        func_00987D60(s, 0x17, s->u520, 0);
        s32 n = func_0039CC40(s->u594);
        func_009867B0(s, 0);
        func_0098E5D0(s, n, 0, 0, 1.0f);
        func_0039C070(s->u594, 0.0f);
        func_00417580(s);
        func_00987E00(s, s->u10F0, 3, 0);
        s->uC50 = 0;
        s->u9BC = 1;
    } else {
        func_00987D60(s, 0xF, s->u520, 0);
        func_00987D60(s, 0x16, s->u520, 0);
        s->u9BC = 0;
    }
    func_0098E5D0(s, 8, 0, 0, 1.0f);
}
