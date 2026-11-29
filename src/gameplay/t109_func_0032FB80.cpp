#include "common.h"
struct Str { u32 f; u32 g; char* p; };
extern "C" char* D_00871A0C;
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
struct SFB { char pad[0x70]; u8 f70; char pad2[3]; f32 f74; };
extern "C" void* func_00164070(SFB* s);
extern "C" int func_001E3950(void* p);
extern "C" f32 func_0017F480(void* p);
extern "C" int func_001D8910(void* p);
extern "C" int func_001E2B90(void* p);
extern "C" int func_001D8950(void* p);
extern "C" void func_001D82E0(void* p, int a, int b);
extern "C" int func_001E3750(void* p);
extern "C" void func_0032FDE0(SFB* s);
extern "C" int func_001856C0(void* p, int i);
extern "C" void func_001E3B50(void* p);
extern "C" void func_001856E0(void* p, int i);
extern "C" void func_001E39A0(void* p);
extern "C" SP func_00163F10(SFB* s, Str* str, f32 f);
extern "C" void func_00176D90(SFB* s);
extern "C" void func_0032FB80(SFB* s) {
    void* p = func_00164070(s);
    if (!func_001E3950(p)) {
        s->f74 -= func_0017F480(p);
        if (!func_001D8910(p)) {
            if (func_001E2B90(p)) {
                int x = func_001E2B90(p);
                func_001D82E0(p, x, func_001D8950(p));
                if (!func_001E3750(p)) { func_0032FDE0(s); return; }
            } else {
                if (s->f74 < 0.0f) { func_0032FDE0(s); return; }
            }
        } else {
            if (!func_001E3750(p)) { func_0032FDE0(s); return; }
        }
    } else {
        if (!func_001D8910(p)) { func_0032FDE0(s); return; }
    }
    if (func_001856C0(p, 0x2B)) {
        func_001E3B50(p);
        func_001856E0(p, 0x2A);
        s->f70 = 0;
        func_001E39A0(p);
        Str str;
        func_000DCC90(&str, D_00871A0C);
        func_00163F10(s, &str, 0.0f);
        func_000D2760(&str, -1);
    } else {
        func_001E3B50(p);
        func_00176D90(s);
    }
}
