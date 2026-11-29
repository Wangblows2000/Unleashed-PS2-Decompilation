#include "common.h"
class R_009112D0 { public: virtual ~R_009112D0(); u16 f4; s16 c6; };
class D_009112D0 { public: virtual ~D_009112D0(); };
struct S_009112D0 {
    u8 pad0[0xA6C];
    R_009112D0* rA6C;
    D_009112D0* dA70;
    R_009112D0* rA74;
    u8 padA78[0xD64 - 0xA78];
    R_009112D0* rD64;
    u8 padD68[0xFB4 - 0xD68];
    R_009112D0* rFB4;
    void* qFB8[2];
    D_009112D0* dFC0[2];
    u8 padFC8[0x114C - 0xFC8];
    s32 f114C;
};
extern "C" {
extern void* D_00872F48;
void func_0023ACA0(void* s);
void func_00278190(void* s);
void func_001ECFC0(void* m, void* p);
void func_005F4340(void* p);
}
inline void Rel(R_009112D0*& r) {
    R_009112D0* p = r;
    if (p) {
        if (p->f4) {
            if (--p->c6 == 0) delete p;
        }
        r = 0;
    }
}
template <class T> inline void SafeDelete(T*& p) {
    if (p) {
        delete p;
        p = 0;
    }
}
extern "C" void func_009112D0(S_009112D0* s) {
    func_0023ACA0(s);
    if (s->dFC0) func_00278190(s);
    Rel(s->rFB4);
    Rel(s->rD64);
    for (s32 i = 0; i < 2; i++) {
        if (s->dFC0[i]) {
            func_001ECFC0(D_00872F48, s->dFC0[i]);
            SafeDelete(s->dFC0[i]);
            s->dFC0[i] = 0;
        }
        if (s->qFB8[i]) {
            func_005F4340(s->qFB8[i]);
            s->qFB8[i] = 0;
        }
    }
    Rel(s->rA6C);
    SafeDelete(s->dA70);
    Rel(s->rA74);
    s->f114C = 0;
}
