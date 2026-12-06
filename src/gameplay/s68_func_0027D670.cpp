#include "common.h"
extern "C" void func_000D6BF0(void*);
class CD_0027D7B0 { public: int pad; int n; void* arr; ~CD_0027D7B0(); };
class CD_000E45D0 { public: char pad[0x1C]; virtual ~CD_000E45D0(); };
struct S38 { char p[8]; void* ptr; ~S38() { if (ptr) func_000D6BF0(ptr); } };
struct S38b : S38 { ~S38b() {} };
struct S38c : S38b { ~S38c() {} };
struct S34 { int a; S38c b; int z; ~S34() {} };
struct W : CD_0027D7B0 { ~W() {} };
struct W2 : W { ~W2() {} };
struct Pad14 { char p[0x14]; };
class CTrickJumpQTE : public CD_000E45D0, public Pad14, public S34, public W2 {
public:
    virtual ~CTrickJumpQTE();
};
CTrickJumpQTE::~CTrickJumpQTE() {}
