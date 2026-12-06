#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
struct V3F99C0 { f32 x, y, z; };
struct E2F99C0 { char* key; char pad4[0xC]; CVector v; };
struct S2F99C0 {
    s32 x0; f32 f4; char pad8[8]; s32 n; char pad14[0x30 - 0x14];
    E2F99C0 e[1];
    E2F99C0* find(char* k) {
        for (s32 i = 0; i < n; i++) {
            if (e[i].key == k) return &e[i];
        }
        return 0;
    }
};
extern "C" CVector func_000DB420(void* a, const CVector& b);
extern "C" CVector func_000ED2F0(void* a, const V3F99C0* b);
extern "C" void Vec3_Normalize(CVector* v);
extern "C" s32 func_002F99C0(S2F99C0* self, char* key, V3F99C0* out, const V3F99C0* pos) {
    if (self->x0 < 2) {
        E2F99C0* f = self->find(key);
        if (f) {
            func_000DB420(out, f->v);
            return 1;
        }
        return 0;
    }
    CVector t = func_000ED2F0(key + 0x520, pos);
    t.y = 0.0f;
    Vec3_Normalize(&t);
    f32 z = pos->z + t.z * self->f4;
    f32 x = pos->x + t.x * self->f4;
    f32 y = pos->y;
    out->x = x;
    out->y = y;
    out->z = z;
    return 1;
}
