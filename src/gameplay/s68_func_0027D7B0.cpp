#include "common.h"
extern "C" void func_000D6BF0(void*);
class CD_00286430 { public: virtual ~CD_00286430(); };
class CSDLIB_RCPtr_CSDLIB_CScene : public CD_00286430 { public: int pad; virtual ~CSDLIB_RCPtr_CSDLIB_CScene() {} };
class CD_0027D7B0 {
public:
    int pad;
    int n;
    CSDLIB_RCPtr_CSDLIB_CScene* arr;
    ~CD_0027D7B0();
    void operator delete(void* p) { func_000D6BF0(p); }
};
CD_0027D7B0::~CD_0027D7B0() {
    CSDLIB_RCPtr_CSDLIB_CScene* e = arr + n;
    CSDLIB_RCPtr_CSDLIB_CScene* b = arr;
    while (b < e) { --e; if (e) e->CSDLIB_RCPtr_CSDLIB_CScene::~CSDLIB_RCPtr_CSDLIB_CScene(); }
    n = 0;
    if (arr) func_000D6BF0(arr);
}
