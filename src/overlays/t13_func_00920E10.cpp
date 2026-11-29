#include "common.h"
class UnkVirt_00920E10 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct Mtx { char b[0x40]; };
extern "C" void func_002F72F0(void* a, s32 b, void* c);
extern "C" void func_002F74B0(void* a, s32 b, void* c, void* d);
extern "C" void func_001FA490(Mtx* d, void* s);
extern "C" void func_001F9D70(Mtx* d, void* s);
extern "C" void func_00920E10(UnkVirt_00920E10* p, void* arg) {
    char* c = (char*)p;
    if (*(s32*)(c + 0xD94)) {
        func_002F72F0(c + 0xB40, 1, p);
        Mtx m;
        func_001FA490(&m, p->v24());
        func_001F9D70(&m, arg);
        func_002F74B0(c + 0xB40, 0, &m, p);
    } else {
        func_002F72F0(c + 0xB40, 0, p);
    }
}
