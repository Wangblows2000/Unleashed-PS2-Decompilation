#include "common.h"
class UnkVirt_001B3BF0 {
public:
    long use_count_;
    long weak_count_;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() { if (--weak_count_ == 0) destroy(); }
};
struct SC {
    UnkVirt_001B3BF0* pi_;
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP { void* px; SC pn; };
struct CO_000DCC90_000D2760 {
    u32 f; s32 n; char* p;
    CO_000DCC90_000D2760(const char* s);
    ~CO_000DCC90_000D2760();
};
typedef CO_000DCC90_000D2760 Str;
extern "C" f32 D_00872EAC;
extern "C" char* D_00870EE8;
extern "C" char* D_00870EEC;
extern "C" char* func_00164070(void* p);
extern "C" u8 func_001DC7A0(char* p);
extern "C" int func_00167510(void* t, int* h, f32* v, int id);
extern "C" f32 func_00167660(int h);
extern "C" f32 func_00164080(void* p);
extern "C" int func_0016DFC0(char* p, int f);
extern "C" f32 func_00184230(char* p);
extern "C" int func_001E0840(char* p);
extern "C" SP func_00163F10(f32 f, void* s, const Str& n);
extern "C" int func_00182E50(char* p);
extern "C" int func_001DB6B0(char* p, void* s);
extern "C" void func_002D62C0(char* p, int n);
extern "C" void func_002D6320(char* p, int n);
extern "C" void func_00176D90(void* s);
static inline f32 param(void* t, int id) {
    int h;
    f32 v;
    if (func_00167510(t, &h, &v, id)) return v * func_00167660(h);
    return D_00872EAC;
}
static inline bool ok(char* p) {
    if (func_0016DFC0(p, 0x1000) == 0) return true;
    return false;
}
extern "C" void func_001B3BF0(void* self) {
    char* pl = func_00164070(self);
    u8 sl = func_001DC7A0(pl);
    if (sl) {
        f32 a = param(*(void**)(pl + 0x114), 0xA0);
        if (func_00164080(self) > a) {
            bool r = false;
            if (func_0016DFC0(pl, 0x1000) == 0) r = true;
            if (r) {
                f32 b = param(*(void**)(pl + 0x114), 0x9D);
                if (func_00184230(pl) < b && !func_001E0840(pl)) {
                    func_00163F10(0.0f, self, Str(D_00870EE8));
                    return;
                }
            }
        }
    }
    f32 c = param(*(void**)(pl + 0x114), 0x9C);
    if (func_00184230(pl) < c && !func_001E0840(pl)) {
        func_00163F10(0.0f, self, Str(D_00870EEC));
    } else if (!sl || !func_00182E50(pl) || !func_001DB6B0(pl, self)) {
        if (func_00182E50(pl)) func_002D62C0(pl + 0x3FC, 0xC);
        else func_002D6320(pl + 0x3FC, 0xC);
        func_00176D90(self);
    }
}
