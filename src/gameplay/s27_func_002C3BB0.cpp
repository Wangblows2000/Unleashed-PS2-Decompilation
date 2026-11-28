#include "common.h"
class B { public: char pad[8]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(char); };
extern "C" B* func_002C3480(void*);
extern "C" void func_002C3BB0(char* self) {
    int k = *(int*)(self + 0x28);
    switch (k) {
    case 2:
        if (*(int*)(self + 0x2C) != 3) {
            *(int*)(self + 0x24) |= 0x100;
            break;
        }
    case 3:
    case 4:
    case 5: {
        B* o = func_002C3480(self);
        if (o) o->v19(self[0x20]);
        break;
    }
    }
}
