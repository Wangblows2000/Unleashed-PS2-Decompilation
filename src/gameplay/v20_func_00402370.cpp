#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct Cnt {
    long use_count_;
    long weak_count_;
    virtual ~Cnt();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            if (--weak_count_ == 0) destroy();
        }
    }
};
struct SC {
    Cnt* pi_;
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) ++pi_->use_count_; }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct P { char pad[0x18]; s32 m18; };
struct SP { P* px; SC pn; };
struct SP2 { void* px; SC pn; };
struct Obj { char pad0[0x20]; char m20[0xA0]; char mC0[0xE0]; s32 n1A0; char m1A4[8]; char m1AC[0x74]; u8 b220; };
extern "C" char D_007F6390[];
extern "C" void* D_00872F48;
extern "C" void* func_001ED750(void*, s32, s32);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" C_0084A2C0 func_001F9CF0(void*);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0&);
extern "C" s32 func_004022D0(Obj*, u8);
extern "C" SP func_00402AD0(void*, void*);
extern "C" void func_0010BEE0(void*, const char*, s32, s32, SP*);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0*, const C_0084A2C0&);
extern "C" SP2 func_00402C80(s32*, C_0084A2C0*, C_0084A2C0*, s32*);
extern "C" void func_0010BD30(void*, const char*, s32, void*, SP2*, f32);
extern "C" void func_00402370(Obj* s) {
    void* h = func_001ED750(D_00872F48, 0, 0);
    C_0084A2C0 pos = func_001F9D00(s->mC0);
    C_0084A2C0 dir = func_001F93C0(func_001F9CF0(s->mC0));
    s32 k = func_004022D0(s, s->b220);
    SP sp = func_00402AD0(s->m1A4, s->m1AC);
    { SP c = sp; func_0010BEE0(s->m20, D_007F6390, 0x1B2, 5, &c); }
    if (!sp.px->m18) return;
    s32 n = s->n1A0;
    if (n == 1 || n == 2 || n == 3 || n == 4 || n == 6) {
        func_000DB420(&pos, func_000ED300(pos, func_0016F6D0(dir, 0.5f)));
    }
    SP2 r = func_00402C80(&k, &pos, &dir, &sp.px->m18);
    { SP2 c = r; func_0010BD30(s->m20, D_007F6390, 0x1C1, h, &c, 0.0f); }
}
