#include "common.h"
#ifndef DEF_W8_SP
#define DEF_W8_SP
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
    virtual void dispose() = 0;
    virtual void destroy();
    void add_ref_copy() { ++use_count_; }
    void release() {
        if (--use_count_ == 0) {
            dispose();
            weak_release();
        }
    }
    void weak_add_ref() { ++weak_count_; }
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount() : pi_(0) {}
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
    UnkSharedCount& operator=(const UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        if (tmp != pi_) {
            if (tmp != 0) tmp->add_ref_copy();
            if (pi_ != 0) pi_->release();
            pi_ = tmp;
        }
        return *this;
    }
    void swap(UnkSharedCount& r) {
        UnkSpCountedBase* tmp = r.pi_;
        r.pi_ = pi_;
        pi_ = tmp;
    }
};
template <class T> inline void unk_swap(T& a, T& b) {
    T tmp = a;
    a = b;
    b = tmp;
}
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr() : px(0), pn() {}
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    UnkSharedPtr(void* p, const UnkSharedCount& c) : px(p), pn(c) {}
    UnkSharedPtr& operator=(const UnkSharedPtr& r) {
        px = r.px;
        pn = r.pn;
        return *this;
    }
    void swap(UnkSharedPtr& o) {
        unk_swap(px, o.px);
        pn.swap(o.pn);
    }
    void reset() { UnkSharedPtr().swap(*this); }
};
#endif
struct CO_008D2510_008D3660 { u32 unk0, unk4, unk8; CO_008D2510_008D3660(u32 a); ~CO_008D2510_008D3660(); };
struct V3 { f32 v[3]; };
struct Obj {
    u8 pad0[0x520];
    u8 unk520[0x9DC - 0x520];
    s32 unk9DC;
    s32 unk9E0;
    u8 pad9E4[0x9E8 - 0x9E4];
    f32 unk9E8;
    f32 unk9EC;
    f32 unk9F0;
    u8 pad9F4[0xA24 - 0x9F4];
    u8 unkA24[0xA8C - 0xA24];
    s32 unkA8C;
    u8 padA90[0xB08 - 0xA90];
    s32 unkB08;
};
struct SeMgr { u8 on; u8 pad[3]; void* p4; };
extern "C" Obj* func_00164070(void* s);
extern "C" V3 func_001F97A0(void* p);
extern "C" SeMgr* D_00873264;
extern "C" s8 D_00873F94;
extern "C" u8 D_009481A0[];
extern "C" u8 D_00948650[];
extern "C" void func_002C2510(void* p);
extern "C" void func_002C2570(void* p);
extern "C" void func_00539F80(void* p, void (*d)(void*), void* c);
extern "C" void func_002C50D0(void* p, s32 id, V3* v);
extern "C" void func_008E2E80(Obj* o, s32 a);
extern "C" s32 func_00278970(Obj* o, f32 a, f32 b, f32 c);
extern "C" u32 D_0093DE88[];
extern "C" u32 D_0093DE50[];
extern "C" u32 D_0093DE60[];
extern "C" UnkSharedPtr func_001620C0(void* p, const CO_008D2510_008D3660& a, f32 f);
inline SeMgr* GetSe() {
    if (!D_00873264) {
        if (!D_00873F94) {
            func_002C2510((SeMgr*)D_009481A0);
            func_00539F80((SeMgr*)D_009481A0, func_002C2570, D_00948650);
            D_00873F94 = 1;
        }
        D_00873264 = (SeMgr*)D_009481A0;
    }
    return D_00873264;
}
inline void SePos(s32 id, V3* p) {
    SeMgr* m = GetSe();
    if (m && m->on && m->p4) {
        func_002C50D0(m->p4, id, p);
    }
}
inline void UpdSe(Obj* o, s32& id) {
    if (o->unkB08 != -1) {
        V3 p;
        p = func_001F97A0(o->unk520);
        id = o->unkB08;
        SePos(id, &p);
    }
}
extern "C" void EnmSpinnerBase_CStateIdle_vfunc05_ENM_DAY(u8* self) {
    s32 id;
    Obj* o = func_00164070(self);
    if (o->unkB08 != -1) {
        UpdSe(o, id);
    } else {
        func_008E2E80(o, 1);
    }
    if (!o->unkA8C) {
        if (func_00278970(o, o->unk9E8, o->unk9F0, o->unk9EC)) {
            switch (o->unk9DC) {
            case 0:
                o->unkA8C = 1;
                func_001620C0(o->unkA24, CO_008D2510_008D3660(D_0093DE88[o->unk9E0]), 0.0f);
                break;
            case 1:
                func_001620C0(o->unkA24, CO_008D2510_008D3660(D_0093DE50[0]), 0.0f);
                break;
            case 2:
                func_001620C0(o->unkA24, CO_008D2510_008D3660(D_0093DE60[0]), 0.0f);
                break;
            }
        }
    }
}
