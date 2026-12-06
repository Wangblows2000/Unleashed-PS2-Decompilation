#include "common.h"
class RC36 { public: virtual void v0(); virtual void v1(); s32 rc; };
struct Hd36 {
    u32 flags; RC36* p;
    ~Hd36() { if (flags & 0x08000000) { if (--p->rc == 0) p->v1(); } }
};
extern "C" void func_000D6BF0(void*);
class CD_SQRefCounted {
public:
    virtual ~CD_SQRefCounted();
};
class SQFunctionProto : public CD_SQRefCounted {
public:
    char pad[8];
    Hd36 a;
    Hd36 b;
    virtual ~SQFunctionProto();
    void operator delete(void* p) { func_000D6BF0(p); }
};
SQFunctionProto::~SQFunctionProto() {}
