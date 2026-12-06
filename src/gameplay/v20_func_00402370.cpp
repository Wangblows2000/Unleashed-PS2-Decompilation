#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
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
extern "C" CVector func_001F9D00(void*);
extern "C" CVector func_001F9CF0(void*);
extern "C" CVector func_001F93C0(const CVector&);
extern "C" s32 func_004022D0(Obj*, u8);
extern "C" SP Message_MsgGetReactionPlateActorID_MakeSharedPtr(void*, void*);
extern "C" void func_0010BEE0(void*, const char*, s32, s32, SP*);
extern "C" CVector func_0016F6D0(const CVector&, f32);
extern "C" CVector func_000ED300(const CVector&, const CVector&);
extern "C" CVector func_000DB420(CVector*, const CVector&);
extern "C" SP2 Message_MsgHitReactionPlate_MakeSharedPtr(s32*, CVector*, CVector*, s32*);
extern "C" void func_0010BD30(void*, const char*, s32, void*, SP2*, f32);
extern "C" void GimSonicReactionPlate_SendMsgHitReactionPlate(Obj* s) {
    void* h = func_001ED750(D_00872F48, 0, 0);
    CVector pos = func_001F9D00(s->mC0);
    CVector dir = func_001F93C0(func_001F9CF0(s->mC0));
    s32 k = func_004022D0(s, s->b220);
    SP sp = Message_MsgGetReactionPlateActorID_MakeSharedPtr(s->m1A4, s->m1AC);
    { SP c = sp; func_0010BEE0(s->m20, D_007F6390, 0x1B2, 5, &c); }
    if (!sp.px->m18) return;
    s32 n = s->n1A0;
    if (n == 1 || n == 2 || n == 3 || n == 4 || n == 6) {
        func_000DB420(&pos, func_000ED300(pos, func_0016F6D0(dir, 0.5f)));
    }
    SP2 r = Message_MsgHitReactionPlate_MakeSharedPtr(&k, &pos, &dir, &sp.px->m18);
    { SP2 c = r; func_0010BD30(s->m20, D_007F6390, 0x1C1, h, &c, 0.0f); }
}
/* GimSonicReactionPlate_SendMsgHitReactionPlate was func_00402370 (address 0x00402370); evidence: analysis/naming/names.csv */
