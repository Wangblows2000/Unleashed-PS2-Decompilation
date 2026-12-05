#include "common.h"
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
extern "C" void func_000DCC90(void* s, const char* p);
extern "C" void func_000D2760(void* s, s32 f);
struct Str {
    u32 b[3];
    Str(const char* p) { func_000DCC90(this, p); }
    Str(const Str& o);
    ~Str() { func_000D2760(this, -1); }
};
extern "C" const char* D_007FD1E0[];
extern "C" const char* D_007FD1F0[];
extern "C" const char* D_007FD200[];
extern "C" const char* D_007FD210[];
extern "C" const char* D_007FD220[];
extern "C" const char* D_007FD230[];
extern "C" const char* D_007FD240[];
extern "C" UnkSharedPtr func_001620C0(void* o, const Str& s, f32 t);
extern "C" void func_004708C0(char* self, u8 st) {
    *(s32*)(self + 0x364) = 0x40000000;
    *(u8*)(self + 0x569) = *(u8*)(self + 0x568);
    self[0x568] = st;
    switch (st) {
    case 0: func_001620C0(self + 0x504, Str(D_007FD1E0[0]), 0.0f); break;
    case 1: case 2: case 3: func_001620C0(self + 0x504, Str(D_007FD1F0[0]), 0.0f); break;
    case 4: case 5: case 6: func_001620C0(self + 0x504, Str(D_007FD200[0]), 0.0f); break;
    case 7: func_001620C0(self + 0x504, Str(D_007FD210[0]), 0.0f); break;
    case 8: case 9: func_001620C0(self + 0x504, Str(D_007FD220[0]), 0.0f); break;
    case 10: func_001620C0(self + 0x504, Str(D_007FD240[0]), 0.0f); break;
    case 11: func_001620C0(self + 0x504, Str(D_007FD230[0]), 0.0f); break;
    }
}
