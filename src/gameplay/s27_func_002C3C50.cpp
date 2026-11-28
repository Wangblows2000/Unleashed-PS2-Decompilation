#include "common.h"
class B { public: char pad[8]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(char); virtual void v20(char); virtual int v21(char, int, int); virtual void v22(char, int, int); };
extern "C" B* func_002C3480(void*);
extern "C" void func_002C3C50(char* self) {
    int k = *(int*)(self + 0x28);
    switch (k) {
    case 8:
    case 3:
    case 4:
    case 5: {
        B* o = func_002C3480(self);
        if (o) o->v20(self[0x20]);
        break;
    }
    }
    *(int*)(self + 0x24) &= ~0x100;
}
