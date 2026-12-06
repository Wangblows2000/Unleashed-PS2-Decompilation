#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct Node { char p0[0x10]; CVector p10; CVector p20; CVector p30; };
struct S { Node* n; u32 count; };
extern "C" CVector func_000DB420(void* out, const CVector& src);
extern "C" CVector func_002358D0(const CVector& a, const CVector& b, const CVector& c, const CVector& d, f32 t);
extern "C" s32 func_002359F0(S* s, void* out, f32 t) {
    if (t < 0.0f || t > 1.0f || s->count == 0) return 0;
    if (s->count == 0) {
        func_000DB420(out, s->n[0].p10);
        return 0;
    }
    if (t == 1.0f) {
        func_000DB420(out, s->n[s->count - 1].p10);
    } else {
        f32 f = t * (f32)(s->count - 1);
        u32 i = (u32)f;
        Node* a = &s->n[i];
        Node* b = &s->n[i + 1];
        func_000DB420(out, func_002358D0(a->p10, a->p30, b->p20, b->p10, f - (f32)i));
    }
    return 1;
}
