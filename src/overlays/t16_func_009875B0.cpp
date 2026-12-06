#include "common.h"
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_PHOENIX() {}
};
struct M { u8 b[0x40]; };
struct E { s32 i; f32 x, y, z; };
extern "C" E D_0099E9F0[];
extern "C" s32 func_0039CCB0(void* mm, s32 id, M* out, void* q);
extern "C" void func_001FA490(M* d, const void* s);
extern "C" CVector_PHOENIX func_009876D0(M* m, const CVector_PHOENIX& v);
extern "C" CVector_PHOENIX func_001F9D00(M* m);
extern "C" void func_001F9D70(M* m, const CVector_PHOENIX& v);
struct T16O75B0 { u8 pad[0x4D0]; u8 u4d0[0x594 - 0x4D0]; void* u594; u8 pad2[0xE50 - 0x598]; s32 ue50[1]; };
extern "C" s32 func_009875B0(T16O75B0* s, s32 idx, M* out) {
    void* mm = s->u594;
    if (mm) {
        if (idx < 0x24) {
            if (func_0039CCB0(mm, s->ue50[idx], out, s->u4d0)) return 1;
        } else {
            E* e = &D_0099E9F0[s->ue50[idx]];
            if (func_0039CCB0(mm, s->ue50[e->i], out, s->u4d0)) {
                CVector_PHOENIX t(e->x, e->y, e->z);
                CVector_PHOENIX r = func_009876D0(out, t);
                CVector_PHOENIX u = func_001F9D00(out);
                func_001F9D70(out, r);
                return 1;
            }
        }
    }
    func_001FA490(out, s->u4d0);
    return 0;
}
