#include "common.h"
struct V2 { f32 x, y; };
struct Obj8 { u8 b[8]; };
class UnkVirt_00988D60 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void* v10();
};
extern "C" {
extern UnkVirt_00988D60* D_00872CAC;
extern Obj8* D_00873080;
extern s8 D_0087445C;
extern Obj8 D_00874460;
extern u8 D_009A0280[];
void func_00222930(void* p);
void func_00222940(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
s32 func_00222AB0(Obj8* p);
void func_00988BE0(void* s, V2* out, void* p, s32 w, s32 h);
f32 func_00988F00(void* s, void* a, void* b, V2* r);
}
inline Obj8* GetInst_00988D60() {
    if (!D_00873080) {
        if (!D_0087445C) {
            func_00222930(&D_00874460);
            func_00539F80(&D_00874460, (void*)func_00222940, D_009A0280);
            D_0087445C = 1;
        }
        D_00873080 = &D_00874460;
    }
    return D_00873080;
}
extern "C" bool func_00988D60(void* s, void* p, void* a, void* b, f32 c, f32 d) {
    V2 r;
    if (!D_00872CAC->v10()) return 0;
    if (!D_00872CAC->v10()) {
        r.y = 0.0f;
        r.x = 0.0f;
    } else {
        f32 w = 640.0f;
        f32 off = 0.0f;
        if (func_00222AB0(GetInst_00988D60())) {
            w = 853.3333129882812f;
            off = -170.66665649414062f;
        }
        f32 h = 480.0f;
        func_00988BE0(s, &r, p, (s32)w, (s32)h);
        r.x += off;
    }
    return func_00988F00(s, a, b, &r) - c <= d / 2.0f;
}
