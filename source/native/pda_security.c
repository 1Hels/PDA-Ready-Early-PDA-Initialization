/* Per-module stack cookie initialization for freestanding Windows DLLs.
   Called at DLL_PROCESS_ATTACH before any stack-protected function runs.
   Kept in a separate file compiled without stack protector and marked
   no_stack_protector so it cannot depend on the cookie it is initializing. */
typedef unsigned long long u64;
typedef unsigned long D;
typedef void* U;
#define IMP __declspec(dllimport)
IMP D GetCurrentProcessId(void);
IMP D GetCurrentThreadId(void);
IMP u64 GetTickCount64(void);
IMP int QueryPerformanceCounter(u64*);
extern volatile u64 __security_cookie;

static u64 mix64(u64 x) {
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    x *= 0xc4ceb9fe1a85ec53ULL;
    x ^= x >> 33;
    return x;
}

__attribute__((no_stack_protector))
void __security_init_cookie(void) {
    u64 q = 0;
    u64 v = GetTickCount64();
    v ^= ((u64)GetCurrentProcessId() << 32) | (u64)GetCurrentThreadId();
    if (QueryPerformanceCounter(&q)) v ^= q;
    v ^= (u64)(U)&q;
    v ^= (u64)(U)&__security_cookie;
    v = mix64(v);
    if (!v || v == 0x2B992DDFA232ULL) v = 0x5A17C0DE9E3779B9ULL;
    __security_cookie = v;
}
