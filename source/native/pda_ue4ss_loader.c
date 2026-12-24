/* PDA Ready 1.2 UE4SS thin Lua module: loads shared core beside game EXE.
   No Lua/UE4SS ABI calls are needed and no gameplay/lifecycle logic is in Lua. */
typedef void* H; typedef unsigned long D; typedef unsigned long long U; typedef unsigned short W;
#define IMP __declspec(dllimport)
IMP H LoadLibraryExW(const W*, H, D);
IMP void* GetProcAddress(H, const char*);
IMP int FreeLibrary(H);
IMP D GetModuleFileNameW(H, W*, D);
IMP H CreateFileW(const W*, D, D, void*, D, D, H);
IMP int WriteFile(H, const void*, D, D*, void*);
IMP int CloseHandle(H);
IMP void OutputDebugStringW(const W*);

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

__declspec(dllexport) int luaopen_PDABootstrap(void* lua) {
    (void)lua;
    W path[1024];
    D n = GetModuleFileNameW(0, path, 1024);
    H core;
    if (!n || n >= 1000) goto bad_path;
    while (n && path[n - 1] != L'\\') n--;
    if (!n) goto bad_path;
    {
        const char tail[] = "PDANativeCore.dll";
        D i = 0;
        while (tail[i]) { path[n + i] = (W)(unsigned char)tail[i]; i++; }
        path[n + i] = 0;
    }
    core = LoadLibraryExW(path, 0, 0x1100);
    if (!core) { append_log("PDA_BOOTSTRAP_FAILURE UE4SS CORE_LOAD\r\n", 42); return 0; }
    {
        int (*start)(unsigned) = (int (*)(unsigned))(U)GetProcAddress(core, "PDA_StartWithEdition");
        int (*status)(void) = (int (*)(void))(U)GetProcAddress(core, "PDA_Status");
        int ok, state;
        if (!start || !status) {
            (void)FreeLibrary(core);
            append_log("PDA_BOOTSTRAP_FAILURE UE4SS CORE_EXPORTS\r\n", 45);
            return 0;
        }
        ok = start(2);
        state = status();
        (void)FreeLibrary(core); /* core pins itself while running */
        if (!ok || state == 3)
            append_log("PDA_BOOTSTRAP_FAILURE UE4SS CORE_START\r\n", 43);
    }
    /* Do not pretend to return Lua values; readiness is logged by the core. */
    return 0;
bad_path:
    append_log("PDA_BOOTSTRAP_FAILURE UE4SS EXE_PATH\r\n", 41);
    return 0;
}

extern void __security_init_cookie(void);
__attribute__((no_stack_protector))
int DllMain(H module, D reason, void* reserved) {
    (void)module; (void)reason; (void)reserved;
    if (reason == 1) __security_init_cookie();
    return 1;
}
