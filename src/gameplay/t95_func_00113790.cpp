#include "common.h"
struct S { char pad[0x28]; u8 b28; char p29[2]; u8 b2B; char p2C[2]; u8 b2E; u8 b2F; char p30[0x10]; s32 n40; char p44[0xF8 - 0x44]; char mF8[0x194 - 0xF8]; void* p194; };
struct P { void* p0; };
extern "C" P** D_00872D68;
extern "C" char D_00872DB8;
extern "C" u8 D_00872DB9;
extern "C" u8 D_00872DBA;
extern "C" u8 D_00872DBB;
extern "C" void func_001142C0(void* p);
extern "C" void func_000F6280(void* p);
extern "C" void func_000F6260(void* p);
extern "C" void func_00527C90(s32 n);
extern "C" void func_000D9530(void* p);
extern "C" void func_00113A20(S* s, s32 a, s32 b);
static inline bool active(S* s) { return s->n40 >= 0; }
static inline bool is2F(S* s) { return s->b2F == 1; }
extern "C" void func_00113790(S* s) {
    if (!s->p194) return;
    if (!s->b28) return;
    if (s->b2E == 1 && active(s) == true) return;
    func_001142C0(&D_00872DB8);
    void* t = *D_00872D68 ? (*D_00872D68)->p0 : 0;
    s32 saved = D_00872DBB;
    if (s->b2B == 1) {
        if (t) {
            func_000F6280(t);
            func_00527C90(0);
            D_00872DBB = 0;
        }
    } else if (saved == 1 && t) {
        func_000F6260(t);
    }
    s32 c = s->b2F == 1;
    if (c) D_00872DBA = 1;
    s32 a = s->n40 >= 0;
    if (a) {
        D_00872DBA = 0;
        D_00872DB9 = 1;
    }
    func_000D9530(s->mF8);
    func_00113A20(s, 0x302, 0);
    if (s->b2B == 1) {
        D_00872DBB = saved;
        if (t) {
            if (saved) {
                func_000F6260(t);
                func_00527C90(1);
            } else {
                func_000F6280(t);
                func_00527C90(0);
            }
        }
    }
}
