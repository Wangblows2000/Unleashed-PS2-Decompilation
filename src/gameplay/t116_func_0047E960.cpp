#include "common.h"
struct Cnt {
    long use; long weak;
    virtual void v0(); virtual void dispose(); virtual void destroy();
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } }
};
struct SC {
    Cnt* pi;
    ~SC() { if (pi != 0) pi->release(); }
};
struct SP { void* px; SC pn; };
struct CO_000DCC90_000D2760 {
    u32 f; u32 n; char* p;
    CO_000DCC90_000D2760(const char*);
    ~CO_000DCC90_000D2760();
};
typedef CO_000DCC90_000D2760 Str;
extern "C" char* func_00164070(char*);
extern "C" int func_001DC250(char*, char*);
extern "C" int func_001E0840(char*);
extern "C" int func_001E06C0(char*, char*);
extern "C" int func_001D8D80(char*, char*, int, int);
extern "C" int func_0016E260(char*);
extern "C" void func_00176D90(char*);
extern "C" SP func_00163F10(char*, const Str&, f32);
extern "C" const char* D_00872408;
extern "C" const char* D_00872404;
extern "C" void func_0047E960(char* self) {
    char* o = func_00164070(self);
    if (func_001DC250(o, self)) return;
    if (func_001E0840(o)) {
        func_00163F10(self, Str(D_00872408), 0.0f);
        return;
    }
    if (!func_001E06C0(o, self)) {
        if (func_001D8D80(o, self, 1, 0)) return;
        func_00163F10(self, Str(D_00872404), 0.0f);
    } else {
        if (func_0016E260(o)) {
            if (func_001D8D80(o, self, 1, 0)) return;
            func_00163F10(self, Str(D_00872404), 0.0f);
            return;
        }
        func_00176D90(self);
    }
}
