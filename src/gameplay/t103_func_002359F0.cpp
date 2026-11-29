#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct Node { char p0[0x10]; C_0084A2C0 p10; C_0084A2C0 p20; C_0084A2C0 p30; };
struct S { Node* n; u32 count; };
extern "C" C_0084A2C0 func_000DB420(void* out, const C_0084A2C0& src);
extern "C" C_0084A2C0 func_002358D0(const C_0084A2C0& a, const C_0084A2C0& b, const C_0084A2C0& c, const C_0084A2C0& d, f32 t);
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
