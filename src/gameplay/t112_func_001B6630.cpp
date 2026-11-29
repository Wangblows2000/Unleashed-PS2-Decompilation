#include "common.h"
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_000DCC90_000D2760(const void* a);
    ~CO_000DCC90_000D2760();
};
struct C_0084A2C0 {
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
class UnkVirt_001B6630 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual int v20(void* a); virtual void v21(); virtual void v22();
    virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28();
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(const CO_000DCC90_000D2760& a);
    char pad[0x110]; void* p114;
};
struct S1B6630 { char pad[0x68]; u8 b68; u8 b69; u8 b6A; u8 b6B; f32 f6C; };
extern "C" UnkVirt_001B6630* func_00164070();
extern "C" int func_00167510(void* p, int* k, f32* f, int id);
extern "C" f32 func_00167660(int k);
extern "C" f32 func_00164080(void* self);
extern "C" int func_001E6A50(void* p);
extern "C" int func_001DBE00(void* p, void* self);
extern "C" C_0084A2C0 func_00183450(void* e);
extern "C" C_0084A2C0 func_0016DE60(void* e);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" f32 func_001F93A0(const C_0084A2C0* v);
extern "C" int func_001856C0(void* e, int a);
extern "C" void func_0016E2C0(void* e, int a);
extern "C" void func_00177710(void* self);
extern "C" char D_007B7350[];
extern f32 D_00872EC8;
inline f32 prm(UnkVirt_001B6630* p, int id) {
    int k;
    f32 f;
    if (func_00167510(p->p114, &k, &f, id)) return f * func_00167660(k);
    return D_00872EC8;
}
extern "C" void func_001B6630(S1B6630* self) {
    UnkVirt_001B6630* e = func_00164070();
    if (func_001E6A50(e)) {
        if (func_001DBE00(e, self)) return;
    } else {
        if (e->v20(self)) return;
    }
    if (!self->b68) {
        if (func_00164080(self) > 1.0f) {
            e->v35(CO_000DCC90_000D2760(D_007B7350));
            self->b68 = 1;
        }
    }
    if (!self->b6B) {
        C_0084A2C0 r = func_000ED2F0(func_00183450(e), func_0016DE60(e));
        r.y = 0.0f;
        self->f6C += func_001F93A0(&r);
        if (!self->b69) {
            if (func_00164080(self) > prm(e, 0x6D) || self->f6C > prm(e, 0x6E)) {
                if (!func_001856C0(e, 0x28)) func_0016E2C0(e, 7);
                self->b69 = 1;
            }
        }
    }
    func_00177710(self);
}
