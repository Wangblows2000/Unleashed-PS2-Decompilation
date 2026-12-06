#include "common.h"
struct CVector_DRAGOON { f32 x, y, z; CVector_DRAGOON() {} virtual ~CVector_DRAGOON() {} };
struct V { f32 x, y, z, w; u8 pad[0x30]; };
struct S { u8 p0[0x4D0]; u8 u4D0[0x20]; u8 p1[0x594 - 0x4F0]; s32 w594; };
extern u8 D_0099A2C0[];
extern "C" s32 func_00681890(s32, void*);
extern "C" s32 func_0039CCF0(s32, s32, V*, void*);
extern "C" CVector_DRAGOON func_001F9D00(const void*);
extern "C" CVector_DRAGOON func_00985890(const CVector_DRAGOON&, const CVector_DRAGOON&);
extern "C" s32 func_00985A60(S* s, s32 a, const CVector_DRAGOON& p) {
    if (s->w594 != 0) {
        if (func_00681890(a, D_0099A2C0) != 0) {
            V v;
            if (func_0039CCF0(s->w594, a, &v, s->u4D0) != 0) {
                func_00985890(p, func_001F9D00(&v));
                return 1;
            }
        }
    }
    func_00985890(p, func_001F9D00(s->u4D0));
    return 0;
}
