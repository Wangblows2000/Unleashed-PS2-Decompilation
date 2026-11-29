#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class UnkVirt_001DFB20 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35(void*);
    char pad[0x110];
    void* f114;
};
extern "C" s32 func_00167510(void*, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern f32 D_00872F28;
extern "C" char D_007BDE10[];
extern "C" f32 func_00184230(UnkVirt_001DFB20*);
extern "C" C_0084A2C0 func_001835D0(UnkVirt_001DFB20*);
extern "C" C_0084A2C0 func_00184270(UnkVirt_001DFB20*);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" void func_00183560(UnkVirt_001DFB20*, const C_0084A2C0&);
extern "C" void func_00183320(UnkVirt_001DFB20*, const C_0084A2C0&);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_000D2760(void*, s32);
extern "C" void func_00183660(UnkVirt_001DFB20*);
static inline f32 prm(UnkVirt_001DFB20* t, s32 id) {
    s32 i;
    f32 f;
    f32 r;
    if (func_00167510(t->f114, &i, &f, id)) r = f * func_00167660(i);
    else r = D_00872F28;
    return r;
}
extern "C" void func_001DFB20(UnkVirt_001DFB20* t) {
    if (func_00184230(t) > prm(t, 0xDB)) {
        func_00183560(t, func_0016F6D0(func_001835D0(t), prm(t, 0xDD)));
        if (func_00184230(t) < prm(t, 0xDC)) {
            func_00183320(t, func_0016F6D0(func_00184270(t), prm(t, 0xDC)));
        }
        u8 tmp[0x10];
        func_000DCC90(tmp, D_007BDE10);
        t->v35(tmp);
        func_000D2760(tmp, -1);
        func_00183660(t);
    }
}
