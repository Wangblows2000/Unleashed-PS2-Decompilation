#include "common.h"
extern "C" void CSDLIB_CTexListNN_Construct(void*, int);
class UnkVirt_004F67D0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(void*); };
extern "C" UnkVirt_004F67D0* func_0028DEE0();
class B_004F67D0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(void*);
};
class CSDLIB_CTexListPS2 : public B_004F67D0 {
public:
    char pad[0xC];
    void* m;
    virtual ~CSDLIB_CTexListPS2();
    void operator delete(void* p) { func_0028DEE0()->v4(p); }
};
CSDLIB_CTexListPS2::~CSDLIB_CTexListPS2() {
    if (m) { v7(m); m = 0; }
    CSDLIB_CTexListNN_Construct(this, 0);
}
/* CSDLIB_CTexListPS2_Construct2 was func_004F67D0 (address 0x004F67D0); evidence: analysis/naming/names.csv */
