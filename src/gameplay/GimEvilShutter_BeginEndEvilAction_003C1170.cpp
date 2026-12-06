#include "common.h"
class CB {
public:
    s64 use;
    s64 weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void add_ref() { use++; }
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
struct SC {
    CB* pi;
    SC(const SC& o) : pi(o.pi) { if (pi) pi->add_ref(); }
    ~SC() { if (pi) pi->release(); }
};
struct SP { void* px; SC pn; };
extern "C" {
s32 func_001ED750(void* p, s32 a, s32 b);
SP Message_MsgEndEvilAction_MakeSharedPtr(const char* s);
void InvokeTargetByIdWithFileLine(void* p, const char* s, s32 n, s32 h, SP sp);
void func_003D82B0(void* p, s32 n);
void func_003D83D0(void* p, f32 f);
void func_003D82F0(void* p, s32 n);
void func_003D84C0(void* p, f32 f);
void func_003C18C0(void* p, s32 n);
extern void* D_00872F48;
extern char D_007F1FF0[];
extern char D_007F1FD0[];
void GimEvilShutter_BeginEndEvilAction(u8* self) {
    s32 h = func_001ED750(D_00872F48, 0, 0);
    {
        SP sp = Message_MsgEndEvilAction_MakeSharedPtr(D_007F1FF0);
        InvokeTargetByIdWithFileLine(self + 0x20, D_007F1FD0, 0x187, h, sp);
    }
    func_003D82B0(self + 0x1E8, 1);
    func_003D83D0(self + 0x1E8, 0.0f);
    func_003D82F0(self + 0x1E8, 0);
    func_003D84C0(self + 0x1E8, 1.0f);
    func_003C18C0(self, 0);
    func_003C18C0(self, 1);
    self[0x211]++;
}
}
/* GimEvilShutter_BeginEndEvilAction was func_003C1170 (address 0x003C1170); evidence: analysis/naming/names.csv */
