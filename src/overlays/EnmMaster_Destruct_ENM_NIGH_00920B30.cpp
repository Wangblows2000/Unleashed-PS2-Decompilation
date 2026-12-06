#include "common.h"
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
struct SC { Cnt* pi_; };
struct SP { void* px; SC pn; };
class RB { public: virtual void del(s32 f); };
class R : public RB { public: u16 h4; s16 h6; };
extern "C" {
extern u8 D_00868D60[];
extern u8 D_00868D90[];
extern u8 D_00866548[];
void func_00921310(u8* p);
void func_00921350(u8* p);
void NNTexList_Destruct(void* p, s32 f);
void NNOptMotionObject_Destruct(void* p, s32 f);
void CVector_Destruct56(void* p, s32 f);
void func_0029BB80(void* p, s32 f);
void func_0041BB40(void* p, s32 f);
void func_00405C70(void* p, s32 f);
void func_00388DD0(void* p, s32 f);
void EnemyOpt_Destruct(void* p, s32 f);
void func_000D6BF0(void* p);
}
inline void RefReset(R** pp) {
    R* r = *pp;
    if (r) {
        if (r->h4) {
            if (--r->h6 == 0 && r) r->del(1);
        }
        *pp = 0;
    }
}
inline void VD(u8* v) { if (v) *(void**)(v + 0xC) = D_00866548; }
extern "C" u8* EnmMaster_Destruct_ENM_NIGH(u8* p, s16 f) {
    if (p) {
        *(void**)(p + 0x1C) = D_00868D60;
        *(void**)(p + 0x48) = D_00868D90;
        func_00921310(p);
        func_00921350(p);
        RefReset((R**)(p + 0xA38));
        {
            R* q = *(R**)(p + 0xA3C);
            if (q) {
                if (q) q->del(1);
                *(R**)(p + 0xA3C) = 0;
            }
        }
        RefReset((R**)(p + 0xA40));
        NNTexList_Destruct(p + 0xF10, -1);
        NNOptMotionObject_Destruct(p + 0xDC0, -1);
        VD(p + 0xD10);
        VD(p + 0xD00);
        VD(p + 0xCF0);
        VD(p + 0xCE0);
        VD(p + 0xCD0);
        VD(p + 0xCC0);
        VD(p + 0xCB0);
        CVector_Destruct56(p + 0xB40, -1);
        func_0029BB80(p + 0xB00, -1);
        func_0041BB40(p + 0xA88, -1);
        func_00405C70(p + 0xA80, -1);
        if (p + 0xA50) VD(p + 0xA70);
        func_00388DD0(p + 0xA30, -1);
        if (p + 0xA28) {
            if (p + 0xA2C) {
                Cnt* pi = *(Cnt**)(p + 0xA2C);
                if (pi) pi->release();
            }
        }
        EnemyOpt_Destruct(p, 0);
        if (f > 0) func_000D6BF0(p);
    }
    return p;
}
