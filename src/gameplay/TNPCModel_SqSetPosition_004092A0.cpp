#include "common.h"
extern "C" char D_007F6C70[];
extern "C" s32 func_00119AD0(void* L);
extern "C" s32 sq_throwerror(void* L, char* m);
extern "C" s32 sq_getinstanceup_Wrapper(void* L, s32 n);
extern "C" void* sq_getinstanceup_Wrapper2(void* L, s32 i);
extern "C" void func_001F9760(void* d, const void* s);
class CVector;
extern "C" CVector* func_00317830(void* o);
extern "C" void func_00409380(char* self, CVector* v);
class CVector { public: f32 x, y, z; CVector(const CVector* s) { func_001F9760(this, s); } virtual ~CVector() {} };
struct Z {};
inline bool get(void* p, void*& v, Z) {
    if (sq_getinstanceup_Wrapper(p, 2)) {
        v = sq_getinstanceup_Wrapper2(p, 2);
        return true;
    }
    return false;
}
extern "C" s32 TNPCModel_SqSetPosition(char* self, void* L) {
    if (func_00119AD0(L) != 2) return sq_throwerror(L, D_007F6C70);
    void* o;
    if (!get(L, o, Z())) return sq_throwerror(L, D_007F6C70);
    CVector t(func_00317830(o));
    func_00409380(self, &t);
    return 0;
}
/* TNPCModel_SqSetPosition was func_004092A0 (address 0x004092A0); evidence: analysis/naming/names.csv */
