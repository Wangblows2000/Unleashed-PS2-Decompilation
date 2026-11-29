#include "common.h"
struct Ent { char* name; s32 len; s32 f8; s32 fC; char* fmt; char pad[0x14]; };
struct Out { s32 f0; s32 f4; char pad8[8]; s32 f10; char pad14[0x6C]; s32 f80; };
struct Lst { s32 f0; s32 n; char* items; };
extern "C" const Ent D_007AA000[];
extern "C" char D_007AA500[];
extern "C" s32 func_00681DD8(const char* a, const char* b, u32 n);
extern "C" void func_00114C30(Out* o, Lst* l, s32 p);
extern "C" s32 func_00114B50(Out* o, char* s, f32* a, f32* b);
extern "C" void func_00114B10(Out* o, f32 a, f32 b);
extern "C" void func_00681230(char* buf, const char* fmt, ...);
extern "C" s32 func_00681AF0(const char* s);
extern "C" s32 func_00114970(char* s, Out* out, s32 p3, Lst* p4) {
    f32 a;
    f32 b;
    char buf[128];
    s32 r = 0;
    const Ent* e = D_007AA000;
    for (s32 i = 0; i < 0x20; i++, e++) {
        if (func_00681DD8(s, e[0].name, e[0].len) == 0) {
            r += e->fC;
            if (out) {
                out->f0 = p3;
                out->f4 = e->f8;
                func_00114C30(out, p4, p3);
                if (func_00114B50(out, s + e->len - 1, &a, &b)) {
                    func_00114B10(out, a, b);
                } else if (out->f10 == 1) {
                    func_00114B10(out, 10.0f, 15.0f);
                }
                if (p4 != 0 && e->fmt != 0) {
                    char* x = p4->items;
                    func_00681230(buf, D_007AA500, e->fmt, s);
                    s32 j;
                    s32 n = func_00681AF0(buf);
                    for (j = 0; j < p4->n; j++, x += 8) {
                        if (func_00681DD8(buf, *(char**)(x + 4), n) == 0) {
                            out->f80 = j;
                            break;
                        }
                    }
                }
            }
            return r;
        }
    }
    return 0;
}
