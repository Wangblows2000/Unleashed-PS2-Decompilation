#include "common.h"
class V { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(f32); virtual void v12(); virtual void v13(f32); };
extern "C" void func_002AEAF0(int, void*);
extern "C" void func_002AEB30(int, void*);
extern "C" void func_002AEB60(int);
extern "C" void func_002AEBC0(int);
extern "C" void func_002784C0(char* self) {
    if (*(int*)(self + 0xD8)) {
        func_002AEAF0(*(int*)(self + 0xD8), self + 0x520);
        func_002AEB30(*(int*)(self + 0xD8), self + 0x530);
        func_002AEB60(*(int*)(self + 0xD8));
        func_002AEBC0(*(int*)(self + 0xD8));
    }
    V* o = *(V**)(self + 0xE8);
    if (o) {
        if (*(int*)(self + 0xC0)) o->v13(*(f32*)(self + 0xCC));
        else o->v11(*(f32*)(self + 0xCC));
    }
}
