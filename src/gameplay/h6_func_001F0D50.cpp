#include "common.h"
class H6R {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2(s32 a, s32 b);
};
extern "C" void func_00552350(void* p);
extern "C" void func_00558100(void);
extern "C" void func_000D6700(void* p);
extern "C" void func_001F0D50(u8* self) {
    H6R* p = *(H6R**)self;
    p->v2(0, 0);
    func_00552350(*(void**)self);
    func_00558100();
    if (*(void**)(self + 0xC) != 0) {
        func_000D6700(*(void**)(self + 0xC));
        *(void**)(self + 0xC) = 0;
    }
}
