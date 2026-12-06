#include "common.h"
extern "C" void func_000D6BF0(void*);
inline void operator delete(void* p) { func_000D6BF0(p); }
class CD_000E45D0 { public: char pad[0x1C]; virtual ~CD_000E45D0(); };
class CD_000D2850 { public: char pad[0x10]; ~CD_000D2850(); };
class CD_000D2760 { public: char pad[0x10]; ~CD_000D2760(); };
class CD_003171F0 { public: char pad[0x20]; ~CD_003171F0(); };
class CD_002BD000 { public: char pad[4]; ~CD_002BD000(); };
class Y44 : public CD_002BD000 { public: ~Y44() {} };
class X44 : public Y44 { public: ~X44() {} };
struct Sub4 { char pad[0x10]; CD_000D2760 s; ~Sub4() {} };
struct Owned { char pad0[4]; Sub4 s4; CD_003171F0 m24; X44 m44; };
class FreeCursor : public CD_000E45D0 {
public:
    CD_000D2850 m20;
    char pad30[0x4C - 0x30];
    Owned* p;
    virtual ~FreeCursor();
};
FreeCursor::~FreeCursor() { delete p; }
