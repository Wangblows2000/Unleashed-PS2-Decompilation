#include "common.h"
extern "C" void func_000D6BF0(void*);
class CD_000E45D0 { public: char pad[0x1C]; virtual ~CD_000E45D0(); };
class UnkVirt_004DD780 { public: virtual ~UnkVirt_004DD780(); };
struct CD_000FD0C0 { char pad[0x30]; ~CD_000FD0C0(); };
struct CD_000D2850 { char pad[0x2C]; ~CD_000D2850(); };
struct CD_000DA130 { char pad[0x20]; ~CD_000DA130(); };
class CScenarioActor : public CD_000E45D0 {
public:
    char g[0x10];
    CD_000FD0C0 m30;
    UnkVirt_004DD780* p60;
    CD_000D2850 m64;
    CD_000DA130 m90;
    virtual ~CScenarioActor();
    void operator delete(void* p) { func_000D6BF0(p); }
};
CScenarioActor::~CScenarioActor() {
    if (p60) { delete p60; p60 = 0; }
}
