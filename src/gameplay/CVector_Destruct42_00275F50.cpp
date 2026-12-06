#include "common.h"
struct Base {
    long use_count_;
    long weak_count_;
    virtual ~Base();
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            if (--weak_count_ == 0) destroy();
        }
    }
};
class I3 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 f);
};
class I2 { public: u32 d[8]; };
class P2C { public: char pad[0x1C]; virtual ~P2C(); };
struct Node { u32 d[4]; };
extern I3 D_00877120;
extern I2 D_008771D0;
extern Node D_00881260;
extern Node D_00881250;
extern I3* D_00872CD8;
extern I2* D_00872C64;
extern s8 D_00872C48;
extern s8 D_00872C54;
extern "C" u8 D_0084A2C0[];
extern "C" {
void func_000FC870();
void TMainTask_Construct(I3*);
void TMainTask_Destruct();
void func_000D2F60(I2*);
void func_000D2F90();
void func_00539F80(void* m, void (*d)(), Node* b);
void func_000E5460(I3*);
void func_000E53B0(I3*);
void func_000D3100(I2*);
void func_000D9040(void*);
void func_0030A500(char*, int);
void func_002E1CD0(char*, int);
void func_000D2760(char*, int);
void FadeAdaptor_Destruct(char*, int);
void func_000D6BF0(void*);
}
static inline I3* i3() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00881260);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    return D_00872CD8;
}
static inline I2* i2() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(&D_008771D0);
            func_00539F80(&D_008771D0, func_000D2F90, &D_00881250);
            D_00872C54 = 1;
        }
        D_00872C64 = &D_008771D0;
    }
    return D_00872C64;
}
static inline void cnt_dt(Base** c) { if (c) { Base* pi = *c; if (pi) pi->release(); } }
static inline void sp_dt(char* p) { if (p) cnt_dt((Base**)(p + 4)); }
static inline void own_dt(P2C** p) { if (p) delete *p; }
static inline void v_dt(char* p) { if (p) *(void**)(p + 0xC) = D_0084A2C0; }
extern "C" char* CVector_Destruct42(char* self, s16 flag) {
    if (self) {
        func_000FC870();
        i3()->v3(1.0f);
        func_000E5460(i3());
        func_000E53B0(i3());
        func_000D3100(i2());
        func_000D9040(*(void**)self);
        func_0030A500(self + 0x54, -1);
        func_002E1CD0(self + 0x50, -1);
        v_dt(self + 0x40);
        func_000D2760(self + 0x34, -1);
        own_dt((P2C**)(self + 0x2C));
        sp_dt(self + 0x24);
        sp_dt(self + 0x1C);
        FadeAdaptor_Destruct(self + 8, -1);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* CVector_Destruct42 was func_00275F50 (address 0x00275F50); evidence: analysis/naming/names.csv */
