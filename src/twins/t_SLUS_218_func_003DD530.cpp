#include "common.h"
extern "C" void* func_002D6230(void* p);
extern "C" int func_0018FD90(void* p);
class UnkVirt_003DD530 { public: char pad[0]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual int v27(); };
struct S { char pad[0x20]; void* o; };
extern "C" int func_003DD530(S* s) {
    UnkVirt_003DD530* t = (UnkVirt_003DD530*)func_002D6230(s->o);
    int r = 0x11;
    switch (t->v27()) {
    case 1: r = 0x11; break;
    case 2: r = 0x12; break;
    case 3: r = 0x13; break;
    case 4: r = 0x14; break;
    case 5: r = 0x15; break;
    case 6: r = 0x15; break;
    case 7: r = 0x15; break;
    case 8: r = 0x15; break;
    }
    if (func_0018FD90(t)) r = 0x14;
    return r;
}
