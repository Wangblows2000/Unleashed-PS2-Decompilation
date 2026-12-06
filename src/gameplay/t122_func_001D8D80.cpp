#include "common.h"
extern "C" void func_000DCC90(void* t, const char* s);
extern "C" void func_000D2760(void* t, s32 f);
struct UnkStr {
    u32 w0; char c[4]; u32 p;
    UnkStr(const char* s) { func_000DCC90(this, s); }
    ~UnkStr() { func_000D2760(this, -1); }
};
struct O { char p0[0xD0]; void* mD0; char p1[0x114 - 0xD4]; void* m114; char p2[0x120 - 0x118]; char m120[4]; };
extern "C" {
extern f32 D_00872F28;
extern char* D_0087107C;
extern char* D_00871080;
extern char* D_008710C4;
extern char D_007AE7C0[];
extern char D_007AD7E8[];
s32 func_0018FD90(O* o, s32 a);
void* func_0016E830(O* o);
void* __dynamic_cast(void* p, s32 a, void* b, void* c, s32 d);
s32 func_00176C10(void* a, s32 b);
s32 func_00178630(void* a, s32 b);
s32 func_00182E50(O* o);
s32 func_00167510(void* a, void** p, f32* f, s32 id);
f32 func_00167660(void* p);
f32 func_00188110(O* o);
f32 func_00184230(O* o);
void func_0016E760(O* o, const UnkStr& s);
void* func_0016B8F0(void* p);
s32 func_0016DFC0(O* o, s32 a);
s32 func_0016DF70(O* o, s32 a);
}
inline f32 K(O* o, s32 id) {
    void* p; f32 k;
    if (func_00167510(o->m114, &p, &k, id)) return k * func_00167660(p);
    return D_00872F28;
}
extern "C" bool func_001D8D80(O* self, s32 a1, s32 a2, s32 a3) {
    if (func_0018FD90(self, a1)) return false;
    void* c = __dynamic_cast(func_0016E830(self), 0, D_007AE7C0, D_007AD7E8, 0);
    if (func_00176C10(c, 7)) return false;
    if (func_00176C10(c, 8)) return false;
    if (func_00178630(self->m120, 0x10)) return false;
    if (func_00182E50(self)) {
        f32 x = K(self, 0x105);
        if (func_00188110(self) < x) {
            func_0016E760(self, UnkStr(D_0087107C));
            return true;
        }
    }
    void* q = func_0016B8F0(self->mD0);
    bool ok = false;
    if (a2) {
        if (func_0016DFC0(self, 0x1000)) ok = true;
    } else {
        if (func_0016DF70(self, 0x1000)) ok = true;
    }
    if (func_00176C10(q, 4)) return false;
    if (ok) {
        f32 y = K(self, 0x9C);
        if (func_00184230(self) < y) {
            if (a3) func_0016E760(self, UnkStr(D_008710C4));
            else func_0016E760(self, UnkStr(D_0087107C));
            return true;
        }
        func_0016E760(self, UnkStr(D_00871080));
        return true;
    }
    return false;
}
