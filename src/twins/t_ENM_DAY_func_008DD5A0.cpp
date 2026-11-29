#include "common.h"
extern "C" void func_00109270(void* p);
extern "C" void func_00108F90(void* p);
class V0 { public: virtual ~V0() {} };
struct R { u16 flag; s16 cnt; };
#define REL(off) { R* r = *(R**)(p + off); if (r) { if (*(u16*)((char*)r + 4)) { if (--*(s16*)((char*)r + 6) == 0) { V0* d = (V0*)r; delete d; } } *(void**)(p + off) = 0; } }
extern "C" void func_008DD5A0(char* p) {
    func_00109270(p);
    func_00108F90(p);
    REL(0x1F4)
    REL(0x1F8)
    REL(0x1FC)
}
