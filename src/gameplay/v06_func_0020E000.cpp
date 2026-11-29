#include "common.h"
class CB {
public:
    s64 use; s64 weak;
    virtual ~CB();
    virtual void dispose();
    virtual void destroy();
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } }
};
struct SC { CB* pi; ~SC() { if (pi != 0) pi->release(); } };
struct SP { void* px; SC pn; };
class CD_000D2760 { public: s32 b[3]; ~CD_000D2760(); };
class UnkVirt_0020E000 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual s32 v20(void* s);
    char pad[0x110]; void* p114;
};
typedef UnkVirt_0020E000 O;
struct S { char pad[0x68]; u8 b68; u8 b69; u8 b6A; };
extern const char* D_008712DC;
extern const char* D_008712E0;
extern const char* D_008712E4;
extern const char* D_008712E8;
extern f32 D_00873078;
extern "C" O* func_00164070(S* self);
extern "C" s32 func_00182E50(O* o);
extern "C" s32 func_001DD5C0(O* o);
extern "C" s32 func_001DD0D0(O* o, S* self);
extern "C" CD_000D2760 func_000DCC90(const char* id);
extern "C" SP func_00163F10(S* self, const CD_000D2760& t, f32 f);
extern "C" s32 func_0016E010(O* o, s32 k);
extern "C" void func_001843F0(O* o);
extern "C" s32 func_00167510(void* p, s32* a, f32* b, s32 k);
extern "C" f32 func_00167660(s32 a);
extern "C" f32 func_00164080(S* self);
extern "C" void func_0020E000(S* self) {
    O* o = func_00164070(self);
    if (func_00182E50(o)) {
        if (self->b69 && func_001DD5C0(o)) {
            func_00163F10(self, func_000DCC90(D_008712E4), 0.0f);
        } else {
            func_00163F10(self, func_000DCC90(D_008712E0), 0.0f);
        }
        return;
    }
    if (self->b69) {
        if (func_001DD0D0(o, self)) return;
    } else {
        if (o->v20(self)) return;
    }
    if (func_0016E010(o, 1)) {
        func_001843F0(o);
        self->b68 = 0;
    }
    if (!self->b68) return;
    s32 a;
    f32 b;
    f32 lim;
    if (func_00167510(o->p114, &a, &b, 0xD)) {
        lim = b * func_00167660(a);
    } else {
        lim = D_00873078;
    }
    if (func_00164080(self) <= lim) return;
    if (self->b69) {
        self->b6A = 1;
        func_00163F10(self, func_000DCC90(D_008712E8), 0.0f);
    } else {
        func_00163F10(self, func_000DCC90(D_008712DC), 0.0f);
    }
}
