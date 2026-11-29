#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct Rec {
    u32 a0; u32 a4;
    u8 b0 : 1; u8 b1 : 1; u8 b2 : 1; u8 b3 : 1; u8 b4 : 1; u8 b5 : 1;
    f32 fC;
};
struct Ent { const char* name; u32 v; };
extern "C" Ent D_007F8D24[];
struct S { char pad[0xC0]; char mC0[0xDC]; s32 i19C; char pad1A0[0x58]; char m1F8[4]; };
extern "C" Rec* func_00693480(const char*);
extern "C" V func_001F9D00(void*);
extern "C" void func_00426890(void*, s32, u32, const V&, f32, s32, s32);
extern "C" void func_0042A7C0(S* s) {
    Rec* r = func_00693480(D_007F8D24[s->i19C].name);
    V pos = func_001F9D00(s->mC0);
    if (r) {
        if (r->b0) {
            func_00426890(s->m1F8, r->b3, r->a0, pos, r->fC, r->b4, r->b5);
            if (!r->b2) goto done;
            goto six;
        } else if (r->b1) {
            if (r->b2) func_00426890(s->m1F8, r->b3 + 4, r->a4, pos, r->fC, r->b4, r->b5);
            else func_00426890(s->m1F8, r->b3 + 2, r->a4, pos, r->fC, r->b4, r->b5);
        } else if (r->b2) {
        six:
            func_00426890(s->m1F8, r->b3 + 6, r->a4, pos, r->fC, r->b4, r->b5);
        }
    }
done:;
}
