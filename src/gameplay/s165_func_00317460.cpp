#include "common.h"
class CVector { public: f32 x, y, z; virtual ~CVector() {} };
extern "C" CVector func_0016FF70(void*);
extern "C" void CVectorSq_Construct4(void*, const CVector&);
extern "C" s32 func_00317460(void* self, char* o) {
    CVectorSq_Construct4(self, func_0016FF70(*(void**)(o + 4)));
    return 0;
}
