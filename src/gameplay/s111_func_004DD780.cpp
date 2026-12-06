#include "common.h"
extern "C" void func_000D6BF0(void*);
class CD_TObject { public: char pad[0x1C]; virtual ~CD_TObject(); };
class UnkVirt_004DD780 { public: virtual ~UnkVirt_004DD780(); };
struct CD_000FD0C0 { char pad[0x30]; ~CD_000FD0C0(); };
struct CD_DisplayerBase { char pad[0x2C]; ~CD_DisplayerBase(); };
struct CD_NNTexList { char pad[0x20]; ~CD_NNTexList(); };
class CScenarioActor : public CD_TObject {
public:
    char g[0x10];
    CD_000FD0C0 m30;
    UnkVirt_004DD780* p60;
    CD_DisplayerBase m64;
    CD_NNTexList m90;
    virtual ~CScenarioActor();
    void operator delete(void* p) { func_000D6BF0(p); }
};
CScenarioActor::~CScenarioActor() {
    if (p60) { delete p60; p60 = 0; }
}
