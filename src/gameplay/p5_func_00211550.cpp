#include "common.h"
extern "C" u8 D_0084F600[];
extern "C" u8 D_0085F0D0[];
struct Arr {
    char* data;
    s32 size;
    s32 capFlags;
    char pad[0x4];
    char storage[0x100];
};
struct Coll {
    void* vt;
    f32 earlyOut;
    char pad8[0x8];
    Arr hits;
};
extern "C" Coll* hkpAllCdPointCollector_Construct2(Coll* p) {
    p->vt = D_0084F600;
    p->earlyOut = 3.40282e38f;
    p->vt = D_0085F0D0;
    int a = (int)p + 0x10;
    ((Arr*)a)->data = (char*)(a + 0x10);
    p->hits.size = 0;
    p->hits.capFlags = 0x80000008;
    p->hits.size = 0;
    p->earlyOut = 3.40282e38f;
    return p;
}
/* hkpAllCdPointCollector_Construct2 was func_00211550 (address 0x00211550); evidence: analysis/naming/names.csv */
