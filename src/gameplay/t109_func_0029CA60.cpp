#include "common.h"
struct Str { u32 f; u32 g; char* p; };
extern "C" char* D_00871434;
extern "C" f32 D_00873198;
extern "C" void func_000DCC90(Str* s, char* t);
extern "C" void func_000D2760(Str* s, int f);
struct CB {
    s64 use; s64 weak;
    virtual void v0(); virtual void dispose(); virtual void destroy();
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } }
};
struct SP {
    void* px; CB* pn;
    ~SP() { if (pn) pn->release(); }
};
struct P29 { char pad[0x114]; void* m114; };
struct S29 { char pad[0x70]; u8 m70; };
extern "C" P29* func_00164070(S29* s);
extern "C" u8 func_001DC7A0(P29* p);
extern "C" int func_00182E50(P29* p);
extern "C" int func_00167510(void* t, void** a, f32* b, int id);
extern "C" f32 func_00167660(void* a);
extern "C" f32 func_00188110(P29* p);
extern "C" void func_0016E760(P29* p, Str* s);
extern "C" f32 func_0016E3B0(P29* p);
extern "C" f32 func_0016E450(P29* p);
extern "C" void func_001DC4E0(P29* p, int v);
extern "C" int func_001DB6B0(P29* p, S29* s);
extern "C" void func_00176D90(S29* s);
extern "C" int func_0016E260(P29* p);
extern "C" SP func_00163F10(S29* s, Str* str, f32 f);
extern "C" void func_0029CA60(S29* s) {
    P29* p = func_00164070(s);
    u8 flag = func_001DC7A0(p);
    if (func_00182E50(p)) {
        void* a;
        f32 b;
        f32 lim;
        if (func_00167510(p->m114, &a, &b, 0x105)) {
            lim = b * func_00167660(a);
        } else {
            lim = D_00873198;
        }
        if (func_00188110(p) < lim) {
            Str str;
            func_000DCC90(&str, D_00871434);
            func_0016E760(p, &str);
            func_000D2760(&str, -1);
            return;
        }
    }
    if (s->m70 == 0) {
        f32 x = func_0016E3B0(p);
        if (x > func_0016E450(p) / 2.0f) {
            func_001DC4E0(p, 1);
            s->m70 = 1;
        }
    }
    if (!s->m70 && flag && func_00182E50(p) && func_001DB6B0(p, s)) return;
    func_00176D90(s);
    if (func_0016E260(p)) {
        Str str;
        func_000DCC90(&str, D_00871434);
        func_00163F10(s, &str, 0.0f);
        func_000D2760(&str, -1);
    }
}
