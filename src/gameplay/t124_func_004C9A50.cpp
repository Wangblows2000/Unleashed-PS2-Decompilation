#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
class CO_000DCC90_000D2760 { public: char pad[0xC]; CO_000DCC90_000D2760(const char* s); ~CO_000DCC90_000D2760(); };
typedef CO_000DCC90_000D2760 Str;
class Cnt { public: s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy();
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } } };
struct Count { Cnt* pi; ~Count() { if (pi) pi->release(); } };
struct SP { void* px; Count pn; };
class E {
public:
    virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();
    virtual void v36(s32 a);
    virtual void v37(s32 a, f32 b);
};
struct Hit { C_0084A2C0 pos; C_0084A2C0 nrm; f32 t; char pad[0xC]; };
struct O { char pad[0x70]; u8 b70; u8 b71; };
extern "C" {
E* func_00164070(O*);
s32 func_0018FD90(E*);
SP func_00163F10(O*, const Str&, f32);
C_0084A2C0 func_0016DE60(E*);
C_0084A2C0 func_00189010(E*);
C_0084A2C0 func_0016F6D0(C_0084A2C0*, f32);
C_0084A2C0 func_000ED2F0(C_0084A2C0*, C_0084A2C0*);
C_0084A2C0 func_000ED300(C_0084A2C0*, C_0084A2C0*);
s32 func_00182E80(E*, Hit*, C_0084A2C0*, C_0084A2C0*, void*);
void func_0016E2C0(E*, s32);
s32 func_0016E230(E*);
s32 func_004C9DD0(O*);
void func_004C9DC0(O*);
s32 func_001DC0C0(E*, O*);
void func_00176D90(O*);
extern char* D_00872754;
extern void* D_00872FAC;
}
extern "C" void func_004C9A50(O* self) {
    E* e = func_00164070(self);
    if (!func_0018FD90(e)) {
        func_00163F10(self, Str(D_00872754), 0.0f);
        return;
    }
    {
        C_0084A2C0 a = func_000ED2F0(&func_0016DE60(e), &func_0016F6D0(&func_00189010(e), 0.5f));
        C_0084A2C0 b = func_000ED300(&a, &func_0016F6D0(&func_00189010(e), 10.0f));
        Hit h;
        if (func_00182E80(e, &h, &a, &b, D_00872FAC)) {
            if (self->b70) {
                func_0016E2C0(e, 1);
                self->b70 = 0;
            }
        } else if (!self->b70) {
            func_0016E2C0(e, 0xC0);
            self->b70 = 1;
        }
    }
    if (func_0016E230(e) == 0xBD || func_0016E230(e) == 0xBE || func_0016E230(e) == 0xBF) {
        if (!self->b71) {
            e->v36(0x2F);
            self->b71 = 1;
        }
    } else if (self->b71) {
        e->v37(0x2F, 0.0f);
        self->b71 = 0;
    }
    if (!func_004C9DD0(self)) {
        func_004C9DC0(self);
        if (!func_001DC0C0(e, self)) func_00176D90(self);
    }
}
