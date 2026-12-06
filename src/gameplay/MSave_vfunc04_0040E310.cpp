#include "common.h"
class UnkVirt_0040E310 { public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20();
};
extern "C" int func_0040E160(UnkVirt_0040E310* s);
extern "C" int func_004CA990();
extern "C" void MSave_vfunc04(UnkVirt_0040E310* s) {
    if (func_0040E160(s) == 1 || func_004CA990()) {
        s->v19();
        s->v20();
    }
}
/* MSave_vfunc04 was func_0040E310 (address 0x0040E310); evidence: analysis/naming/names.csv */
