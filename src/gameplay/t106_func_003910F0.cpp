#include "common.h"
class UnkCB_003910F0 {
public:
    long use;
    long weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
};
struct SC39 {
    UnkCB_003910F0* pi;
    SC39(const SC39& r) : pi(r.pi) { if (pi != 0) pi->use++; }
    ~SC39() {
        UnkCB_003910F0* p = pi;
        if (p) {
            if (--p->use == 0) {
                p->dispose();
                if (--p->weak == 0) p->destroy();
            }
        }
    }
};
struct SP39 {
    void* px;
    SC39 pn;
};
struct S39 { char pad[0x10]; };
struct O39 { char pad[0xD0]; s32 wD0; };
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_00890DC0[];
extern "C" char D_007EED50[];
extern "C" char* D_00871B94;
extern "C" O39* func_00164070(void*);
extern "C" s32 func_001856C0(void*, s32);
extern "C" SP39 Message_MsgExternalTakeExit_MakeSharedPtr();
extern "C" void* func_00188BD0(void*);
extern "C" void func_0016E960(void*, const char*, s32, void*, f32, SP39);
extern "C" void func_000DCC90(S39*, const char*);
extern "C" void func_0016E5A0(void*, S39*);
extern "C" void func_000D2760(S39*, s32);
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void*, s32);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void* func_000E5540(void*, s32);
extern "C" void func_000E4B00(s32, void*);
extern "C" void func_001856E0(void*, s32);
static inline void* mgr() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00890DC0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" void func_003910F0(void* self) {
    O39* o = func_00164070(self);
    if (!func_001856C0(o, 0x20)) {
        SP39 sp = Message_MsgExternalTakeExit_MakeSharedPtr();
        func_0016E960(o, D_007EED50, 0x4C, func_00188BD0(o), 0.0f, sp);
    }
    S39 str;
    func_000DCC90(&str, D_00871B94);
    func_0016E5A0(o, &str);
    func_000D2760(&str, -1);
    s32 x = o->wD0;
    func_000E4B00(x, func_000E5540(mgr(), 6));
    func_001856E0(o, 0x35);
}
