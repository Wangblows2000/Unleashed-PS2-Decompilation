#include "common.h"
struct CO_00990B00_00991A50 {
    char pad[12];
    CO_00990B00_00991A50(const char* n);
};
struct Nd { u8 p0[0x14]; s32 u14; s32 u18; };
class W { public: virtual void v0(); virtual void v1(); virtual void v2(s32); char pad[0x18]; };
class Qv { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(void*); };
struct T { u8 b[16]; };
struct V4 { f32 x, y, z, w; V4(f32 a, f32 b, f32 c, f32 d) : x(a), y(b), z(c), w(d) {} };
class S {
public:
    u8 p0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(s32, s32);
    u8 p20[0xC0 - 0x20]; u8 uC0[0x1B0 - 0xC0]; W u1B0; W u1CC; W u1E8; u8 u204[0x21C - 0x204]; W* u21C;
    u8 p220[0x250 - 0x220]; char* u250; s32 u254;
};
extern "C" void func_00991A50(void*, s32);
extern "C" Nd* func_001F7C90(s32, s32);
extern "C" Nd* func_000FDA10(Nd*, s32);
extern "C" void func_000DA520(void*, W*, Nd*);
extern "C" void func_00108D70(S*, s32, s32);
extern "C" Qv* func_001090D0(S*, s32);
extern "C" void func_00215630(Qv*, s32);
extern "C" T* func_001FE860(T*, s32, s32, s32);
extern "C" T* func_001FE730(T*, s32);
extern "C" T* func_001FE6E0(T*);
extern "C" void* func_001FEE70(T*, T*);
extern "C" void func_002153F0(Qv*, const void*);
extern "C" void func_002152F0(Qv*, const void*);
extern "C" void func_0023AD20(S*);
extern "C" char* func_00552A30(void*, int, int);
extern "C" char* hkpBoxShape_Construct(char*, f32, const V4&);
extern "C" s32 func_0023AD70(S*, CO_00990B00_00991A50*, char*, void*, void*);
extern "C" void func_0023B0A0(S*, s32);
extern "C" void* D_00872F58;
extern "C" char D_007C2DD0[];
extern "C" char D_009A5F60[];
extern "C" void* D_00872D88;
extern "C" s8 D_00874354;
extern "C" u8 D_009A6480[];
extern "C" u8 D_009A6960[];
extern "C" void CMessageManager_Construct(void*);
extern "C" void CMessageManager_Destruct();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_00109F00(void*, s32, void*);
static inline void* mgr() {
    if (D_00872D88 == 0) {
        if (D_00874354 == 0) {
            CMessageManager_Construct(D_009A6480);
            func_00539F80(D_009A6480, (void*)CMessageManager_Destruct, D_009A6960);
            D_00874354 = 1;
        }
        D_00872D88 = D_009A6480;
    }
    return D_00872D88;
}
extern "C" void func_009A2540(S* s) {
    char* b = (char*)s;
    if (s) b += 0x20;
    func_00109F00(mgr(), 1, b);
    Nd* r = func_001F7C90(0, 0x173);
    s->u1B0.v2(func_000FDA10(func_000FDA10(r, 0), 0)->u14);
    s->u1CC.v2(func_000FDA10(func_000FDA10(r, 0), 1)->u14);
    s->u1E8.v2(func_000FDA10(func_000FDA10(r, 0), 2)->u14);
    s->u21C = &s->u1B0;
    func_000DA520(s->u204, s->u21C, func_000FDA10(r, 1));
    s32 hi = func_000FDA10(func_000FDA10(r, 3), 0)->u18;
    func_00108D70(s, func_000FDA10(func_000FDA10(r, 3), 0)->u14, hi);
    func_00215630(func_001090D0(s, 0), 0);
    Qv* q = func_001090D0(s, 0);
    T t80, t70;
    T* x = func_001FE860(&t80, 0x23, 0x12, 8);
    q->v3(func_001FEE70(x, func_001FE6E0(&t70)));
    func_002153F0(func_001090D0(s, 0), D_007C2DD0);
    func_002152F0(func_001090D0(s, 0), s->uC0);
    func_0023AD20(s);
    char* p = func_00552A30(D_00872F58, 0x30, 0x26);
    *(s16*)(p + 4) = 0x30;
    if (p) {
        V4 v(2.0f, 2.5f, 1.0f, 0.0f);
        p = hkpBoxShape_Construct(p, 0.05f, v);
    }
    s->u250 = p;
    T t50, t40;
    T* y = func_001FE730(&t50, 0x23);
    void* z = func_001FEE70(y, func_001FE6E0(&t40));
    CO_00990B00_00991A50 a(D_009A5F60);
    s->u254 = func_0023AD70(s, &a, s->u250, z, s->uC0);
    func_00991A50(&a, -1);
    func_0023B0A0(s, 1);
    s->v19(4, 0x7D0);
}
