#include "common.h"
extern "C" void func_000D6BF0(void*);
inline void operator delete(void* p) { func_000D6BF0(p); }
class CD_TObject { public: char pad[0x1C]; virtual ~CD_TObject(); };
class CD_DisplayerBase { public: char pad[0x10]; ~CD_DisplayerBase(); };
class CD_000D2760 { public: char pad[0x10]; ~CD_000D2760(); };
class CD_CVectorSq { public: char pad[0x20]; ~CD_CVectorSq(); };
class CD_002BD000 { public: char pad[4]; ~CD_002BD000(); };
class Y44 : public CD_002BD000 { public: ~Y44() {} };
class X44 : public Y44 { public: ~X44() {} };
struct Sub4 { char pad[0x10]; CD_000D2760 s; ~Sub4() {} };
struct Owned { char pad0[4]; Sub4 s4; CD_CVectorSq m24; X44 m44; };
class FreeCursor : public CD_TObject {
public:
    CD_DisplayerBase m20;
    char pad30[0x4C - 0x30];
    Owned* p;
    virtual ~FreeCursor();
};
FreeCursor::~FreeCursor() { delete p; }
