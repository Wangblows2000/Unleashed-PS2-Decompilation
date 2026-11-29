#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
class UnkVirt_002A5DC0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual s32 v20(void* a);
    char pad[0x114 - 4];
    void* x114;
};
extern "C" f32 D_0087319C;
extern "C" UnkVirt_002A5DC0* func_00164070(void* s);
extern "C" f32 func_00164080(void* s);
extern "C" s32 func_00167510(void* p, s32* i, f32* f, s32 id);
extern "C" f32 func_00167660(s32 i);
extern "C" void func_001856E0(void* o, s32 k);
extern "C" void func_001778F0(void* s);
extern "C" C_0084A2C0 func_00183250(void* o);
extern "C" C_0084A2C0 func_001835D0(void* o);
extern "C" f32 func_001F9300(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" void func_0016E2C0(void* o, s32 k);
inline f32 param(UnkVirt_002A5DC0* o, s32 id) {
    s32 i; f32 f;
    if (func_00167510(o->x114, &i, &f, id)) return f * func_00167660(i);
    return D_0087319C;
}
extern "C" void func_002A5DC0(char* s) {
    UnkVirt_002A5DC0* o = func_00164070(s);
    f32 a = param(o, 0xE2);
    if (!(func_00164080(s) <= a)) func_001856E0(o, 0x1B);
    if (o->v20(s) != 0) return;
    func_001778F0(s);
    f32 d = func_001F9300(func_00183250(o), func_001835D0(o));
    if (d < param(o, 0x1D)) {
        if (!*(u8*)(s + 0x70)) {
            func_0016E2C0(o, 0xB1);
            *(u8*)(s + 0x70) = 1;
        }
    }
}
