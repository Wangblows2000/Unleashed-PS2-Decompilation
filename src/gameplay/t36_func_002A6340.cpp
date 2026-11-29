#include "common.h"
struct CC_00193BA0 { char b[16]; CC_00193BA0(); } __attribute__((aligned(16)));
struct W2A6340 { u64 a, b; };
extern "C" void func_00193B70(CC_00193BA0* v);
static inline CC_00193BA0 make2A6340() { CC_00193BA0 t; func_00193B70(&t); return t; }
class CC_002A6340 { public: CC_00193BA0 m; CC_002A6340(); };
CC_002A6340::CC_002A6340() {
    CC_00193BA0 u = make2A6340();
    *(W2A6340*)&m = *(W2A6340*)&u;
}
