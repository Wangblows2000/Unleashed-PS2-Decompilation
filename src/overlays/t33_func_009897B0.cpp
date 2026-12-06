#include "common.h"
class boost_detail_sp_counted_base_LANCER {
public:
    long use; long weak;
    virtual ~boost_detail_sp_counted_base_LANCER();
    virtual void dispose();
    virtual void destroy();
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
struct Count {
    boost_detail_sp_counted_base_LANCER* pi;
    Count(const Count& r) : pi(r.pi) { if (pi != 0) pi->use++; }
    ~Count() { if (pi != 0) pi->release(); }
};
struct SP {
    void* px;
    Count pn;
};
struct P7 { f32 v[7]; };
struct D { u8 p[0x20]; f32 v[7]; };
struct S { u8 p0[0x20]; u8 u20[0x9E0 - 0x20]; u32 u9E0; u8 p1[0xF80 - 0x9E4]; D dF80; u8 p2[0x1000 - 0xFBC]; D d1000; u8 p3[0x1080 - 0x103C]; D d1080; };
extern void* D_00872F48;
extern "C" char D_0099D460[];
extern "C" s32 func_001ED750(void*, s32, s32);
extern "C" SP func_00994060(D*);
extern "C" void InvokeTargetByIdWithFileLine(void*, const char*, s32, s32, SP);
extern "C" s32 func_009897B0(S* s, const P7* in) {
    P7 p = *in;
    D* d = 0;
    switch (s->u9E0) {
    case 0: case 3: case 5: case 6:
        d = &s->dF80;
        break;
    case 1: case 4:
        d = &s->d1000;
        break;
    case 2:
        d = &s->d1080;
        break;
    }
    if (p.v[0] != -1.0f) d->v[0] = p.v[0];
    if (p.v[1] != -1.0f) d->v[1] = p.v[1];
    if (p.v[2] != -1.0f) d->v[2] = p.v[2];
    if (p.v[1] != -1.0f) d->v[3] = p.v[3];
    if (p.v[4] != -1.0f) d->v[4] = p.v[4];
    if (p.v[5] != -1.0f) d->v[5] = p.v[5];
    if (p.v[6] != -1.0f) d->v[6] = p.v[6];
    SP r = func_00994060(d);
    InvokeTargetByIdWithFileLine(s->u20, D_0099D460, 0x8FE, func_001ED750(D_00872F48, 0, 0), r);
    return 1;
}
