#include "common.h"
struct It { void* p; };
struct Item {
    u32 w[3];
    u8 a;
    u8 b;
    char pad[2];
    f32 t;
    const char* c_str() const { return (w[0] & 1) ? (const char*)w[2] : (const char*)this + 1; }
};
class UnkVirt_0029EB60 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(f32 dt);
};
struct Self_0029EB60 {
    char pad0[4];
    u16 lc;
    u8 f6;
    char pad7;
    u32 f8;
    char mC[4];
    char m10[4];
    char m14[4];
    char pad18[8];
    UnkVirt_0029EB60 obj20;
    char pad24[0x154];
    char m178[0x70];
    s32 f1E8;
    char pad1EC[4];
    char* f1F0;
};
extern "C" s32 func_002E20B0(void* p);
extern "C" void func_0029E830(Self_0029EB60* self);
extern "C" s32 func_000DBBD0(void* p);
extern "C" void func_0029EF00(Self_0029EB60* self, const char* s, u8 a, u8 b, f32 t);
extern "C" void func_002A3090(It* r, void* l, It* i);
extern "C" void func_0020EF40(void* a, void* b, f32 dt);
extern "C" s32 func_0029EB60(Self_0029EB60* self, f32 dt) {
    It r;
    It tmp;
    char yf = 1;
    switch (self->lc) {
    case 0:
        if (self->f6 == 0) {
            while (!(func_002E20B0(self->mC) && func_002E20B0(self->m10) && func_002E20B0(self->m14))) {
                yf = 0;
                self->lc = 0xC4;
    case 0xC4:
                if (yf == 0) return 1;
            }
            func_0029E830(self);
        }
        while (1) {
            if (self->f1E8 && func_000DBBD0(&self->obj20) == 0) {
                Item* it = (Item*)(self->f1F0 + 8);
                func_0029EF00(self, it->c_str(), it->a, it->b, it->t);
                tmp.p = self->f1F0;
                func_002A3090(&r, &self->f1E8, &tmp);
            }
            if (self->f8 & 1) func_0020EF40(self->m178, &self->obj20, dt);
            if (self->f8 & 2) self->obj20.v11(dt);
            yf = 0;
            self->lc = 0xDA;
    case 0xDA:
            if (yf == 0) return 1;
        }
    }
    self->lc = 0;
    return 3;
}
