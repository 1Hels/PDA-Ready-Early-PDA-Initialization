/* PDA Ready 1.2 ASI thin loader: shared core start only, no gameplay logic. */
typedef void* H; typedef unsigned long D; typedef unsigned long long U; typedef unsigned short W;
#define IMP __declspec(dllimport)
IMP H CreateThread(void*, U, D (*)(void*), void*, D, D*);
IMP D GetModuleFileNameW(H, W*, D);
IMP H CreateFileW(const W*, D, D, void*, D, D, H);
IMP int WriteFile(H, const void*, D, D*, void*);
IMP int CloseHandle(H);
IMP void OutputDebugStringW(const W*);
IMP D GetLastError(void);
IMP int PDA_StartWithEdition(unsigned);

static void append_log(const char* msg, D cap) {
    W debug[200]; W path[1024]; D len = 0, n; H f;
    const D limit = cap < 199 ? cap : 199;
    while (len < limit && msg[len]) { debug[len] = (W)(unsigned char)msg[len]; len++; }
    debug[len] = 0;
    OutputDebugStringW(debug);
    n = GetModuleFileNameW(0, path, 1024);
    if (!n || n >= 1000) return;
    while (n && path[n - 1] != L'\\') n--;
    if (!n) return;
    {
        const char tail[] = "PDAReady.log";
        D i = 0;
        while (tail[i]) { path[n + i] = (W)(unsigned char)tail[i]; i++; }
        path[n + i] = 0;
    }
    f = CreateFileW(path, 4, 3, 0, 4, 0x80, 0);
    if (f == (H)-1) return;
    { D w = 0; (void)WriteFile(f, msg, len, &w, 0); }
    (void)CloseHandle(f);
}

static D launch(void* unused) {
    (void)unused;
    if (PDA_StartWithEdition(1)) return 0;
    append_log("PDA_BOOTSTRAP_FAILURE ASI CORE_START\r\n", 40);
    return 1;
}

extern void __security_init_cookie(void);
__attribute__((no_stack_protector))
int DllMain(H module, D reason, void* reserved) {
    (void)module; (void)reserved;
    if (reason == 1) {
        __security_init_cookie();
        H t = CreateThread(0, 0, launch, 0, 0, 0);
        if (t) (void)CloseHandle(t);
        else append_log("PDA_BOOTSTRAP_FAILURE ASI LAUNCH_THREAD\r\n", 44);
    }
    return 1;
}
