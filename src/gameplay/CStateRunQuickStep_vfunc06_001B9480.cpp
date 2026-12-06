#include "common.h"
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
    void weak_release() {
        if (--weak_count_ == 0) destroy();
    }
};
struct UnkSharedCount {
    UnkSpCountedBase* pi_;
    UnkSharedCount(const UnkSharedCount& r) : pi_(r.pi_) {
        if (pi_ != 0) pi_->add_ref_copy();
    }
    ~UnkSharedCount() {
        if (pi_ != 0) pi_->release();
    }
};
struct UnkSharedPtr {
    void* px;
    UnkSharedCount pn;
    UnkSharedPtr(const UnkSharedPtr& r) : px(r.px), pn(r.pn) {}
    ~UnkSharedPtr() {}
};
struct CO_000DCC90_000D2760 {
    u32 w0; char c[4]; char* p;
    CO_000DCC90_000D2760(char* s);
    ~CO_000DCC90_000D2760();
};
struct E { char pad[0xD0]; void* pD0; };
extern "C" {
E* func_00164070(void* p);
s32 func_001856C0(E* e, int n);
void func_001E3810(E* e);
void func_001856E0(E* e, int n);
void func_0016BED0(void* p, const UnkSharedPtr& sp);
void func_0016E5A0(E* e, const CO_000DCC90_000D2760& s);
void func_00185C20(E* e);
void func_00176E00(void* p);
UnkSharedPtr Message_MsgCameraEndQuickStep_MakeSharedPtr();
void* func_0016EA00(E* e);
void func_0016E960(E* e, char* s, int n, void* q, f32 f, UnkSharedPtr sp);
s32 func_00191D50(E* e, int n);
void func_00191D70(E* e);
}
extern char* D_00870F70;
extern char D_007B78A0[];
extern "C" void CStateRunQuickStep_vfunc06(char* self) {
    E* e = func_00164070(self);
    if (func_001856C0(e, 0x2B) && !*(u8*)(self + 0x93)) func_001E3810(e);
    func_001856E0(e, 0x2D);
    if (*(u8*)(self + 0x94)) {
        UnkSharedPtr sp = *(UnkSharedPtr*)(self + 0x98);
        func_0016BED0(e->pD0, sp);
    } else {
        CO_000DCC90_000D2760 s(D_00870F70);
        func_0016E5A0(e, s);
    }
    func_001856E0(e, 5);
    func_00185C20(e);
    func_001856E0(e, 0xC);
    func_00176E00(self);
    {
        UnkSharedPtr p = Message_MsgCameraEndQuickStep_MakeSharedPtr();
        func_0016E960(e, D_007B78A0, 0x1A3, func_0016EA00(e), 0.0f, p);
    }
    if (func_00191D50(e, 0xE)) func_00191D70(e);
}
/* CStateRunQuickStep_vfunc06 was func_001B9480 (address 0x001B9480); evidence: analysis/naming/names.csv */
