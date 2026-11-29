#include "common.h"
class UnkVirt_0049A3E0 { public: virtual ~UnkVirt_0049A3E0() {} };
extern "C" void func_001BFB80(char*);
extern "C" void func_00491650();
extern "C" void func_00498B70();
extern "C" void func_00494E40();
extern "C" void func_0049A3E0(char* self) {
    func_001BFB80(self);
    UnkVirt_0049A3E0* p = *(UnkVirt_0049A3E0**)(self + 0x650);
    if (p) {
        delete p;
        *(UnkVirt_0049A3E0**)(self + 0x650) = 0;
    }
    func_00491650();
    func_00498B70();
    func_00494E40();
}
