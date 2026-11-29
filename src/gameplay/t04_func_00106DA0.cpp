#include "common.h"
struct Body { char pad[0x214]; f32 a; f32 b; };
struct Rec { s32 type; s32 f4; s32 size; s32 fC; Body body; };
extern "C" f32 D_00870A28;
static inline f32 fmx(f32 x, f32 y) { return (x > y) ? x : y; }
static inline f32 fmn(f32 x, f32 y) { return (x < y) ? x : y; }
extern "C" s32 func_00106DA0(Rec* r, s32* out) {
    s32 count = 0;
    s32 depth = 0;
    for (;;) {
        switch (r->type) {
        case 1: {
            Body* bd = &r->body;
            s32 cur = *out;
            if (cur >= 0) {
                f32 mx = fmx(bd->a, bd->b);
                s32 v = (s32)(mx * D_00870A28);
                if (cur < v) *out = v;
                if (fmn(bd->a, bd->b) < 0.0f) *out = -1;
            }
            count++;
            depth++;
            break;
        }
        case 9:
            if (depth == 0) return count;
            depth--;
            break;
        default:
            depth++;
            break;
        }
        r = (Rec*)(r->size + (s32)r + 0x10);
    }
}
