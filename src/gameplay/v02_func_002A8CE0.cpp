#include "common.h"
extern "C" u8 D_0084A2C0[];
struct C_0084A2C0 {
    f32 x, y, z;
    void* vt;
    C_0084A2C0(const C_0084A2C0&);
    ~C_0084A2C0() { vt = D_0084A2C0; }
};
class UnkSPB_002A8CE0 {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } }
};
struct SC {
    UnkSPB_002A8CE0* pi;
    SC(const SC& r);
    ~SC() { if (pi) pi->release(); }
};
struct SP { char* px; SC pn; };
extern "C" void func_000DCC90(void* t, s32 a);
extern "C" void func_000D2760(void* t, int f);
class CO_000DCC90_000D2760 {
    char pad[0xC];
public:
    CO_000DCC90_000D2760(s32 a) { func_000DCC90(this, a); }
    ~CO_000DCC90_000D2760() { func_000D2760(this, -1); }
};
struct Mtx { f32 m[16]; };
struct Obj { char pad0[0x68]; u8 f68; u8 f69; char pad6A[2]; char v6C[8]; s32 f74; char pad78[8]; char m80[0x40]; s32 fC0; };
extern "C" s32 D_00871450;
extern "C" s32 D_0087144C;
extern "C" s32 D_00871458;
extern "C" f32 D_0087322C;
extern "C" s32 D_0087C330[];
extern "C" char* func_00164070(char* o);
extern "C" int func_0016E260(char* s);
extern "C" f32 func_00164080(char* o);
extern "C" SP func_00163F10(char* o, const CO_000DCC90_000D2760& c, f32 f);
extern "C" int func_00182E50(char* s);
extern "C" f32 func_0016E3B0(char* s);
extern "C" f32 func_0016E420(char* s);
extern "C" f32 func_0016E450(char* s);
extern "C" C_0084A2C0 func_00183250(char* s);
extern "C" C_0084A2C0 func_001835D0(char* s);
extern "C" int func_00167510(s32 a, s32* b, f32* c, int d);
extern "C" f32 func_00167660(s32 a);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0& v, f32 s);
extern "C" void func_001F92E0(C_0084A2C0* a, const C_0084A2C0& b);
extern "C" void func_001832D0(char* s, C_0084A2C0* v);
extern "C" void func_0016E590(char* s, const CO_000DCC90_000D2760& c);
extern "C" char* func_0016EB70(char* s);
extern "C" void func_001FA490(Mtx* d, void* s);
extern "C" void func_002A7FB0(char* a, u8 b, char* c, s32 d, Mtx* m, s32 e, f32 f);
inline void finish(Obj* ob, char* t, f32 a, f32 b, f32 c) {
    Mtx m;
    func_001FA490(&m, ob->m80);
    func_002A7FB0(t, ob->f68, ob->v6C, ob->f74, &m, ob->fC0, (c - a) / (b * (f32)D_0087C330[0]));
}
extern "C" void func_002A8CE0(Obj* ob) {
    s32 id;
    f32 sc;
    char* o = (char*)ob;
    char* s = func_00164070(o);
    if (func_0016E260(s) && func_00164080(o) > 1.0f) {
        func_00163F10(o, CO_000DCC90_000D2760(D_00871450), 0.0f);
        return;
    }
    if (ob->f69 && func_00182E50(s)) {
        func_00163F10(o, CO_000DCC90_000D2760(D_0087144C), 0.0f);
        return;
    }
    f32 a = func_0016E3B0(s);
    f32 b = func_0016E420(s);
    f32 c = func_0016E450(s);
    if (0.0f <= a && !ob->f69) {
        C_0084A2C0 v = func_00183250(s);
        v.y = 0.0f;
        func_001F92E0(&v, func_0016F6D0(func_001835D0(s), func_00167510(*(s32*)(s + 0x114), &id, &sc, 0x109) ? sc * func_00167660(id) : D_0087322C));
        func_001832D0(s, &v);
        func_0016E590(s, CO_000DCC90_000D2760(D_00871458));
        char* t = func_0016EB70(s);
        finish(ob, t, a, b, c);
        ob->f69 = 1;
    }
}
