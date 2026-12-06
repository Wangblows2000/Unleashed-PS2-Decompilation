#include "common.h"
#ifndef DEF_W8_SP
#define DEF_W8_SP
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
};
#endif
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_000DCC90_000D2760(u32 a);
    ~CO_000DCC90_000D2760();
};
class UnkVirt_0032FF30 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(s32 n);
};
struct S32 { char pad[0x70]; u8 f70; char pad2[3]; f32 f74; };
extern u32 D_00871A10;
extern u32 D_00871A14;
extern u32 D_00871A1C;
extern "C" UnkVirt_0032FF30* func_00164070(S32* s);
extern "C" s32 func_001D8910(UnkVirt_0032FF30* p);
extern "C" void func_00330200(S32* s);
extern "C" s32 func_001E6A50(UnkVirt_0032FF30* p);
extern "C" s32 func_001DBE80(UnkVirt_0032FF30* p, S32* s, s32* k);
extern "C" void func_00183060(UnkVirt_0032FF30* p, const CO_000DCC90_000D2760& a);
extern "C" void func_00176D90(S32* s);
extern "C" f32 func_0016E3B0(UnkVirt_0032FF30* p);
extern "C" UnkSharedPtr func_00163F10(S32* p, const CO_000DCC90_000D2760& a, f32 f);
extern "C" void CSonicStateWallWalk_Update(S32* s) {
    UnkVirt_0032FF30* p = func_00164070(s);
    if (!func_001D8910(p)) {
        func_00330200(s);
        return;
    }
    if (func_001E6A50(p)) {
        s->f70 = 1;
        func_00163F10(s, CO_000DCC90_000D2760(D_00871A10), 0.0f);
        return;
    }
    s32 k;
    if (func_001DBE80(p, s, &k)) {
        switch (k) {
        case 1:
            s->f70 = 0;
            func_00163F10(s, CO_000DCC90_000D2760(D_00871A1C), 0.0f);
            break;
        case 2:
            func_00183060(p, CO_000DCC90_000D2760(D_00871A14));
            break;
        }
        return;
    }
    func_00176D90(s);
    f32 old = s->f74;
    s->f74 = func_0016E3B0(p);
    if (old <= 10.0f && 10.0f < s->f74) {
        p->v41(1);
    } else if (old <= 50.0f && 50.0f < s->f74) {
        p->v41(1);
    }
}
/* CSonicStateWallWalk_Update was func_0032FF30 (address 0x0032FF30); evidence: analysis/naming/names.csv */
