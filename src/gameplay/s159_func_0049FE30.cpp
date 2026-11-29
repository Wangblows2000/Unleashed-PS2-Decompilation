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
struct SC {
    UnkSpCountedBase* pi_;
    SC() : pi_(0) {}
    SC(const SC& r) : pi_(r.pi_) { if (pi_ != 0) pi_->add_ref_copy(); }
    ~SC() { if (pi_ != 0) pi_->release(); }
};
struct SP {
    void* px;
    SC pn;
    SP() : px(0), pn() {}
    SP(const SP& r) : px(r.px), pn(r.pn) {}
};
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern f32 D_008702D4;
extern "C" C_0084A2C0 func_0016E680(void*);
extern "C" void func_001E80D0(void*);
extern "C" void func_001E74D0(void*);
extern "C" int func_001DDBD0(void*, void*, C_0084A2C0*, void*, void*);
extern "C" int func_001E8220(void*);
extern "C" SP func_001E95D0(void*, int*);
extern "C" int func_001E81E0(void*);
extern "C" u8 func_0016E8B0(void*, void*, int, int, SP*);
extern char D_00801AB0[];
extern "C" void func_0049FE30(char* self) {
    C_0084A2C0 v = func_0016E680(self);
    func_001E80D0(self);
    func_001E74D0(self);
    if (func_001DDBD0(self, self + 0xEC0, &v, self + 0x1474, self + 0x1490)) {
        u8 r;
        {
            int x = func_001E8220(self);
            SP a = func_001E95D0(self + 0xED0, &x);
            SP b = a;
            r = func_0016E8B0(self, D_00801AB0, 0x560, func_001E81E0(self), &b);
        }
        if (!r) func_001E80D0(self);
        *(f32*)(self + 0xED4) -= D_008702D4;
    }
}
