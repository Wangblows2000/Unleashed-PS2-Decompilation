// near miss: 13/47, returned iterator copied via stack; one e copy not two
#include "common.h"
extern "C" int func_0067DA98(int c);
struct It {
    const char* p;
};
static inline bool operator==(It a, It b) { return a.p == b.p; }
static inline bool operator!=(It a, It b) { return !(a == b); }
extern "C" It func_002D2180(It s, It e) {
    s.p++;
    while (s != e && func_0067DA98(*s.p)) s.p++;
    if (s != e && *s.p == '$') s.p++;
    return s;
}
