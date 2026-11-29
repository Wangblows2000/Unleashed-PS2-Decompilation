#include "common.h"
class UnkBase_004BFA00 {
public:
    virtual ~UnkBase_004BFA00() {}
};
class UnkVirt_004BFA00 : public UnkBase_004BFA00 {
public:
    u16 a;
    s16 cnt;
};
extern "C" void func_00108F90(void* p);
extern "C" void func_004BFA00(u8* self) {
    UnkVirt_004BFA00* o = *(UnkVirt_004BFA00**)(self + 0x27C);
    if (o) {
        if (o->a) {
            if (--o->cnt == 0) {
                delete o;
            }
        }
        *(void**)(self + 0x27C) = 0;
    }
    func_00108F90(self);
}
