#include "common.h"
class SpCB { public: long use; long weak; virtual void v0(); virtual void dispose(); virtual void destroy();
    void add_ref() { ++use; }
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } } };
struct SC {
    SpCB* pi;
    SC(const SC& r) : pi(r.pi) { if (pi) pi->add_ref(); }
    ~SC() { if (pi) pi->release(); }
};
struct SP { void* px; SC pn; };
extern "C" char D_007ECCF0[];
extern "C" void* D_00872F48;
extern "C" char* D_008733D0;
extern "C" void* func_001ED750(void* o, s32 a, s32 b);
extern "C" SP Message_MsgDead_MakeSharedPtr();
extern "C" void InvokeTargetByIdWithFileLine(void*, char*, int, void*, SP);
static inline void lg(int line, int i) {
    SP s = Message_MsgDead_MakeSharedPtr();
    InvokeTargetByIdWithFileLine(D_008733D0 + 0x20, D_007ECCF0, line, func_001ED750(D_00872F48, i, 1), s);
}
extern "C" void func_0037B450(void* self) {
    if (D_008733D0 == 0) return;
    if (self != func_001ED750(D_00872F48, 0, 1) && self != func_001ED750(D_00872F48, 1, 1)) return;
    if (self != func_001ED750(D_00872F48, 0, 1)) {
        lg(0x409, 0);
    }
    if (self != func_001ED750(D_00872F48, 1, 1)) {
        lg(0x40C, 1);
    }
    *(int*)(D_008733D0 + 0x60) = 1;
    func_001ED750(D_00872F48, 0, 1);
}
