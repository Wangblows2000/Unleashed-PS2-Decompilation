#include "common.h"
class UnkVirt_001447D0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void Mark(void** chain);
};
struct SS { char pad[0x3C]; void* gc; };
extern "C" void func_00149EA0(void* a, void* b);
extern "C" void func_00149E70(void* a, void* b);
class UD {
public:
    virtual void v0();
    u32 ref;
    char p8[0xC];
    SS* ss;
    UnkVirt_001447D0* dlg;
    void Mark(void** chain) {
        if (!(ref & 0x80000000)) {
            ref |= 0x80000000;
            if (dlg) dlg->Mark(chain);
            func_00149EA0(&ss->gc, this);
            func_00149E70(chain, this);
        }
    }
};
extern "C" void SQUserData_vfunc02(UD* self, void** chain) {
    self->Mark(chain);
}
/* SQUserData_vfunc02 was func_001447D0 (address 0x001447D0); evidence: analysis/naming/names.csv */
