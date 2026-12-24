/* PDA Ready - Early PDA Initialization
   PDA Native Core 1.2 Alpha 3 (clean-room unified native core)

   One native core shared by the ASI loader (PDAReadyASI.asi) and the UE4SS
   thin Lua loader (PDABootstrap.dll). No Lua polling/UI logic: discovery,
   validation, scheduling and the bounded shadow-open window live here.
   Dynamic engine resolution uses version-independent PE patterns; no known
   executable hash/RVA profile table is compiled in. Fail-closed on any
   layout/ownership/array conflict. */

#include "pda_policy.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef int i32;
typedef unsigned long long u64;
typedef unsigned long long U;
typedef long long i64;
typedef unsigned long D;
typedef void* H;
typedef unsigned short W;
typedef void* LPVOID;
typedef void* HANDLE;

#define IMP __declspec(dllimport)
IMP H GetModuleHandleW(const W*);
IMP D GetModuleFileNameW(H, W*, D);
IMP H GetModuleHandleExW(D, const W*, H*);
IMP H GetCurrentProcess(void);
IMP D GetCurrentProcessId(void);
IMP D GetCurrentThreadId(void);
IMP int ReadProcessMemory(H, const void*, void*, U, U*);
IMP int WriteProcessMemory(H, void*, const void*, U, U*);
IMP H CreateFileW(const W*, D, D, void*, D, D, H);
IMP int ReadFile(H, void*, D, D*, void*);
IMP int WriteFile(H, const void*, D, D*, void*);
IMP int CloseHandle(H);
IMP H CreateThread(void*, U, D (*)(void*), void*, D, D*);
IMP void Sleep(D);
IMP u64 GetTickCount64(void);
IMP int VirtualProtect(void*, U, D, D*);
IMP U VirtualQuery(const void*, void*, U);
IMP H GetForegroundWindow(void);
IMP D GetWindowThreadProcessId(H, D*);
IMP int GetLastInputInfo(void*);

#if defined(_MSC_VER) && !defined(__clang__)
#include <intrin.h>
static int atom_cas_long(volatile long* p, long expect, long desired) {
    return _InterlockedCompareExchange(p, desired, expect) == expect;
}
static long atom_load_long(volatile long* p) {
    return _InterlockedCompareExchange(p, 0, 0);
}
static void atom_store_long(volatile long* p, long v) {
    (void)_InterlockedExchange(p, v);
}
#else
static int atom_cas_long(volatile long* p, long expect, long desired) {
    return __atomic_compare_exchange_n(p, &expect, desired, 0, __ATOMIC_SEQ_CST, __ATOMIC_SEQ_CST);
}
static long atom_load_long(volatile long* p) {
    return __atomic_load_n(p, __ATOMIC_SEQ_CST);
}
static void atom_store_long(volatile long* p, long v) {
    __atomic_store_n(p, v, __ATOMIC_SEQ_CST);
}
#endif

#if defined(PDA_NO_CRT)
void* memcpy(void* dst, const void* src, __SIZE_TYPE__ n) {
    volatile unsigned char* d = (volatile unsigned char*)dst;
    const volatile unsigned char* s = (const volatile unsigned char*)src;
    for (__SIZE_TYPE__ i = 0; i < n; i++) d[i] = s[i];
    return dst;
}
void* memset(void* dst, int c, __SIZE_TYPE__ n) {
    volatile unsigned char* d = (volatile unsigned char*)dst;
    for (__SIZE_TYPE__ i = 0; i < n; i++) d[i] = (unsigned char)c;
    return dst;
}
int _fltused = 0;
#endif

/* ---------- logging ---------- */
static H logf = (H)-1;
static H core_module = 0;
static H self_process = 0;

/* Whole-line log buffering: each logging thread owns or reuses a line buffer
   slot; fragments are assembled under log_slot_lock and a complete line is
   written with one WriteFile call under log_lock. This prevents fragment
   interleaving between worker, game and loader threads without holding a lock
   across call sites. Slots with len==0 are idle and reused by other threads,
   so more than LOG_LINE_SLOTS distinct TIDs over time are supported. Every
   logging sequence completes its line synchronously before returning. */
#define LOG_LINE_CAP 1024u
#define LOG_LINE_SLOTS 16
typedef struct { D tid; D len; char buf[LOG_LINE_CAP]; } LogLine;
static LogLine log_lines[LOG_LINE_SLOTS];
static volatile long log_slot_lock = 0;
static volatile long log_lock = 0;

static void log_write_line(const char* s, D n) {
    int spins = 0;
    D w = 0;
    if (logf == (H)-1 || !s || !n) return;
    while (!atom_cas_long(&log_lock, 0, 1)) {
        if (++spins >= 200000) return;
        Sleep(0);
    }
    (void)WriteFile(logf, s, n, &w, 0);
    atom_store_long(&log_lock, 0);
}

static void log_raw(const char* s, D n) {
    LogLine* line = 0;
    D tid, i;
    int k, idle_idx = -1, spins = 0;
    if (!s || !n) return;
    tid = GetCurrentThreadId();
    while (!atom_cas_long(&log_slot_lock, 0, 1)) {
        if (++spins >= 200000) return;
        Sleep(0);
    }
    for (k = 0; k < LOG_LINE_SLOTS; k++) {
        if (log_lines[k].tid == tid) { line = &log_lines[k]; break; }
        if (idle_idx < 0 && log_lines[k].len == 0) idle_idx = k;
    }
    if (!line && idle_idx >= 0) {
        line = &log_lines[idle_idx];
        line->tid = tid;
        line->len = 0;
    }
    if (!line) { atom_store_long(&log_slot_lock, 0); return; }
    for (i = 0; i < n; i++) {
        char c = s[i];
        if (c == '\n') {
            if (line->len + 1u < LOG_LINE_CAP) line->buf[line->len++] = c;
            if (line->len) log_write_line(line->buf, line->len);
            line->len = 0;
        } else if (line->len + 2u < LOG_LINE_CAP) {
            line->buf[line->len++] = c;
        }
        /* Bounded line: excess bytes are dropped, never flushed mid-line. */
    }
    atom_store_long(&log_slot_lock, 0);
}
static void str(const char* s) {
    D n = 0;
    if (!s) return;
    while (s[n]) n++;
    log_raw(s, n);
}
static void dec_u(u64 v) {
    char b[24];
    int i = 23;
    b[i] = 0;
    do { b[--i] = (char)('0' + (char)(v % 10)); v /= 10; } while (v);
    log_raw(b + i, (D)(23 - i));
}
static void hex_u(u64 v) {
    char s[19];
    int i;
    s[0] = '0'; s[1] = 'x';
    for (i = 0; i < 16; i++) {
        unsigned nib = (unsigned)((v >> (60 - 4 * i)) & 15u);
        s[2 + i] = (nib < 10) ? (char)('0' + nib) : (char)('A' + nib - 10);
    }
    s[18] = 0;
    log_raw(s, 18);
}
static void field(const char* name, u64 v) { str(name); hex_u(v); str("\r\n"); }

static void mem_copy_p(void* d, const void* s, U n) { u8* a = (u8*)d; const u8* b = (const u8*)s; U i; for (i = 0; i < n; i++) a[i] = b[i]; }
static void zero_mem(void* d, U n) { u8* p = (u8*)d; U i; for (i = 0; i < n; i++) p[i] = 0; }

static volatile long core_status = 0; /* 0 cold, 1 starting, 2 ready, 3 failed */
static volatile long core_adapter = -1;
static u64 next_shadow_check = 0;
static u64 diag_ready_tick = 0;
static void diag_perf_pair(const char* ev, const char* k1, u64 v1, const char* k2, u64 v2);

/* ---------- basic memory helpers ---------- */
typedef struct { u64 base, allocation; D allocationProtect, pad; u64 region; D state, protect, type, pad2; } MemInfo;

static int rd(u64 a, void* p, U n) {
    U got = 0;
    if (a < 0x10000ULL || a >= 0x7FFFFFFF0000ULL || !p || !n) return 0;
    return ReadProcessMemory(self_process, (const void*)a, p, n, &got) && got == n;
}
static int wr(u64 a, const void* p, U n) {
    U put = 0;
    if (a < 0x10000ULL || a >= 0x7FFFFFFF0000ULL || !p || !n) return 0;
    return WriteProcessMemory(self_process, (void*)a, p, n, &put) && put == n;
}
static u64 qv(u64 a) { u64 v = 0; (void)rd(a, &v, 8); return v; }
static u64 from8(const u8* p) { u64 v = 0; int i; for (i = 7; i >= 0; i--) v = (v << 8) | p[i]; return v; }
static u32 u32le(const u8* p) { return (u32)p[0] | ((u32)p[1] << 8) | ((u32)p[2] << 16) | ((u32)p[3] << 24); }
static int same(const u8* a, const u8* b, U n) { U i; for (i = 0; i < n; i++) if (a[i] != b[i]) return 0; return 1; }
static int code_page(u64 a) {
    MemInfo m;
    if (!a) return 0;
    if (VirtualQuery((const void*)a, &m, sizeof(m)) != sizeof(m)) return 0;
    return m.state == 0x1000 && !(m.protect & 0x101) && (m.protect & 0xF0) != 0;
}
static int protect_same(u64 a, D expected) {
    MemInfo m;
    if (!a) return 0;
    if (VirtualQuery((const void*)a, &m, sizeof(m)) != sizeof(m)) return 0;
    return m.protect == expected;
}

/* ---------- discovery ---------- */
static const char PAT_TICK[] =
    "?? ?? ?? ?? ?? 55 41 54 56 57 55 53 48 81 EC E8 00 00 00 0F 29 BC 24 D0 00 00 00 "
    "0F 29 B4 24 C0 00 00 00 44 89 C3 0F 28 F1 48 89 CF 48 8B 05 ?? ?? ?? ?? 48 31 E0 "
    "48 89 84 24 B8 00 00 00";
static const char PAT_FNAME[] =
    "?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? 00 48 89 D6 48 89 CF 48 8B 05 ?? ?? "
    "?? ?? 48 31 E0 48 89 84 24 28 08 00 00 83 79 04 00 0F 85 ?? ?? ?? ?? 8B 3F 80 3D "
    "?? ?? ?? ?? 00 0F 84 ?? ?? ?? ?? 89 F8 C1 E8 10 48 8D 0D ?? ?? ?? ?? 48 8B";
static const char PAT_PROCESS[] =
    "?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? 02 00 00 48 8D AC 24 80 00 00 00 "
    "0F 29 B5 80 01 00 00 4D 89 C5 48 89 D3 49 89 CF 48 8B 05 ?? ?? ?? ?? 48 31 E8 48 "
    "89 85 78 01 00 00 8B 41 0C 39 05 ?? ?? ?? ?? 0F 8E ?? ?? ?? ?? 0F B7 C8 48 8B";
static const char PAT_GMALLOC[] =
    "48 8B 0D ?? ?? ?? ?? 48 85 C9 74 44 48 8B 11 4C 8B 4A 60 48 8D 15 ?? ?? ?? ?? "
    "49 39 D1 0F 85 ?? ?? ?? ?? 48 8D 50 0F 48 3D F0 7F 00 00";
static const char PAT_VIEWFN[] =
    "56 57 53 48 83 EC 40 89 D3 48 89 CE 48 8B 05 ?? ?? ?? ?? 48 31 E0 48 89 44 24 38 "
    "89 54 24 34 48 8B 01 FF 90 38 03 00 00 84 C0 0F 85 ?? ?? ?? ?? 48 8D BE 70 03 00 "
    "00 4C 8D 44 24 34 48 89 F9 89 DA E8 ?? ?? ?? ?? 48 89 C1 E8 ?? ?? ?? ?? 84 C0 0F "
    "85 ?? ?? ?? ??";
static const char PAT_FNAME_CTOR[] =
    "?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? ?? "
    "CE 48 8B 05 ?? ?? ?? ?? 48 31 E0 48 89 84 24 38 04 00 00 B1 01 31 FF 48 85 D2 0F 84 "
    "?? ?? ?? ?? 0F B7 02 49 89 D1 66 85 C0 74 21";

typedef struct {
    u32 image_size, timestamp;
    u32 tick_rva, fname_rva, fname_ctor_rva, process_rva, fn_rva, gmalloc_ptr_rva, gobj_rva;
    u64 gmalloc, free_fn;
    int ok;
} Engine;
static Engine eng;
static u64 image_base = 0;
static volatile long names_ok = 1;

static int pat_init(PdaPattern* p, const char* spec) { return pda_pattern_compile(p, spec); }


static u16 u16le(const u8* p) { return (u16)(p[0] | ((u16)p[1] << 8)); }
static int scan_one_section(const PdaPattern* p, u64 base, u32 sec_rva, u32 sec_size,
                            int multi_target, u32* hits_out, u32* target_out, int* target_amb) {
    static u8 local[65536 + 128];
    u32 pos = 0, hits = 0, target = 0, tset = 0;
    while (pos < sec_size) {
        u32 step = sec_size - pos < 65536u ? sec_size - pos : 65536u;
        u32 read = step + p->len;
        u32 i;
        if (read > sec_size - pos) read = sec_size - pos;
        if (!rd(base + sec_rva + pos, local, read)) return 0;
        for (i = 0; i < step && i + p->len <= read; i++) {
            u32 at;
            if (local[i + p->anchor] != p->bytes[p->anchor]) continue;
            if (!pda_pattern_match_at(p, local + i)) continue;
            at = sec_rva + pos + i;
            hits++;
            if (multi_target) {
                u32 tgt = pda_resolve_rel32(at, local + i, 3, 7);
                if (tgt < 0x1000u || tgt >= eng.image_size || (tgt & 7u)) continue;
                if (!tset) { target = tgt; tset = 1; }
                else if (target != tgt) *target_amb = 1;
            } else if (hits == 1) {
                target = at;
            }
        }
        if (read == step + p->len) pos += step; else break;
    }
    *hits_out = hits;
    if (multi_target) *target_out = target; else *target_out = target;
    return 1;
}

static int scan_pattern(const PdaPattern* p, int multi_target, u32* hits_total, u32* target, int* amb) {
    u8 hdr[264];
    u32 pe, nsec, opt_size, i;
    if (!rd(image_base, hdr, sizeof(hdr))) return 0;
    if (hdr[0] != 'M' || hdr[1] != 'Z') return 0;
    pe = u32le(hdr + 0x3c);
    if (pe < 0x40 || pe > 0x400) return 0;
    {
        u8 peh[24];
        if (!rd(image_base + pe, peh, sizeof(peh))) return 0;
        if (peh[0] != 'P' || peh[1] != 'E' || peh[2] || peh[3]) return 0;
        if (u16le(peh + 4) != 0x8664) return 0;
        if (u16le(peh + 20) < 112) return 0;
        nsec = u16le(peh + 6);
        opt_size = u16le(peh + 20);
    }
    if (!nsec || nsec > 96) return 0;
    *hits_total = 0; *target = 0;
    for (i = 0; i < nsec; i++) {
        u8 sh[40];
        u32 vs, va, ch;
        if (!rd(image_base + pe + 24 + opt_size + i * 40ULL, sh, 40)) return 0;
        vs = u32le(sh + 8); va = u32le(sh + 12); ch = u32le(sh + 36);
        if (!(ch & 0x20000000u) || !vs || va >= eng.image_size) continue;
        if (vs > eng.image_size - va) vs = eng.image_size - va;
        {
            u32 h = 0, t = 0;
            if (!scan_one_section(p, image_base, va, vs, multi_target, &h, &t, amb)) return 0;
            if (multi_target) {
                if (h && *target && t && *target != t) *amb = 1;
                if (h && !*target) *target = t;
            } else {
                if (h && *hits_total && *target != t) *amb = 1;
                if (h && !*hits_total) *target = t;
            }
            *hits_total += h;
        }
    }
    return 1;
}

static int discover_engine(void) {
    PdaPattern ptick, pfname, pprocess, pgmalloc, pfn, pfnctor;
    u8 hdr[264], peh[24], code[96];
    u32 pe, nsec, ts;
    u32 h, t;
    int amb;
    if (!rd(image_base, hdr, sizeof(hdr))) return 0;
    if (hdr[0] != 'M' || hdr[1] != 'Z') return 0;
    pe = u32le(hdr + 0x3c);
    if (pe < 0x40 || pe > 0x400 || !rd(image_base + pe, peh, sizeof(peh))) return 0;
    if (peh[0] != 'P' || peh[1] != 'E' || peh[2] || peh[3]) return 0;
    if (u16le(peh + 4) != 0x8664 || u16le(peh + 20) < 112) return 0;
    nsec = u16le(peh + 6); ts = u32le(peh + 8);
    if (!nsec || nsec > 96) return 0;
    if (!rd(image_base + pe + 24, hdr, 64)) return 0;
    if (u16le(hdr) != 0x20B) return 0;
    eng.image_size = u32le(hdr + 56);
    eng.timestamp = ts;
    if (eng.image_size < 0x100000u || eng.image_size > 0x80000000u) return 0;
    if (!pat_init(&ptick, PAT_TICK) || !pat_init(&pfname, PAT_FNAME) ||
        !pat_init(&pprocess, PAT_PROCESS) || !pat_init(&pgmalloc, PAT_GMALLOC) ||
        !pat_init(&pfn, PAT_VIEWFN) || !pat_init(&pfnctor, PAT_FNAME_CTOR)) return 0;
    str("PDA_DISCOVERY_BEGIN\r\n");
    field("PDA_IMAGE_SIZE=", eng.image_size); field("PDA_IMAGE_STAMP=", ts);
    amb = 0; h = 0; t = 0;
    if (!scan_pattern(&ptick, 0, &h, &t, &amb) || h != 1 || amb) { str("PDA_DISCOVERY_REJECT tick\r\n"); return 0; }
    eng.tick_rva = t; field("TICK_RESOLVED_RVA=", t);
    amb = 0; h = 0; t = 0;
    if (!scan_pattern(&pfname, 0, &h, &t, &amb) || h != 1 || amb) { str("PDA_DISCOVERY_REJECT fname\r\n"); return 0; }
    eng.fname_rva = t; field("FNAME_RESOLVED_RVA=", t);
    amb = 0; h = 0; t = 0;
    if (!scan_pattern(&pprocess, 0, &h, &t, &amb) || h != 1 || amb) { str("PDA_DISCOVERY_REJECT process\r\n"); return 0; }
    eng.process_rva = t; field("PROCESS_EVENT_RESOLVED_RVA=", t);
    amb = 0; h = 0; t = 0;
    if (!scan_pattern(&pgmalloc, 1, &h, &t, &amb) || !h || amb || !t || (t & 7u)) { str("PDA_DISCOVERY_REJECT gmalloc\r\n"); return 0; }
    eng.gmalloc_ptr_rva = t; field("GMALLOC_RESOLVED_RVA=", t);
    amb = 0; h = 0; t = 0;
    if (!scan_pattern(&pfn, 0, &h, &t, &amb) || h != 1 || amb) { str("PDA_DISCOVERY_REJECT viewfn\r\n"); return 0; }
    eng.fn_rva = t; field("VIEWFN_RESOLVED_RVA=", t);
    amb = 0; h = 0; t = 0;
    if (!scan_pattern(&pfnctor, 0, &h, &t, &amb) || h != 1 || amb) { str("PDA_DISCOVERY_REJECT fname_ctor\r\n"); return 0; }
    eng.fname_ctor_rva = t; field("FNAME_CTOR_RESOLVED_RVA=", t);
    /* Derive GUObjectArray from the verified ProcessEvent prologue tail. */
    if (!rd(image_base + eng.process_rva, code, 96)) { str("PDA_DISCOVERY_REJECT process_tail_read\r\n"); return 0; }
    if (code[63] != 0x39 || code[64] != 0x05 || code[78] != 0x48 || code[79] != 0x8B || code[80] != 0x15) {
        str("PDA_DISCOVERY_REJECT process_tail_layout\r\n"); return 0;
    }
    {
        u32 a = pda_resolve_rel32(eng.process_rva + 63, code + 63, 2, 6);
        u32 c = pda_resolve_rel32(eng.process_rva + 78, code + 78, 3, 7);
        if (a < 0x24u || c < 0x10u || a >= eng.image_size || (a - 0x24u) != (c - 0x10u)) {
            str("PDA_DISCOVERY_REJECT gobj_relation\r\n"); return 0;
        }
        eng.gobj_rva = a - 0x24u;
    }
    field("GUOBJECTARRAY_RESOLVED_RVA=", eng.gobj_rva);
    if (!code_page(image_base + eng.tick_rva) || !code_page(image_base + eng.fname_rva) ||
        !code_page(image_base + eng.process_rva) || !code_page(image_base + eng.fn_rva) ||
        !code_page(image_base + eng.fname_ctor_rva)) {
        str("PDA_DISCOVERY_REJECT code_page\r\n"); return 0;
    }
    eng.gmalloc = qv(image_base + eng.gmalloc_ptr_rva);
    if (!eng.gmalloc) { str("PDA_DISCOVERY_REJECT gmalloc_null\r\n"); return 0; }
    {
        u64 vt = qv(eng.gmalloc);
        u64 fre = vt ? qv(vt + 0x48) : 0;
        if (!vt || !fre || !code_page(fre)) { str("PDA_DISCOVERY_REJECT gmalloc_free\r\n"); return 0; }
        eng.free_fn = fre;
    }
    eng.ok = 1;
    str("PDA_DISCOVERY_OK; dynamic profile (no known-EXE hash gate)\r\n");
    return 1;
}

/* ---------- GUObjectArray / bindings ---------- */
typedef struct { u64 obj, cls, item; u32 serial, index, size; } Binding;
static u64 arr_base(void) { return image_base + eng.gobj_rva + 0x10u; }

static int registry_header_ok(const u8* h, u32* num_out, u32* nc_out, u64* chunks_out) {
    u64 chunks = from8(h);
    u32 max = u32le(h + 16), num = u32le(h + 20), mc = u32le(h + 24), nc = u32le(h + 28);
    if (!chunks || !num || num > max || max > 16000000u || !nc || nc > mc || mc > 1024u)
        return 0;
    if ((u64)nc * 65536ULL < (u64)num) return 0;
    if (num_out) *num_out = num;
    if (nc_out) *nc_out = nc;
    if (chunks_out) *chunks_out = chunks;
    return 1;
}

static int registry_snapshot(u32* num, u64* chunks) {
    u8 h[32];
    if (!rd(arr_base(), h, 32)) return 0;
    return registry_header_ok(h, num, 0, chunks);
}

static int capture_binding(u64 o, Binding* out) {
    Binding b;
    u8 h1[32], h2[32], ob[24];
    u64 chunks, ch, ch2, item, obs;
    D flags = 0;
    if (!out || !o) return 0;
    if (!rd(o + 0x10, &b.cls, 8) || !b.cls) return 0;
    if (!rd(o + 0xc, &b.index, 4)) return 0;
    if (!rd(o + 8, &flags, 4) || (flags & 0x30u)) return 0;
    if (!rd(b.cls + 0x58, &b.size, 4) || !b.size) return 0;
    if (!rd(arr_base(), h1, 32) || !registry_header_ok(h1, 0, 0, &chunks)) return 0;
    if (!rd(chunks + 8ULL * (b.index / 65536u), &ch, 8) || !ch) return 0;
    item = ch + 24ULL * (b.index % 65536u);
    if (!rd(item, &obs, 8) || obs != o) return 0;
    if (!rd(item + 0x10, &b.serial, 4)) return 0;
    /* stable re-read */
    if (!rd(o, ob, 24) || !rd(arr_base(), h2, 32) || !registry_header_ok(h2, 0, 0, &chunks)) return 0;
    if (u32le(ob + 8) & 0x30u) return 0;
    if (u32le(ob + 12) != b.index || from8(ob + 16) != b.cls) return 0;
    if (from8(h1) != from8(h2)) return 0;
    if (!rd(chunks + 8ULL * (b.index / 65536u), &ch2, 8) || ch2 != ch) return 0;
    if (!rd(item + 0x10, &b.serial, 4)) return 0;
    b.obj = o; b.item = item;
    *out = b;
    return 1;
}

static int valid_binding(const Binding* b) {
    u8 h1[32], h2[32];
    u64 chunks, ch = 0, ch2 = 0, obj = 0;
    u32 serial2 = 0, idx2 = 0, sz2 = 0, flags = 0;
    if (!b || !b->obj || !b->cls || !b->item || !b->size) return 0;
    if (!rd(arr_base(), h1, 32) || !registry_header_ok(h1, 0, 0, &chunks)) return 0;
    if (b->index / 65536u >= 0x7FFFFFFFu) return 0;
    if (!rd(chunks + 8ULL * (b->index / 65536u), &ch, 8) || !ch) return 0;
    if (ch + 24ULL * (b->index % 65536u) != b->item) return 0;
    if (!rd(b->item, &obj, 8) || obj != b->obj) return 0;
    if (!rd(b->item + 0x10, &serial2, 4) || serial2 != b->serial) return 0;
    if (!rd(b->obj + 0xc, &idx2, 4) || idx2 != b->index) return 0;
    if (!rd(b->obj + 0x10, &ch, 8) || ch != b->cls) return 0;
    if (!rd(b->cls + 0x58, &sz2, 4) || sz2 != b->size) return 0;
    if (!rd(b->obj + 8, &flags, 4) || (flags & 0x30u)) return 0;
    if (!rd(arr_base(), h2, 32) || !registry_header_ok(h2, 0, 0, &chunks)) return 0;
    if (from8(h1) != from8(h2)) return 0;
    if (!rd(chunks + 8ULL * (b->index / 65536u), &ch2, 8) || ch2 != b->item - 24ULL * (b->index % 65536u)) return 0;
    return 1;
}

static void field_binding(const char* name, const Binding* b) {
    str(name);
    if (!b || !b->obj) {
        str("-");
    } else {
        dec_u((u64)b->index); str(":"); dec_u((u64)b->serial);
    }
    str("\r\n");
}

/* Identity check for template/CDO objects (ClassDefaultObject carries
   RF_ClassDefaultObject, which valid_binding intentionally rejects). */
static int object_identity_ok(u64 o) {
    u8 h1[32], h2[32], ob[24];
    u64 chunks = 0, ch = 0, ch2 = 0, item = 0, cls = 0, cls2 = 0, obs = 0;
    u32 idx = 0, idx2 = 0, serial = 0, serial2 = 0;
    if (!o) return 0;
    if (!rd(o + 0x10, &cls, 8) || !cls || !rd(o + 0xc, &idx, 4)) return 0;
    if (!rd(arr_base(), h1, 32) || !registry_header_ok(h1, 0, 0, &chunks)) return 0;
    if (!rd(chunks + 8ULL * (idx / 65536u), &ch, 8) || !ch) return 0;
    item = ch + 24ULL * (idx % 65536u);
    if (!rd(item, &obs, 8) || obs != o || !rd(item + 0x10, &serial, 4)) return 0;
    if (!rd(o, ob, 24) || u32le(ob + 12) != idx || from8(ob + 16) != cls) return 0;
    if (!rd(arr_base(), h2, 32) || !registry_header_ok(h2, 0, 0, &chunks)) return 0;
    if (from8(h1) != from8(h2)) return 0;
    if (!rd(chunks + 8ULL * (idx / 65536u), &ch2, 8) || ch2 != ch) return 0;
    if (!rd(item + 0x10, &serial2, 4) || serial2 != serial) return 0;
    if (!rd(o + 0xc, &idx2, 4) || idx2 != idx) return 0;
    if (!rd(o + 0x10, &cls2, 8) || cls2 != cls) return 0;
    return 1;
}

/* object name via validated FName::ToString + verified GMalloc owner */
typedef struct { W* data; i32 num, cap; } FString;
static int name_to_ascii(u64 id, char* out) {
    FString f;
    W buf[256];
    u64 alloc, vt, fre, again;
    int ok = 0, i;
    if (!atom_load_long(&names_ok) || !out) return 0;
    alloc = qv(image_base + eng.gmalloc_ptr_rva);
    if (!alloc || !rd(alloc, &vt, 8) || !vt || !rd(vt + 0x48, &fre, 8) || !code_page(fre) ||
        !rd(image_base + eng.gmalloc_ptr_rva, &again, 8) || again != alloc ||
        !rd(alloc, &again, 8) || again != vt || !rd(vt + 0x48, &again, 8) || again != fre ||
        !code_page(fre)) return 0;
    f.data = 0; f.num = 0; f.cap = 0;
    __try {
        ((void (*)(const u64*, FString*))(image_base + eng.fname_rva))(&id, &f);
        if (f.data && f.num > 0 && f.num <= 256 && f.cap >= f.num && f.cap < 65536 &&
            rd((u64)f.data, buf, (U)f.num * 2) && buf[f.num - 1] == 0) {
            for (i = 0; i < f.num - 1; i++) {
                W c = buf[i];
                out[i] = (c >= 32 && c < 127) ? (char)c : '?';
            }
            out[i] = 0;
            ok = 1;
        }
        if (f.data) {
            if (f.cap <= 0 || f.cap >= 65536 || f.num < 0 || f.num > f.cap ||
                qv(image_base + eng.gmalloc_ptr_rva) != alloc || qv(alloc) != vt ||
                qv(vt + 0x48) != fre || !code_page(fre)) {
                str("PDA_FNAME_OWNERSHIP_UNCERTAIN\r\n");
                atom_store_long(&names_ok, 0);
                return 0;
            }
            ((void (*)(void*, void*))fre)((void*)alloc, f.data);
        }
    } __except (1) {
        str("PDA_FNAME_EXCEPTION\r\n");
        atom_store_long(&names_ok, 0);
        return 0;
    }
    return ok;
}
static int eqs(const char* a, const char* b) {
    if (!a || !b) return 0;
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}
static int obj_name(u64 o, char* out) {
    u64 n = 0;
    if (!rd(o + 0x18, &n, 8)) return 0;
    return name_to_ascii(n, out);
}
static int class_name(u64 cls, char* out) { return obj_name(cls, out); }
static int derives(u64 cls, const char* target) {
    int i;
    for (i = 0; cls && i < 32; i++) {
        char cn[256];
        u64 next;
        if (!class_name(cls, cn)) return 0;
        if (eqs(cn, target)) return 1;
        if (!rd(cls + 0x40, &next, 8) || next == cls) return 0;
        cls = next;
    }
    return 0;
}
static int findprop_off(u64 cls, const char* target, u64* off, u64* size, u64* dim) {
    int j;
    for (j = 0; cls && j < 32; j++) {
        u64 prop = 0, id = 0;
        int i;
        if (!rd(cls + 0x50, &prop, 8)) return 0;
        for (i = 0; prop && i < 512; i++) {
            char pn[256];
            u64 next = 0;
            if (!rd(prop + 0x20, &id, 8) || !name_to_ascii(id, pn)) return 0;
            if (eqs(pn, target)) {
                if (off && !rd(prop + 0x44, off, 4)) return 0;
                if (size && !rd(prop + 0x34, size, 4)) return 0;
                if (dim && !rd(prop + 0x30, dim, 4)) return 0;
                return 1;
            }
            if (!rd(prop + 0x18, &next, 8) || next == prop) break;
            prop = next;
        }
        {
            u64 next = 0;
            if (!rd(cls + 0x40, &next, 8) || next == cls) return 0;
            cls = next;
        }
    }
    return 0;
}

/* ---------- config ---------- */
static PdaConfig cfg;
static int config_loaded = 0;
static int read_ascii_file(const W* path, char* out, D max_len, D* got_out) {
    H f = CreateFileW(path, 0x80000000u, 1, 0, 3, 0x80, 0);
    D got = 0;
    int ok;
    if (f == (H)-1) return 0;
    ok = ReadFile(f, out, max_len, &got, 0) != 0;
    (void)CloseHandle(f);
    if (!ok) return 0;
    *got_out = got;
    return 1;
}
static void load_config_from_dir(void) {
    W base[1024], path[1024];
    D n = GetModuleFileNameW(core_module, base, 1024), i, j, len, clen;
    char buf[4098];
    D got = 0;
    int have = 0, ci;
    static const char* candidates[] = {
        "PDAShadowConfig.txt",
        "ue4ss\\Mods\\PDALifecycleProbe\\Scripts\\ShadowConfig.txt"
    };
    pda_config_defaults(&cfg);
    config_loaded = 1;
    if (!n || n >= 1000) { cfg.valid = 0; return; }
    while (n && base[n - 1] != L'\\') n--;
    if (!n) { cfg.valid = 0; return; }
    base[n] = 0;
    for (ci = 0; ci < 2 && !have; ci++) {
        clen = 0;
        while (candidates[ci][clen]) clen++;
        if (!pda_path_join_fits((unsigned)n, (unsigned)clen, 1024u)) {
            str("PDA_CONFIG_PATH_REJECT\r\n");
            cfg.valid = 0;
            return;
        }
        len = n;
        for (i = 0; i < n; i++) path[i] = base[i];
        for (j = 0; j < clen; j++) path[len++] = (W)(unsigned char)candidates[ci][j];
        path[len] = 0;
        if (read_ascii_file(path, buf, sizeof(buf) - 1, &got)) {
            have = 1;
            str("PDA_CONFIG_FILE="); str(candidates[ci]); str("\r\n");
        }
    }
    if (have) {
        if (!pda_parse_config(buf, (unsigned)got, &cfg)) {
            str("SHADOW_CONFIG_INVALID auto disabled\r\n");
        }
    }
    str("SHADOW_CONFIG auto="); str(cfg.auto_shadow ? "true" : "false");
    str(" seconds="); dec_u(cfg.shadow_seconds);
    str(" diagnostics="); str(cfg.diagnostics ? "true" : "false");
    str("\r\n");
}

/* ---------- class cache / object scan ---------- */
enum { CT_OTHER = 0, CT_MANAGER = 1, CT_CONTROLLER = 2, CT_ENGINE = 3, CT_PDAVIEW = 4, CT_PAWN = 5, CT_FUNCTION = 6 };
#define CC_SIZE 2048
typedef struct { u64 cls, name_id; int type; } ClassCache;
static ClassCache ccache[CC_SIZE];

static int classify_class(u64 cls) {
    u64 name_id = 0;
    u32 h;
    int i, type = CT_OTHER;
    char cn[256];
    if (!cls) return CT_OTHER;
    if (!rd(cls + 0x18, &name_id, 8)) return CT_OTHER;
    h = (u32)((cls >> 4) ^ (cls >> 16) ^ (name_id >> 3)) & (CC_SIZE - 1u);
    for (i = 0; i < 8; i++) {
        ClassCache* c = &ccache[(h + (u32)i) & (CC_SIZE - 1u)];
        if (c->cls == cls) {
            return (c->name_id == name_id) ? c->type : CT_OTHER;
        }
    }
    if (!name_to_ascii(name_id, cn)) return CT_OTHER;
    if (eqs(cn, "UIManagerEx")) type = CT_MANAGER;
    else if (eqs(cn, "BP_Stalker2PlayerContoller_C")) type = CT_CONTROLLER;
    else if (eqs(cn, "BP_Stalker2Character_C")) type = CT_PAWN;
    else if (eqs(cn, "GameEngine") || eqs(cn, "Stalker2GameEngine")) type = CT_ENGINE;
    else if (eqs(cn, "W_PDABookView_C")) type = CT_PDAVIEW;
    else if (eqs(cn, "Function") || eqs(cn, "DelegateFunction")) type = CT_FUNCTION;
    for (i = 0; i < 8; i++) {
        ClassCache* c = &ccache[(h + (u32)i) & (CC_SIZE - 1u)];
        if (!c->cls || c->cls == cls) { c->cls = cls; c->name_id = name_id; c->type = type; break; }
    }
    return type;
}

/* ---------- reflection UFUNCTION discovery (asset preload bridge) ---------- */
typedef struct {
    int names_ok;
    u64 fname_helpers, fname_impl, fname_iface;
    u64 fn_get_registry, fn_get_asset, fn_get_by_path;
    u64 fname_pda_asset;
} ReflectNames;
static ReflectNames rn;

typedef struct { u32 off, size, dim; u64 flags, name_id; } FnProp;

typedef struct {
    int conflict;
    Binding helpers_cls;
    u64 helpers_cdo_obj;
    Binding by_path_cls;
    u64 by_path_cdo_obj;
    Binding get_registry, get_asset, get_by_path;
    u32 count[3];
    u32 by_path_owner; /* 1 = interface AssetRegistry, 2 = AssetRegistryImpl */
    int meta_ok, pending_logged;
    u16 reg_size, reg_ret;
    u16 path_size, path_ret, path_off_fname, path_off_bool, fd_size;
    u16 get_size, get_ret, get_off_arg, get_arg_size, get_ret_size;
} ReflectState;
static ReflectState refl;
static const char* const refl_slot_names[3] = { "GetAssetRegistry", "GetAsset", "GetAssetByObjectPath" };

static int make_fname(const W* s, u64* out) {
    u64 id = 0;
    if (!s || !out || !code_page(image_base + eng.fname_ctor_rva)) return 0;
    __try {
        ((void (*)(u64*, const W*, int))(image_base + eng.fname_ctor_rva))(&id, s, 1);
    } __except (1) {
        str("PDA_FNAME_CTOR_EXCEPTION\r\n");
        return 0;
    }
    if (!id) return 0;
    *out = id;
    return 1;
}

static int fname_ascii_ok(u64 id, const char* expect) {
    char got[256];
    if (!id || !expect || !name_to_ascii(id, got)) return 0;
    return eqs(got, expect);
}

static int reflect_names_init(void) {
    static const W w_helpers[] = L"AssetRegistryHelpers";
    static const W w_impl[] = L"AssetRegistryImpl";
    static const W w_iface[] = L"AssetRegistry";
    static const W w_get_registry[] = L"GetAssetRegistry";
    static const W w_get_asset[] = L"GetAsset";
    static const W w_get_by_path[] = L"GetAssetByObjectPath";
    static const W w_asset[] = L"/Game/GameLite/FPS_Game/UIRemaster/PDA/W_PDABookView.W_PDABookView_C";
    rn.names_ok = 0;
    if (!make_fname(w_helpers, &rn.fname_helpers) ||
        !make_fname(w_impl, &rn.fname_impl) ||
        !make_fname(w_iface, &rn.fname_iface) ||
        !make_fname(w_get_registry, &rn.fn_get_registry) ||
        !make_fname(w_get_asset, &rn.fn_get_asset) ||
        !make_fname(w_get_by_path, &rn.fn_get_by_path) ||
        !make_fname(w_asset, &rn.fname_pda_asset)) {
        str("PDA_REFLECTION_NAMES_REJECT fname_ctor\r\n");
        return 0;
    }
    if (!fname_ascii_ok(rn.fname_helpers, "AssetRegistryHelpers") ||
        !fname_ascii_ok(rn.fname_impl, "AssetRegistryImpl") ||
        !fname_ascii_ok(rn.fname_iface, "AssetRegistry") ||
        !fname_ascii_ok(rn.fn_get_registry, "GetAssetRegistry") ||
        !fname_ascii_ok(rn.fn_get_asset, "GetAsset") ||
        !fname_ascii_ok(rn.fn_get_by_path, "GetAssetByObjectPath") ||
        !fname_ascii_ok(rn.fname_pda_asset, "/Game/GameLite/FPS_Game/UIRemaster/PDA/W_PDABookView.W_PDABookView_C")) {
        str("PDA_REFLECTION_NAMES_REJECT roundtrip\r\n");
        return 0;
    }
    rn.names_ok = 1;
    str("PDA_REFLECTION_NAMES_OK\r\n");
    return 1;
}

static int fn_header(u64 f, u32 required_flags, u32* flags_out, u16* size, u16* ret, u64* first) {
    u32 fl = 0;
    u16 sz = 0, ro = 0;
    u64 p = 0, entry = 0;
    if (!f || !rd(f + 0xb0, &fl, 4) || !rd(f + 0xb6, &sz, 2) || !rd(f + 0xb8, &ro, 2) ||
        !rd(f + 0x50, &p, 8) || !rd(f + 0xd8, &entry, 8) || !code_page(entry)) return 0;
    if ((fl & required_flags) != required_flags) return 0;
    if (flags_out) *flags_out = fl;
    if (size) *size = sz;
    if (ret) *ret = ro;
    if (first) *first = p;
    return 1;
}

static int fn_props(u64 p, u32 size, u16 ret, FnProp* props, u32 max, u32* count) {
    u32 n = 0, returns = 0, i;
    while (p) {
        u32 dim = 0, off = 0, sz = 0;
        u64 flags = 0, next = 0, name = 0;
        if (n >= max) return 0;
        if (!rd(p + 0x30, &dim, 4) || !rd(p + 0x34, &sz, 4) || !rd(p + 0x38, &flags, 8) ||
            !rd(p + 0x44, &off, 4) || !rd(p + 0x18, &next, 8) || !rd(p + 0x20, &name, 8)) return 0;
        if (dim != 1 || !sz || off > size || sz > size - off || !(flags & 0x80u)) return 0;
        for (i = 0; i < n; i++)
            if (off < props[i].off + props[i].size && props[i].off < off + sz) return 0;
        if (flags & 0x400u) {
            if (ret == 0xFFFFu || off != ret || ++returns != 1) return 0;
        }
        props[n].off = off; props[n].size = sz; props[n].dim = dim;
        props[n].flags = flags; props[n].name_id = name; n++;
        if (next == p) return 0;
        p = next;
    }
    if (returns != (ret != 0xFFFFu ? 1u : 0u)) return 0;
    *count = n;
    return 1;
}

static int fn_prop_named(const FnProp* p, const char* name) {
    char b[128];
    if (!p || !p->name_id || !name || !name_to_ascii(p->name_id, b)) return 0;
    return eqs(b, name);
}

static void reflect_note(u64 obj, u64 name_id, u64 owner) {
    int slot, owner_kind = 0;
    u64 oname = 0, cdo = 0, outer = 0;
    Binding fb, ob, cur;
    if (!rn.names_ok || refl.conflict || !obj || !owner) return;
    if (name_id == rn.fn_get_registry) slot = 0;
    else if (name_id == rn.fn_get_asset) slot = 1;
    else if (name_id == rn.fn_get_by_path) slot = 2;
    else return;
    if (!rd(owner + 0x18, &oname, 8) || !oname) return;
    if (slot < 2) {
        if (oname != rn.fname_helpers) return;
    } else {
        if (oname == rn.fname_iface) owner_kind = 1;
        else if (oname == rn.fname_impl) owner_kind = 2;
        else return;
    }
    if (!rd(obj + 0x20, &outer, 8) || outer != owner) return;
    if (!capture_binding(obj, &fb) || !valid_binding(&fb)) return;
    if (!capture_binding(owner, &ob) || !valid_binding(&ob)) return;
    if (!rd(owner + 0x110, &cdo, 8) || !cdo) return;
    if (!object_identity_ok(cdo) || qv(cdo + 0x10) != owner) return;
    cur = (slot == 0) ? refl.get_registry : (slot == 1) ? refl.get_asset : refl.get_by_path;
    if (cur.obj) {
        if (cur.obj == fb.obj && cur.item == fb.item && cur.serial == fb.serial) {
            if (slot < 2 && refl.helpers_cls.obj != owner) refl.conflict = 1;
            if (slot == 2 && refl.by_path_cls.obj != owner) refl.conflict = 1;
            return;
        }
        refl.conflict = 1;
        str("PDA_REFLECT_CONFLICT slot="); str(refl_slot_names[slot]); str("\r\n");
        return;
    }
    if (slot < 2) {
        if (refl.helpers_cls.obj && refl.helpers_cls.obj != owner) {
            refl.conflict = 1;
            str("PDA_REFLECT_CONFLICT owner="); str(refl_slot_names[slot]); str("\r\n");
            return;
        }
        refl.helpers_cls = ob; refl.helpers_cdo_obj = cdo;
    } else {
        if (refl.by_path_cls.obj && refl.by_path_cls.obj != owner) {
            refl.conflict = 1;
            str("PDA_REFLECT_CONFLICT owner="); str(refl_slot_names[slot]); str("\r\n");
            return;
        }
        refl.by_path_cls = ob; refl.by_path_cdo_obj = cdo; refl.by_path_owner = (u32)owner_kind;
    }
    if (slot == 0) refl.get_registry = fb;
    else if (slot == 1) refl.get_asset = fb;
    else refl.get_by_path = fb;
    refl.count[slot] = 1;
    str("PDA_REFLECT_FUNCTION "); str(refl_slot_names[slot]);
    str(" owner="); if (slot < 2) str("AssetRegistryHelpers");
    else str(refl.by_path_owner == 1 ? "AssetRegistry" : "AssetRegistryImpl");
    str("\r\n");
}

static int reflect_validate(void) {
    FnProp props[8];
    u32 n = 0, fl = 0;
    u16 size = 0, ret = 0;
    u64 first = 0;
    int i_arg = -1, i_ret = -1, i_fname = -1, i_bool = -1, k;
    refl.meta_ok = 0;
    if (!rn.names_ok || refl.conflict || !valid_binding(&refl.helpers_cls) ||
        !object_identity_ok(refl.helpers_cdo_obj) || !valid_binding(&refl.by_path_cls) ||
        !object_identity_ok(refl.by_path_cdo_obj) || !valid_binding(&refl.get_registry) ||
        !valid_binding(&refl.get_asset) || !valid_binding(&refl.get_by_path)) return 0;
    if (refl.count[0] != 1 || refl.count[1] != 1 || refl.count[2] != 1) return 0;
    if (refl.by_path_owner != 1u && refl.by_path_owner != 2u) return 0;
    if (qv(refl.helpers_cls.obj + 0x18) != rn.fname_helpers) return 0;
    if (qv(refl.by_path_cls.obj + 0x18) !=
        (refl.by_path_owner == 1u ? rn.fname_iface : rn.fname_impl)) return 0;
    if (qv(refl.helpers_cls.obj + 0x110) != refl.helpers_cdo_obj ||
        qv(refl.helpers_cdo_obj + 0x10) != refl.helpers_cls.obj) return 0;
    if (qv(refl.by_path_cls.obj + 0x110) != refl.by_path_cdo_obj ||
        qv(refl.by_path_cdo_obj + 0x10) != refl.by_path_cls.obj) return 0;
    if (qv(refl.get_registry.obj + 0x20) != refl.helpers_cls.obj ||
        qv(refl.get_asset.obj + 0x20) != refl.helpers_cls.obj ||
        qv(refl.get_by_path.obj + 0x20) != refl.by_path_cls.obj) return 0;
    /* UAssetRegistryHelpers::GetAssetRegistry() -> TScriptInterface<IAssetRegistry> */
    if (!fn_header(refl.get_registry.obj, 0x2400u, &fl, &size, &ret, &first)) return 0;
    if (size != 16 || ret != 0) return 0;
    if (!fn_props(first, size, ret, props, 8, &n) || n != 1) return 0;
    if (!(props[0].flags & 0x400u) || props[0].off != 0 || props[0].size != 16) return 0;
    refl.reg_size = size; refl.reg_ret = ret;
    /* UAssetRegistryHelpers::GetAsset(const FAssetData&) -> UObject* */
    if (!fn_header(refl.get_asset.obj, 0x2400u, &fl, &size, &ret, &first)) return 0;
    if (!fn_props(first, size, ret, props, 8, &n) || n != 2) return 0;
    i_arg = i_ret = -1;
    for (k = 0; k < (int)n; k++) {
        if (props[k].flags & 0x400u) { if (props[k].off == ret && props[k].size == 8) i_ret = k; }
        else if (fn_prop_named(&props[k], "InAssetData")) i_arg = k;
    }
    if (i_arg < 0 || i_ret < 0) return 0;
    if (props[i_arg].size < 16 || props[i_arg].size > 480) return 0;
    refl.get_size = size; refl.get_ret = ret;
    refl.get_off_arg = (u16)props[i_arg].off; refl.get_arg_size = (u16)props[i_arg].size;
    refl.get_ret_size = (u16)props[i_ret].size;
    /* IAssetRegistry::GetAssetByObjectPath(const FName, bool) -> FAssetData */
    if (!fn_header(refl.get_by_path.obj, 0x400u, &fl, &size, &ret, &first)) return 0;
    if (fl & 0x2000u) return 0;
    if (size < 16 || size > 480) return 0;
    if (!fn_props(first, size, ret, props, 8, &n) || n != 3) return 0;
    i_fname = i_bool = i_ret = -1;
    for (k = 0; k < (int)n; k++) {
        if (props[k].flags & 0x400u) {
            if (props[k].off == ret && props[k].size >= 16 && props[k].size <= 480) i_ret = k;
        } else if (fn_prop_named(&props[k], "ObjectPath") && props[k].size == 8) i_fname = k;
        else if (fn_prop_named(&props[k], "bIncludeOnlyOnDiskAssets") && props[k].size == 1) i_bool = k;
    }
    if (i_fname < 0 || i_bool < 0 || i_ret < 0) return 0;
    if (props[i_ret].size != refl.get_arg_size) return 0;
    refl.path_size = size; refl.path_ret = ret;
    refl.path_off_fname = (u16)props[i_fname].off;
    refl.path_off_bool = (u16)props[i_bool].off;
    refl.fd_size = (u16)props[i_ret].size;
    refl.meta_ok = 1;
    return 1;
}

static int reflect_ready(void) {
    if (!rn.names_ok || refl.conflict) return 0;
    if (!valid_binding(&refl.get_registry) || !valid_binding(&refl.get_asset) ||
        !valid_binding(&refl.get_by_path) || !object_identity_ok(refl.helpers_cdo_obj) ||
        !valid_binding(&refl.by_path_cls)) return 0;
    if (!refl.meta_ok && !reflect_validate()) return 0;
    return 1;
}

static void native_process_call(u64 o, u64 f, void* args) {
    ((void (*)(u64, u64, void*))(image_base + eng.process_rva))(o, f, args);
}

/* Equivalent of the 1.1 UE4SS LoadAsset(generated_class) stage, but native:
   GetAssetRegistry -> GetAssetByObjectPath(FName,false) -> GetAsset(FAssetData). */
static int asset_preload_pda_view(void) {
    u8 regbuf[64], pathbuf[512], getbuf[512];
    u64 reg_obj = 0, reg_iface = 0, loaded = 0;
    if (!reflect_validate()) { str("PDA_ASSET_REJECT reflection\r\n"); return 0; }
    if (refl.reg_size > sizeof(regbuf) || refl.path_size > sizeof(pathbuf) ||
        refl.get_size > sizeof(getbuf) || refl.get_off_arg > sizeof(getbuf) - refl.get_arg_size ||
        refl.path_ret > sizeof(pathbuf) - refl.fd_size || refl.get_ret > sizeof(getbuf) - 8) {
        str("PDA_ASSET_REJECT layout_size\r\n"); return 0;
    }
    zero_mem(regbuf, sizeof(regbuf));
    __try {
        native_process_call(refl.helpers_cdo_obj, refl.get_registry.obj, regbuf);
    } __except (1) {
        str("PDA_ASSET_REJECT registry_exception\r\n"); return 0;
    }
    reg_obj = from8(regbuf + 0);
    reg_iface = from8(regbuf + 8);
    if (!reg_obj || !reg_iface || !object_identity_ok(reg_obj)) {
        str("PDA_ASSET_REJECT registry_object\r\n"); return 0;
    }
    str("PDA_ASSET_REGISTRY_OK\r\n");
    zero_mem(pathbuf, sizeof(pathbuf));
    memcpy(pathbuf + refl.path_off_fname, &rn.fname_pda_asset, 8);
    pathbuf[refl.path_off_bool] = 0;
    __try {
        native_process_call(reg_obj, refl.get_by_path.obj, pathbuf);
    } __except (1) {
        str("PDA_ASSET_REJECT path_exception\r\n"); return 0;
    }
    zero_mem(getbuf, sizeof(getbuf));
    memcpy(getbuf + refl.get_off_arg, pathbuf + refl.path_ret, refl.fd_size);
    str("PDA_ASSET_PATH_OK\r\n");
    __try {
        native_process_call(refl.helpers_cdo_obj, refl.get_asset.obj, getbuf);
    } __except (1) {
        str("PDA_ASSET_REJECT get_exception\r\n"); return 0;
    }
    loaded = from8(getbuf + refl.get_ret);
    if (!loaded || !object_identity_ok(loaded)) {
        str("PDA_ASSET_REJECT asset_not_loaded\r\n"); return 0;
    }
    {
        char ln[128];
        if (!obj_name(loaded, ln) || !eqs(ln, "W_PDABookView_C")) {
            str("PDA_ASSET_REJECT asset_class_name\r\n"); return 0;
        }
    }
    str("PDA_ASSET_LOADED\r\n");
    return 1;
}

typedef struct { Binding manager, controller, pawn, engine; u64 pawn_offset; } Snapshot;
typedef struct {
    int active;
    u64 chunks;
    u32 num, cursor;
    Binding manager, engine, pc, pawn;
    u32 mcount, ecount, pccount;
    u64 pawn_off;
    int pc_off_known;
    u64 pc_cls, pc_off;
    u64 pda_id[32];
    u32 pda_seen;
    int pda_overflow;
} ScanState;
static ScanState scan;
static int scan_settled = 0;
static u64 next_context_watch = 0;
static int diag_pending = 0;
static u64 diag_scan_id[32];
static u32 diag_scan_count = 0;
static int diag_scan_overflow = 0;
static int diag_scan_has_manager = 0;
static Binding diag_scan_manager;
static Snapshot live_snap;
static int live_valid = 0;
static Snapshot cand_snap;
static int cand_valid = 0;
static u32 stable_passes = 0;

static void scan_restart(void) {
    scan.active = 0;
}

static int scan_start(void) {
    u32 num = 0; u64 chunks = 0;
    if (!registry_snapshot(&num, &chunks)) return 0;
    scan.active = 1; scan.chunks = chunks; scan.num = num; scan.cursor = 0;
    scan.mcount = 0; scan.ecount = 0; scan.pccount = 0;
    scan.manager.obj = scan.engine.obj = scan.pc.obj = scan.pawn.obj = 0;
    scan.pawn_off = 0; scan.pc_off_known = 0; scan.pc_cls = 0; scan.pc_off = 0;
    scan.pda_seen = 0; scan.pda_overflow = 0;
    return 1;
}

static int snapshot_same(const Snapshot* a, const Snapshot* b) {
    return a->manager.obj == b->manager.obj && a->manager.serial == b->manager.serial &&
           a->manager.index == b->manager.index && a->controller.obj == b->controller.obj &&
           a->controller.serial == b->controller.serial && a->controller.index == b->controller.index &&
           a->pawn.obj == b->pawn.obj && a->pawn.serial == b->pawn.serial &&
           a->pawn.index == b->pawn.index && a->engine.obj == b->engine.obj &&
           a->engine.serial == b->engine.serial && a->engine.index == b->engine.index;
}

static void scan_finish_pass(void) {
    u32 num = 0; u64 chunks = 0;
    scan.active = 0;
    if (!registry_snapshot(&num, &chunks) ||
        !pda_scan_registry_compatible(scan.num, scan.chunks, num, chunks)) {
        live_valid = 0; stable_passes = 0; cand_valid = 0; scan_settled = 0; return;
    }
    if (scan.mcount == 1 && scan.ecount == 1 && scan.pccount == 1 &&
        valid_binding(&scan.manager) && valid_binding(&scan.engine) &&
        valid_binding(&scan.pc) && valid_binding(&scan.pawn)) {
        Snapshot s;
        s.manager = scan.manager; s.controller = scan.pc; s.pawn = scan.pawn; s.engine = scan.engine;
        s.pawn_offset = scan.pawn_off;
        if (cand_valid && snapshot_same(&s, &cand_snap)) stable_passes++;
        else { cand_snap = s; cand_valid = 1; stable_passes = 1; }
        if (stable_passes >= 4) {
            if (!live_valid || !snapshot_same(&s, &live_snap)) {
                live_snap = s; live_valid = 1;
                log_raw("PDA_CONTEXT_STABLE ", 19);
                field_binding("manager=", &s.manager);
                field_binding("controller=", &s.controller);
                field_binding("pawn=", &s.pawn);
                field_binding("engine=", &s.engine);
                diag_perf_pair("context_stable", "since_ready_ms",
                               GetTickCount64() - diag_ready_tick, 0, 0);
            }
        }
    } else {
        live_valid = 0; stable_passes = 0; cand_valid = 0;
    }
    scan_settled = (live_valid && stable_passes >= 4) ? 1 : 0;
    if (config_loaded && cfg.diagnostics) {
        u32 k;
        diag_scan_count = scan.pda_seen;
        diag_scan_overflow = scan.pda_overflow;
        for (k = 0; k < diag_scan_count && k < 32u; k++) diag_scan_id[k] = scan.pda_id[k];
        diag_scan_has_manager = (scan.mcount == 1 && valid_binding(&scan.manager)) ? 1 : 0;
        if (diag_scan_has_manager) diag_scan_manager = scan.manager;
        diag_pending = 1;
    }
}

static void scan_step(void) {
    u32 budget = 1024;
    if (!scan.active) { (void)scan_start(); return; }
    {
        u32 num = 0; u64 chunks = 0;
        if (!registry_snapshot(&num, &chunks) ||
            !pda_scan_registry_compatible(scan.num, scan.chunks, num, chunks)) {
            live_valid = 0; stable_passes = 0; cand_valid = 0; scan_settled = 0; scan_restart(); return;
        }
    }
    while (budget && scan.cursor < scan.num) {
        u32 idx = scan.cursor++;
        u64 ch = 0, item = 0, obj = 0;
        u8 ob[40];
        if (!rd(scan.chunks + 8ULL * (idx / 65536u), &ch, 8) || !ch) continue;
        item = ch + 24ULL * (idx % 65536u);
        if (!rd(item, &obj, 8) || !obj) continue;
        if (!rd(obj, ob, 40)) continue;
        if (u32le(ob + 0xc) != idx) continue;
        {
            u32 flags = u32le(ob + 8);
            u64 cls = from8(ob + 16);
            int type;
            if (!cls || (flags & 0x30u)) continue;
            type = classify_class(cls);
            if (type == CT_PDAVIEW) {
                if (config_loaded && cfg.diagnostics && !scan.pda_overflow) {
                    Binding pb;
                    if (scan.pda_seen < 32u) {
                        if (capture_binding(obj, &pb))
                            scan.pda_id[scan.pda_seen++] = ((u64)pb.index << 32) | (u64)pb.serial;
                    } else {
                        scan.pda_overflow = 1;
                    }
                }
                budget--;
                continue;
            }
            if (type == CT_FUNCTION) {
                if (rn.names_ok && !(refl.count[0] && refl.count[1] && refl.count[2]))
                    reflect_note(obj, from8(ob + 0x18), from8(ob + 0x20));
                budget--;
                continue;
            }
            if (type == CT_MANAGER || type == CT_ENGINE || type == CT_CONTROLLER) {
                u64 cdo = 0;
                Binding b;
                if (rd(cls + 0x110, &cdo, 8) && cdo == obj) continue;
                if (!capture_binding(obj, &b)) continue;
                if (type == CT_MANAGER) {
                    scan.mcount++;
                    if (scan.mcount == 1) scan.manager = b;
                } else if (type == CT_ENGINE) {
                    scan.ecount++;
                    if (scan.ecount == 1) scan.engine = b;
                } else {
                    u64 off = 0, psz = 0, pdi = 0, pawn_obj = 0;
                    Binding pb;
                    if (!scan.pc_off_known || scan.pc_cls != cls) {
                        if (findprop_off(cls, "Pawn", &off, &psz, &pdi) && psz == 8 && pdi == 1 &&
                            off < b.size && b.size - off >= 8) {
                            scan.pc_off = off; scan.pc_cls = cls; scan.pc_off_known = 1;
                        } else {
                            scan.pc_off_known = 0;
                            continue;
                        }
                    }
                    if (!rd(obj + scan.pc_off, &pawn_obj, 8) || !pawn_obj) continue;
                    if (!capture_binding(pawn_obj, &pb)) continue;
                    if (!(classify_class(pb.cls) == CT_PAWN || derives(pb.cls, "BP_Stalker2Character_C"))) continue;
                    scan.pccount++;
                    if (scan.pccount == 1) { scan.pc = b; scan.pawn = pb; scan.pawn_off = scan.pc_off; }
                }
            }
        }
        budget--;
    }
    if (scan.cursor >= scan.num) scan_finish_pass();
}

/* Lightweight idle watch: once the context is settled and diagnostics are
   off, full GUObjectArray passes stop; only the cached bindings are validated. */
static int live_context_still_valid(void) {
    return live_valid && stable_passes >= 4 &&
           valid_binding(&live_snap.manager) && valid_binding(&live_snap.controller) &&
           valid_binding(&live_snap.pawn) && valid_binding(&live_snap.engine);
}

static void mark_context_lost(void) {
    live_valid = 0; cand_valid = 0; stable_passes = 0; scan_settled = 0;
    scan.active = 0;
    str("PDA_CONTEXT_LOST\r\n");
}

/* ---------- shadow state machine ---------- */
enum { SH_IDLE = PDA_SH_IDLE, SH_PREWARM = PDA_SH_PREWARM, SH_WAIT_START = PDA_SH_WAIT_START,
       SH_ACTIVE = PDA_SH_ACTIVE, SH_CONFLICT = PDA_SH_CONFLICT };
typedef struct {
    int state;
    Snapshot ctx;
    Binding target;
    u64 target_obj;
    u64 ov_prop;
    u64 data_ptr, hud_obj, spare_old;
    u32 capacity;
    u64 retry_deadline, delay_until, next_tick_at, window_end;
    int fg_mode;
    u32 input_base;
    int prewarm_asset_attempted;
    int prewarm_attempts;
    int sched_defer_logged;
    int abort_requested;
    u64 active_fail_since;
    unsigned active_fail_count;
    u64 active_started_at;
    char reason[64];
    int conflict_logged;
} Shadow;
static Shadow sh;
/* Manual console commands are posted by thin UE4SS Lua bridge exports and
   consumed by the worker thread; no shadow logic runs in Lua. */
static volatile long cmd_slot = 0; /* 0 none, 1 test3, 2 test5, 3 abort */
static unsigned manual_pending_seconds = 0;
static unsigned sh_run_seconds = 0;
static int auto_disabled_logged = 0;
static u64 next_diag_at = 0;

typedef struct { u64 index; u32 serial; u64 cls, obj; } ConsumedKey;
static ConsumedKey consumed[64];
static u32 consumed_count = 0;
static int consumed_has(const Binding* c) {
    u32 i;
    for (i = 0; i < consumed_count; i++)
        if (consumed[i].obj == c->obj && consumed[i].index == c->index && consumed[i].serial == c->serial)
            return 1;
    return 0;
}
static int consumed_add(const Binding* c) {
    if (consumed_has(c)) return 0;
    if (consumed_count >= 64) return 0;
    consumed[consumed_count].obj = c->obj;
    consumed[consumed_count].index = c->index;
    consumed[consumed_count].serial = c->serial;
    consumed[consumed_count].cls = c->cls;
    consumed_count++;
    return 1;
}

/* ---------- game-thread job/tick hook ---------- */
static volatile long job_state = 0; /* 0 idle, 1 queued, 2 running, 3 done */
static void (*job_fn)(void) = 0;
static int job_result = 0;
static u64 tick_slot_addr = 0, tick_original = 0, tick_engine_obj = 0;
static volatile long hook_quarantined = 0;
static int job_action = 0;
enum { ACT_PREWARM = 1, ACT_START = 2, ACT_TICK = 3, ACT_ABORT = 4 };

typedef void (*TickFn)(u64 engine, float dt, unsigned char idle);
static TickFn tick_original_fn = 0;

static void pda_tick_wrapper(u64 engine, float dt, unsigned char idle) {
    if (!tick_original_fn) return;
    tick_original_fn(engine, dt, idle);
    if (engine != tick_engine_obj) return;
    if (atom_load_long(&job_state) != 1) return;
    if (!atom_cas_long(&job_state, 1, 2)) return;
    if (job_fn) {
        __try { job_fn(); } __except (1) { str("PDA_JOB_EXCEPTION\r\n"); job_result = 0; }
    }
    atom_store_long(&job_state, 3);
}

static int find_tick_slot(u64 engine_obj, u64* slot_out, int* count_out, int* last_out) {
    u64 vt = qv(engine_obj);
    u64 entry = image_base + eng.tick_rva;
    u64 found = 0;
    int count = 0, last = -1, i;
    if (!vt) { if (count_out) *count_out = 0; if (last_out) *last_out = -1; return 0; }
    for (i = 0; i < 256; i++) {
        u64 v = 0;
        if (!rd(vt + 8ULL * (u64)i, &v, 8)) break;
        last = i;
        if (v == entry) { found = vt + 8ULL * (u64)i; count++; }
    }
    if (count_out) *count_out = count;
    if (last_out) *last_out = last;
    if (count != 1) return 0;
    *slot_out = found;
    return 1;
}

static u64 tick_fn_to_u64(TickFn f) { u64 v = 0; mem_copy_p(&v, &f, sizeof(v)); return v; }
static TickFn u64_to_tick_fn(u64 v) { TickFn f = 0; mem_copy_p(&f, &v, sizeof(f)); return f; }

static int restore_tick_slot(u64 slot, u64 original, u64 wrapper, D old_prot) {
    D tmp = 0;
    if (!VirtualProtect((void*)slot, 8, 4, &tmp)) { str("PDA_TICK_RESTORE_PROTECT_FAIL\r\n"); return 0; }
    if (qv(slot) == wrapper) {
        *(volatile u64*)slot = original;
    } else if (qv(slot) != original) {
        D tmp = 0;
        (void)VirtualProtect((void*)slot, 8, old_prot, &tmp);
        str("PDA_TICK_RESTORE_REJECT\r\n");
        return 0;
    }
    if (!VirtualProtect((void*)slot, 8, old_prot, &tmp)) { str("PDA_TICK_RESTORE_PROTECT_FAIL\r\n"); return 0; }
    if (!protect_same(slot, old_prot) || qv(slot) != original) {
        str("PDA_TICK_RESTORE_REJECT\r\n");
        return 0;
    }
    return 1;
}

static int schedule_job(void (*fn)(void), const Binding* engine_b, int timeout_ms) {
    u64 slot = 0, now = 0, deadline, wrapper = 0;
    D prot = 0;
    int i, waited_run = 0, attempt, count = 0, last = -1;
    int cancel_attempted = 0, cancel_ok = 0;
    long st;
    if (atom_load_long(&hook_quarantined)) return -1;
    if (!engine_b || !valid_binding(engine_b)) return -1;
    if (atom_load_long(&job_state) != 0) return -1;
    for (attempt = 0; attempt < 5; attempt++) {
        count = 0; last = -1;
        if (find_tick_slot(engine_b->obj, &slot, &count, &last)) break;
        Sleep(1);
    }
    if (attempt == 5) {
        str("PDA_TICK_SLOT_REJECT count="); dec_u((u64)(unsigned)count);
        str(" last="); dec_u(last >= 0 ? (u64)(unsigned)last : 0xFFFFFFFFu);
        str("\r\n");
        return -1;
    }
    tick_slot_addr = slot; tick_original = image_base + eng.tick_rva; tick_engine_obj = engine_b->obj;
    tick_original_fn = u64_to_tick_fn(tick_original);
    wrapper = tick_fn_to_u64(pda_tick_wrapper);
    job_fn = fn; job_result = -1;
    if (!VirtualProtect((void*)slot, 8, 4, &prot)) {
        str("PDA_TICK_PROTECT_FAIL\r\n");
        job_fn = 0;
        return -1;
    }
    if (qv(slot) != tick_original) {
        D tmp = 0;
        if (!VirtualProtect((void*)slot, 8, prot, &tmp) || !protect_same(slot, prot)) {
            str("PDA_TICK_RESTORE_PROTECT_FAIL\r\n");
            atom_store_long(&hook_quarantined, 1);
        }
        str("PDA_TICK_SLOT_CHANGED\r\n");
        job_fn = 0;
        return -1;
    }
    *(volatile u64*)slot = wrapper;
    {
        D tmp = 0;
        if (!VirtualProtect((void*)slot, 8, prot, &tmp) || !protect_same(slot, prot)) {
            str("PDA_TICK_RESTORE_PROTECT_FAIL\r\n");
            if (qv(slot) == wrapper) *(volatile u64*)slot = tick_original;
            atom_store_long(&hook_quarantined, 1);
            job_fn = 0;
            return -1;
        }
    }
    atom_store_long(&job_state, 1);
    deadline = GetTickCount64() + (u64)(timeout_ms > 0 ? timeout_ms : 3000);
    for (i = 0; i < 200000; i++) {
        st = atom_load_long(&job_state);
        now = GetTickCount64();
        if (st == 3) break;
        if (st == 1 && now >= deadline) {
            cancel_attempted = 1;
            cancel_ok = atom_cas_long(&job_state, 1, 3);
            if (cancel_ok) { st = 3; break; }
            st = atom_load_long(&job_state);
            if (st == 3) break;
        }
        if (st == 2 && now >= deadline && !waited_run) { waited_run = 1; deadline = now + 5000ULL; }
        if (st == 2 && now >= deadline) break;
        Sleep(1);
    }
    st = atom_load_long(&job_state);
    if (st == 1) {
        cancel_attempted = 1;
        cancel_ok = atom_cas_long(&job_state, 1, 3);
        st = atom_load_long(&job_state);
        if (cancel_ok) st = 3;
    }
    if (!pda_schedule_timeout_can_clear((int)st, cancel_attempted, cancel_ok)) {
        /* Wrapper may still be using job_fn/tick_original_fn: never rewrite
           those globals or reuse the scheduler; restore slot and quarantine. */
        str("PDA_TICK_TIMEOUT_INFLIGHT\r\n");
        atom_store_long(&hook_quarantined, 1);
        (void)restore_tick_slot(slot, tick_original, wrapper, prot);
        return -1;
    }
    if (!restore_tick_slot(slot, tick_original, wrapper, prot)) {
        atom_store_long(&hook_quarantined, 1);
        atom_store_long(&job_state, 0);
        job_fn = 0;
        return -1;
    }
    {
        int result = job_result;
        atom_store_long(&job_state, 0);
        job_fn = 0;
        return result;
    }
}

/* ---------- OpenViews reader ---------- */
typedef struct {
    int header_ok, data_ok, entries_ok, spare_ok;
    u64 data_ptr, hud_obj, spare_old;
    u32 count, capacity;
    u64 entries[PDA_OPENVIEWS_MAX];
} OvSnap;

typedef struct { int known; u64 cls, off; } OvPropCache;
/* Per-thread caches (PDAR-028): worker and game-thread jobs never share the
   OpenViews property offset. Each cache is read/written by exactly one thread
   owned by this core; no cross-thread fields or atomics are required. */
static OvPropCache ovprop_game_cache;
static OvPropCache ovprop_worker_cache;

static int resolve_openviews_prop(u64 manager_cls, u64 manager_size, u64* off_out, OvPropCache* cache) {
    u64 off = 0, size = 0, dim = 0;
    if (cache->known && cache->cls == manager_cls) { *off_out = cache->off; return 1; }
    if (!findprop_off(manager_cls, "OpenViews", &off, &size, &dim)) return 0;
    if (size != 16 || dim != 1 || off >= manager_size || manager_size - off < 16) return 0;
    cache->off = off; cache->cls = manager_cls; cache->known = 1;
    *off_out = off;
    return 1;
}

static int read_openviews_ex(const Binding* manager, u64* off_out, OvSnap* s,
                             u64 target_obj_for_check, OvPropCache* cache) {
    u64 off = 0;
    u8 h[16], h2[16], buf[512], buf2[512];
    u32 i;
    (void)target_obj_for_check;
    if (!valid_binding(manager)) return 0;
    if (!resolve_openviews_prop(manager->cls, manager->size, &off, cache)) return 0;
    *off_out = off;
    if (!rd(manager->obj + off, h, 16)) return 0;
    s->data_ptr = from8(h);
    s->count = u32le(h + 8);
    s->capacity = u32le(h + 12);
    s->header_ok = 0; s->data_ok = 0; s->entries_ok = 0; s->spare_ok = 0;
    s->hud_obj = 0; s->spare_old = 0;
    if (s->count > s->capacity || s->capacity > 64u || s->count > 64u) return 0;
    s->header_ok = 1;
    if (s->count || s->capacity) {
        if (s->data_ptr < 0x10000ULL || (s->data_ptr & 7ULL)) return 0;
    }
    s->data_ok = 1;
    if (s->count) {
        if (!rd(s->data_ptr, buf, (U)s->count * 8u)) return 0;
        if (!rd(s->data_ptr, buf2, (U)s->count * 8u) || !same(buf, buf2, (U)s->count * 8u)) return 0;
        for (i = 0; i < s->count; i++) {
            u64 e = from8(buf + i * 8u);
            s->entries[i] = e;
        }
        if (!rd(manager->obj + off, h2, 16) || !same(h, h2, 16)) return 0;
        s->entries_ok = 1;
        s->hud_obj = s->entries[0];
    } else {
        s->entries_ok = 1;
    }
    if (s->capacity >= 2u && s->data_ok) {
        u64 sp = 0;
        if (rd(s->data_ptr + 8, &sp, 8)) { s->spare_old = sp; s->spare_ok = 1; }
    }
    return 1;
}

/* Game-thread readers (jobs) use the game cache; worker readers use the worker
   cache below, so the two threads never share mutable cache state (PDAR-028). */
static int read_openviews(const Binding* manager, u64* off_out, OvSnap* s, u64 target_obj_for_check) {
    return read_openviews_ex(manager, off_out, s, target_obj_for_check, &ovprop_game_cache);
}
static int worker_read_openviews(const Binding* manager, u64* off_out, OvSnap* s, u64 target_obj_for_check) {
    return read_openviews_ex(manager, off_out, s, target_obj_for_check, &ovprop_worker_cache);
}

/* Worker-thread only (uses worker-owned class cache). Checks whether a real
   W_PDABookView_C is currently listed in UIManagerEx.OpenViews; called before
   shadow insertion, never during our own active window. */
static int worker_real_pda_open(const Binding* manager) {
    OvSnap ov;
    u64 off = 0;
    u32 i;
    if (!manager || !valid_binding(manager)) return 0;
    if (!worker_read_openviews(manager, &off, &ov, 0) || !ov.entries_ok) return 0;
    for (i = 0; i < ov.count && i < PDA_OPENVIEWS_MAX; i++) {
        Binding eb;
        u64 e = ov.entries[i];
        if (!e) continue;
        if (capture_binding(e, &eb) && classify_class(eb.cls) == CT_PDAVIEW) return 1;
    }
    return 0;
}

/* ---------- diagnostic view/OpenViews tracking (Diagnostics=1, no UObject refs held) ---------- */
typedef struct { u64 id; int open; } DiagTrack;
static DiagTrack diag_track[32];
static u32 diag_track_count = 0;
static int diag_ov_valid = 0;
static u32 diag_ov_count = 0, diag_ov_cap = 0;
static u64 diag_ov_ids[64];
static u64 diag_start_tick = 0;

static void diag_log_view(const char* ev, u64 id) {
    str("PDA_DIAG_VIEW event="); str(ev);
    str(" id="); dec_u(id >> 32); str(":"); dec_u((u32)(id & 0xFFFFFFFFu));
    str(" t_s="); dec_u((GetTickCount64() - diag_start_tick) / 1000ULL); str("\r\n");
}

static void diag_log_openviews(const u64* ids, u32 count, u32 cap) {
    u32 i;
    str("PDA_DIAG_OPENVIEWS count="); dec_u(count); str(" cap="); dec_u(cap); str(" ids=");
    for (i = 0; i < count && i < 64u; i++) {
        if (i) str("|");
        if (ids[i]) {
            dec_u(ids[i] >> 32); str(":");
            dec_u((u32)(ids[i] & 0xFFFFFFFFu));
        } else {
            str("-");
        }
    }
    str(" t_s="); dec_u((GetTickCount64() - diag_start_tick) / 1000ULL); str("\r\n");
}

static void diagnostics_update(void) {
    u32 i, j, k, n = diag_scan_count;
    u64 cur[32], ov_ids[64];
    u32 ov_count = 0, ov_cap = 0;
    int ov_ok = 0;
    OvSnap ov;
    u64 off = 0;
    if (!config_loaded || !cfg.diagnostics) return;
    if (diag_scan_has_manager && valid_binding(&diag_scan_manager)) {
        if (worker_read_openviews(&diag_scan_manager, &off, &ov, 0)) {
            ov_ok = 1;
            ov_count = ov.count > 64u ? 64u : ov.count;
            ov_cap = ov.capacity;
            for (i = 0; i < ov_count; i++) {
                Binding eb;
                if (ov.entries[i] && capture_binding(ov.entries[i], &eb))
                    ov_ids[i] = ((u64)eb.index << 32) | (u64)eb.serial;
                else
                    ov_ids[i] = 0;
            }
        }
    }
    if (ov_ok) {
        int changed = (!diag_ov_valid || ov_count != diag_ov_count || ov_cap != diag_ov_cap) ? 1 : 0;
        if (!changed) {
            for (i = 0; i < ov_count; i++)
                if (ov_ids[i] != diag_ov_ids[i]) { changed = 1; break; }
        }
        if (changed) {
            diag_ov_valid = 1; diag_ov_count = ov_count; diag_ov_cap = ov_cap;
            for (i = 0; i < ov_count; i++) diag_ov_ids[i] = ov_ids[i];
            diag_log_openviews(ov_ids, ov_count, ov_cap);
        }
    }
    if (diag_scan_overflow) return;
    if (n > 32u) n = 32u;
    for (i = 0; i < n; i++) cur[i] = diag_scan_id[i];
    for (i = 0; i < diag_track_count;) {
        int found = 0;
        for (j = 0; j < n; j++) if (diag_track[i].id == cur[j]) { found = 1; break; }
        if (!found) {
            diag_log_view("GONE", diag_track[i].id);
            for (j = i + 1; j < diag_track_count; j++) diag_track[j - 1] = diag_track[j];
            diag_track_count--;
        } else {
            i++;
        }
    }
    for (j = 0; j < n; j++) {
        int idx = -1, is_open = 0;
        for (i = 0; i < diag_track_count; i++)
            if (diag_track[i].id == cur[j]) { idx = (int)i; break; }
        if (ov_ok) {
            for (k = 0; k < ov_count; k++)
                if (ov_ids[k] == cur[j]) { is_open = 1; break; }
        }
        if (idx < 0) {
            if (diag_track_count < 32u) {
                diag_track[diag_track_count].id = cur[j];
                diag_track[diag_track_count].open = is_open;
                diag_track_count++;
                diag_log_view("NEW", cur[j]);
                if (is_open) diag_log_view("OPEN", cur[j]);
            }
        } else if (ov_ok && is_open != diag_track[idx].open) {
            diag_track[idx].open = is_open;
            diag_log_view(is_open ? "OPEN" : "CLOSE", cur[j]);
        }
    }
}

/* Diagnostics-only timing markers (no addresses): never emitted when
   Diagnostics=0. k1/k2 may be NULL; t_s is seconds since core start. */
static void diag_perf_pair(const char* ev, const char* k1, u64 v1, const char* k2, u64 v2) {
    if (!config_loaded || !cfg.diagnostics) return;
    str("PDA_PERF event="); str(ev);
    if (k1) { str(" "); str(k1); str("="); dec_u(v1); }
    if (k2) { str(" "); str(k2); str("="); dec_u(v2); }
    str(" t_s="); dec_u((GetTickCount64() - diag_start_tick) / 1000ULL); str("\r\n");
}

/* Verified target writes (read-check-write-readback) executed inside the
   game-thread job; not hardware-atomic CAS, callers must hold game-thread
   exclusivity via the validated Tick job. */
static int write_verified_u64(u64 addr, u64 expect, u64 desired) {
    u64 cur = 0, back = 0;
    if (!rd(addr, &cur, 8) || cur != expect) return 0;
    if (!wr(addr, &desired, 8)) return 0;
    if (!rd(addr, &back, 8) || back != desired) return 0;
    return 1;
}
static int write_verified_u32(u64 addr, u32 expect, u32 desired) {
    u32 cur = 0, back = 0;
    if (!rd(addr, &cur, 4) || cur != expect) return 0;
    if (!wr(addr, &desired, 4)) return 0;
    if (!rd(addr, &back, 4) || back != desired) return 0;
    return 1;
}
static int binding_is_pda_view(const Binding* b) {
    /* Game-thread job path uses uncached class-name traversal, keeping the
       worker-only class cache free of cross-thread writes. */
    return b && derives(b->cls, "W_PDABookView_C");
}
static int query_foreground(void) {
    H w = GetForegroundWindow();
    D pid = 0;
    if (!w) return 0;
    if (!GetWindowThreadProcessId(w, &pid) || !pid) return -1;
    return pid == GetCurrentProcessId() ? 1 : 0;
}
static int query_input_idle(u32* dwtime_out, u32* idle_out) {
    struct { u32 cbSize; u32 dwTime; } info;
    u32 now32 = (u32)GetTickCount64();
    info.cbSize = 8; info.dwTime = 0;
    if (!GetLastInputInfo(&info)) return 0;
    *dwtime_out = info.dwTime;
    *idle_out = now32 - info.dwTime;
    return 1;
}

static void set_conflict(const char* msg) {
    str(msg); str("\r\n");
    sh.state = SH_CONFLICT;
    sh.abort_requested = 0;
    sh.active_fail_since = 0;
    sh.active_fail_count = 0;
    sh.active_started_at = 0;
    job_result = 0;
}

static void active_sched_fail(u64 now) {
    if (!sh.active_fail_since) sh.active_fail_since = now;
    sh.active_fail_count++;
    if (pda_active_sched_should_abort(now, sh.active_fail_since, sh.active_fail_count)) {
        sh.state = SH_CONFLICT;
        sh.abort_requested = 0;
        sh_run_seconds = 0;
        manual_pending_seconds = 0;
        if (!sh.conflict_logged) {
            sh.conflict_logged = 1;
            str("SHADOW_CONFLICT_SCHEDULE_TIMEOUT_EXIT_GAME\r\n");
            str("PDA_CONFLICT_DISABLED\r\n");
        }
    }
    if (sh.state == SH_ACTIVE) sh.next_tick_at = now + 100ULL;
}

/* job actions */
static void job_prewarm(void) {
    u64 result = 0;
    Binding tb;
    int exc = 0;
    if (!valid_binding(&sh.ctx.manager) || !valid_binding(&sh.ctx.controller) ||
        !valid_binding(&sh.ctx.pawn)) { str("PDA_PREWARM_REJECT context_changed\r\n"); job_result = 0; return; }
    if (!reflect_validate()) { str("PDA_PREWARM_REJECT reflection_unavailable\r\n"); job_result = 0; return; }
    if (!sh.prewarm_asset_attempted) {
        sh.prewarm_asset_attempted = 1;
        if (!asset_preload_pda_view()) { str("PDA_PREWARM_REJECT asset_load_failed\r\n"); job_result = 0; return; }
    }
    sh.prewarm_attempts++;
    str("CALL_BEGIN_ID_10\r\n");
    __try {
        result = ((u64 (*)(u64, int))(image_base + eng.fn_rva))(sh.ctx.manager.obj, (int)PDA_VIEW_ID_PDA);
    } __except (1) { exc = 1; result = 0; }
    str("CALL_RETURN ");
    {
        Binding cb;
        if (result && capture_binding(result, &cb)) {
            dec_u((u64)cb.index); str(":"); dec_u((u64)cb.serial);
        } else {
            str("-");
        }
    }
    str("\r\n");
    if (exc || !result) {
        if (!exc && sh.prewarm_attempts < 20) {
            str("PDA_PREWARM_CLASS_PENDING attempt="); dec_u((u64)sh.prewarm_attempts); str("\r\n");
            job_result = 2; return;
        }
        str("PDA_PREWARM_REJECT call_failed\r\n"); job_result = 0; return;
    }
    if (!capture_binding(result, &tb)) { str("PDA_PREWARM_REJECT returned_not_uobject\r\n"); job_result = 0; return; }
    if (!binding_is_pda_view(&tb)) { str("PDA_PREWARM_REJECT returned_wrong_class\r\n"); job_result = 0; return; }
    {
        u32 vid = 0;
        if (!rd(result + 0x308, &vid, 4) || vid != PDA_VIEW_ID_PDA) {
            str("PDA_PREWARM_REJECT view_id_mismatch\r\n"); job_result = 0; return;
        }
    }
    sh.target = tb; sh.target_obj = tb.obj;
    str("PDA_PREWARM_OK "); dec_u((u64)tb.index); str(":"); dec_u((u64)tb.serial); str("\r\n");
    job_result = 1;
}

static int do_restore(const char* reason) {
    OvSnap ov;
    u64 off = 0;
    PdaRestoreView rv;
    if (!valid_binding(&sh.ctx.manager)) { set_conflict("SHADOW_CONFLICT_CONTEXT_OR_ARRAY_EXIT_GAME"); return 0; }
    if (!read_openviews(&sh.ctx.manager, &off, &ov, sh.target_obj)) { set_conflict("SHADOW_CONFLICT_DURING_WINDOW_EXIT_GAME"); return 0; }
    zero_mem(&rv, sizeof(rv));
    rv.header_ok = ov.header_ok; rv.data_ptr = ov.data_ptr; rv.count = ov.count; rv.capacity = ov.capacity;
    rv.entries_readable = ov.entries_ok; rv.first = ov.count ? ov.entries[0] : 0;
    rv.second = ov.count > 1 ? ov.entries[1] : 0;
    rv.saved_capacity = sh.capacity; rv.saved_data = sh.data_ptr; rv.saved_hud = sh.hud_obj;
    rv.saved_spare = sh.spare_old; rv.target = sh.target_obj;
    {
        int plan = pda_plan_restore(&rv);
        if (plan != PDA_RESTORE_OK) {
            set_conflict("SHADOW_CONFLICT_DURING_WINDOW_EXIT_GAME");
            return 0;
        }
    }
    /* count back 2 -> 1 first, then spare slot target -> old */
    if (!write_verified_u32(sh.ctx.manager.obj + off + 8, 2, 1)) { set_conflict("SHADOW_CONFLICT_COUNT_RESTORE_EXIT_GAME"); return 0; }
    if (!write_verified_u64(sh.data_ptr + 8, sh.target_obj, sh.spare_old)) { set_conflict("SHADOW_CONFLICT_SLOT_RESTORE_EXIT_GAME"); return 0; }
    {
        OvSnap post;
        if (!read_openviews(&sh.ctx.manager, &off, &post, 0) || !post.header_ok || !post.entries_ok ||
            post.count != 1 || post.data_ptr != sh.data_ptr || post.capacity != sh.capacity ||
            post.hud_obj != sh.hud_obj || post.entries[0] != sh.hud_obj) {
            set_conflict("SHADOW_CONFLICT_POST_RESTORE_EXIT_GAME"); return 0;
        }
    }
    str("SHADOW_RESTORED reason="); str(reason); str("\r\n");
    job_result = 1;
    return 1;
}

static void job_start(void) {
    OvSnap ov;
    PdaOpenViewsView v;
    u64 off = 0;
    int fg, plan, i;
    if (!valid_binding(&sh.ctx.manager) || !valid_binding(&sh.ctx.controller) || !valid_binding(&sh.ctx.pawn)) {
        sh.reason[0] = 0; job_result = 0; return;
    }
    if (!valid_binding(&sh.target)) { str("PDA_SHADOW_REJECT target_invalid\r\n"); job_result = 0; return; }
    if (!read_openviews(&sh.ctx.manager, &off, &ov, sh.target_obj)) { str("SHADOW_DEFER_INVALID_OPEN_ARRAY\r\n"); job_result = 0; return; }
    zero_mem(&v, sizeof(v));
    v.header_ok = ov.header_ok; v.data_ptr_ok = ov.data_ok; v.entries_readable = ov.entries_ok;
    v.count = ov.count; v.capacity = ov.capacity; v.data_ptr = ov.data_ptr;
    v.first_binding_valid = 0; v.first_view_id = 0xFFFFFFFFu;
    if (ov.count > 0) {
        Binding fb;
        if (ov.hud_obj && capture_binding(ov.hud_obj, &fb)) {
            v.first_binding_valid = 1;
            (void)rd(ov.hud_obj + 0x308, &v.first_view_id, 4);
        }
    }
    for (i = 0; i < (int)ov.count; i++) {
        Binding eb;
        u64 e = ov.entries[i];
        if (!e) continue;
        if (e == sh.target_obj) v.target_present = 1;
        if (capture_binding(e, &eb) && binding_is_pda_view(&eb)) v.real_pda_present = 1;
    }
    v.spare_readable = ov.spare_ok; v.spare_old = ov.spare_old;
    v.target_valid = valid_binding(&sh.target); v.target_obj = sh.target_obj;
    plan = pda_plan_shadow_insert(&v);
    if (plan != PDA_PLAN_OK) {
        static int defer_last_fg = -2;
        static u32 defer_last_count = 0xFFFFFFFFu, defer_last_cap = 0xFFFFFFFFu;
        static u32 defer_last_first = 0xFFFFFFFFu;
        static int defer_last_plan = -1;
        int fg_now = query_foreground();
        if (pda_auto_skip_for_real_open(0, plan) && sh_run_seconds == 0) {
            /* 1.1 parity (shadowSeenRealOpen): an automatic attempt must not
               keep retrying or open a shadow window after a real PDA exists. */
            str("PDA_SHADOW_SKIP real_open\r\n");
            job_result = 3;
            return;
        }
        if (plan != defer_last_plan || ov.count != defer_last_count ||
            ov.capacity != defer_last_cap || v.first_view_id != defer_last_first ||
            fg_now != defer_last_fg) {
            defer_last_plan = plan; defer_last_count = ov.count;
            defer_last_cap = ov.capacity; defer_last_first = v.first_view_id;
            defer_last_fg = fg_now;
            str("PDA_SHADOW_DEFER "); str(pda_plan_reason(plan));
            str(" count="); dec_u(ov.count); str(" cap="); dec_u(ov.capacity);
            str(" first_id="); hex_u(v.first_view_id);
            str(" fg="); dec_u((u64)fg_now);
            str("\r\n");
        }
        job_result = 0; return;
    }
    fg = query_foreground();
    if (fg == 1) {
        u32 dw = 0, idle = 0;
        int ip;
        if (!query_input_idle(&dw, &idle)) { str("SHADOW_DEFER_INPUT_API\r\n"); job_result = 0; return; }
        ip = pda_input_policy(fg, idle);
        if (ip != PDA_INPUT_ALLOW) { str("PDA_SHADOW_DEFER "); str(pda_input_reason(ip)); str("\r\n"); job_result = 0; return; }
        sh.input_base = dw;
    } else if (fg < 0) {
        str("PDA_SHADOW_DEFER foreground_unknown\r\n"); job_result = 0; return;
    } else {
        sh.input_base = 0;
    }
    sh.fg_mode = fg;
    sh.data_ptr = ov.data_ptr; sh.hud_obj = ov.hud_obj; sh.spare_old = ov.spare_old; sh.capacity = ov.capacity;
    if (!write_verified_u64(sh.data_ptr + 8, sh.spare_old, sh.target_obj)) { set_conflict("SHADOW_CONFLICT_INSERT_SLOT_EXIT_GAME"); return; }
    if (!write_verified_u32(sh.ctx.manager.obj + off + 8, 1, 2)) {
        (void)write_verified_u64(sh.data_ptr + 8, sh.target_obj, sh.spare_old);
        set_conflict("SHADOW_CONFLICT_INSERT_COUNT_EXIT_GAME"); return;
    }
    {
        OvSnap post;
        if (!read_openviews(&sh.ctx.manager, &off, &post, 0) || !post.header_ok || !post.entries_ok ||
            post.count != 2 || post.data_ptr != sh.data_ptr || post.capacity != sh.capacity ||
            post.entries[0] != sh.hud_obj || post.entries[1] != sh.target_obj) {
            set_conflict("SHADOW_CONFLICT_POST_INSERT_EXIT_GAME"); return;
        }
    }
    {
        unsigned secs = sh_run_seconds ? sh_run_seconds : cfg.shadow_seconds;
        if (secs != 3u && secs != 5u) secs = 3u;
        sh.window_end = GetTickCount64() + (u64)secs * 1000ULL;
        str(secs == 5u ? "SHADOW_BEGIN_5000MS\r\n" : "SHADOW_BEGIN_3000MS\r\n");
    }
    str("SHADOW_MODE_"); str(fg == 1 ? "FOREGROUND\r\n" : "BACKGROUND\r\n");
    str("SHADOW_OPEN_MEMBER "); dec_u((u64)sh.target.index); str(":"); dec_u((u64)sh.target.serial); str("\r\n");
    job_result = 1;
}

static void job_tick(void) {
    OvSnap ov;
    u64 off = 0, now = GetTickCount64();
    int ctx_ok;
    if (sh.state == SH_CONFLICT) { job_result = 0; return; }
    ctx_ok = valid_binding(&sh.ctx.manager) && valid_binding(&sh.ctx.controller) && valid_binding(&sh.ctx.pawn);
    if (!ctx_ok) {
        (void)do_restore("context_abort");
        return;
    }
    if (!read_openviews(&sh.ctx.manager, &off, &ov, 0)) {
        set_conflict("SHADOW_CONFLICT_DURING_WINDOW_EXIT_GAME"); return;
    }
    if (!ov.header_ok || !ov.entries_ok || ov.count != 2 || ov.data_ptr != sh.data_ptr ||
        ov.capacity != sh.capacity || ov.entries[0] != sh.hud_obj || ov.entries[1] != sh.target_obj) {
        set_conflict("SHADOW_CONFLICT_DURING_WINDOW_EXIT_GAME"); return;
    }
    {
        int fg = query_foreground();
        if (fg < 0) { (void)do_restore("foreground_unknown"); return; }
        if (fg == 1) {
            u32 dw = 0, idle = 0;
            if (!query_input_idle(&dw, &idle)) { (void)do_restore("input_api"); return; }
            if (idle <= PDA_INPUT_IDLE_DEFER_MS) { (void)do_restore("foreground_input"); return; }
        }
    }
    if (now >= sh.window_end) { (void)do_restore("closed"); return; }
    job_result = 2;
}

static void shadow_job(void) {
    if (job_action == ACT_PREWARM) job_prewarm();
    else if (job_action == ACT_START) job_start();
    else if (job_action == ACT_TICK) job_tick();
    else if (job_action == ACT_ABORT) {
        if (do_restore("manual_abort")) job_result = 1;
        else job_result = 0;
    }
    else job_result = 0;
}


/* ---------- worker loop ---------- */
static void handle_command(long c, u64 now) {
    PdaCommandContext ctx;
    int act, reason;
    (void)now;
    zero_mem(&ctx, sizeof(ctx));
    ctx.state = sh.state;
    ctx.config_valid = (config_loaded && cfg.valid) ? 1 : 0;
    if (c == 3) {
        act = pda_plan_command_abort(&ctx, &reason);
        if (act == PDA_CMD_ACTION_ABORT_ACTIVE) {
            sh.abort_requested = 1;
            str("SHADOW_ABORT_REQUESTED\r\n");
        } else if (act == PDA_CMD_ACTION_ABORT_PREWINDOW) {
            sh.state = SH_IDLE;
            sh.abort_requested = 0;
            sh_run_seconds = 0;
            manual_pending_seconds = 0;
            scan_restart();
            str("SHADOW_ABORTED stage=prewindow reason=manual_abort\r\n");
        } else if (act == PDA_CMD_ACTION_ABORT_IDLE) {
            str("SHADOW_ABORT_IDLE\r\n");
        } else {
            str("SHADOW_REFUSE "); str(pda_command_reason(reason)); str("\r\n");
        }
        return;
    }
    ctx.live_ready = (live_valid && stable_passes >= 4) ? 1 : 0;
    ctx.controller_used = (live_valid && consumed_has(&live_snap.controller)) ? 1 : 0;
    ctx.reflection_ready = reflect_ready() ? 1 : 0;
    {
        unsigned secs = (c == 1) ? 3u : 5u;
        act = pda_plan_command_test(&ctx, secs, &reason);
        if (act == PDA_CMD_ACTION_QUEUE) {
            manual_pending_seconds = secs;
            str("SHADOW_QUEUED seconds="); dec_u((u64)secs);
            str("; close console and DO NOT open any UI until test ends\r\n");
        } else {
            str("SHADOW_REFUSE "); str(pda_command_reason(reason)); str("\r\n");
        }
    }
}

static void shadow_worker_step(u64 now) {
    long cmd = atom_load_long(&cmd_slot);
    if (cmd && atom_cas_long(&cmd_slot, cmd, 0)) handle_command(cmd, now);
    if (!config_loaded) return;
    if (!cfg.auto_shadow && !auto_disabled_logged) {
        auto_disabled_logged = 1;
        str("PDA_AUTO_DISABLED config AutoShadow=0\r\n");
    }
    if (cfg.diagnostics && now >= next_diag_at) {
        next_diag_at = now + 5000ULL;
        str("PDA_DIAG state="); dec_u((u64)sh.state);
        str(" scan="); dec_u((u64)(scan.active ? 1 : 0));
        str(" live="); dec_u((u64)(live_valid ? 1 : 0));
        str(" stable="); dec_u((u64)stable_passes);
        str(" consumed="); dec_u((u64)consumed_count);
        str(" refl="); dec_u((u64)(refl.meta_ok ? 1 : 0));
        str(" auto="); dec_u((u64)cfg.auto_shadow);
        str(" seconds="); dec_u((u64)(sh_run_seconds ? sh_run_seconds : cfg.shadow_seconds));
        str(" diagnostics=1\r\n");
    }
    if (sh.state == SH_CONFLICT) return;
    if (sh.state == SH_IDLE) {
        int want_auto = cfg.auto_shadow ? 1 : 0;
        int want_manual = manual_pending_seconds ? 1 : 0;
        if (!want_auto && !want_manual) return;
        if (live_valid && stable_passes >= 4) {
            if (consumed_has(&live_snap.controller)) { manual_pending_seconds = 0; return; }
            /* PDAR-027: only an actually open real PDA (OpenViews) may consume
               the automatic attempt; a prewarmed-but-closed view (our target)
               must not suppress prewarm for a new controller in the same world. */
            if (want_auto && !want_manual &&
                worker_real_pda_open(&live_snap.manager)) {
                if (!consumed_add(&live_snap.controller)) {
                    str("REFUSE_CONTROLLER_LIMIT\r\n"); sh.state = SH_CONFLICT; return;
                }
                str("AUTO_SKIP existing_pda controller=");
                dec_u((u64)live_snap.controller.index); str(":");
                dec_u((u64)live_snap.controller.serial); str("\r\n");
                return;
            }
            if (!reflect_ready()) {
                if (!want_manual && !refl.pending_logged) {
                    refl.pending_logged = 1;
                    str(refl.conflict ? "PDA_REFLECTION_REJECT conflict\r\n" : "PDA_REFLECTION_PENDING\r\n");
                }
                return;
            }
            if (!consumed_add(&live_snap.controller)) { str("REFUSE_CONTROLLER_LIMIT\r\n"); sh.state = SH_CONFLICT; manual_pending_seconds = 0; return; }
            sh.ctx = live_snap;
            sh_run_seconds = manual_pending_seconds;
            manual_pending_seconds = 0;
            sh.abort_requested = 0;
            sh.state = SH_PREWARM; sh.conflict_logged = 0;
            sh.target.obj = 0; sh.target_obj = 0;
            sh.prewarm_asset_attempted = 0; sh.prewarm_attempts = 0;
            sh.sched_defer_logged = 0;
            sh.delay_until = 0; sh.retry_deadline = now + 30000ULL; sh.next_tick_at = 0;
            sh.active_started_at = 0;
            str("AUTO_QUEUED controller="); dec_u((u64)sh.ctx.controller.index); str(":"); dec_u((u64)sh.ctx.controller.serial);
            str(" stable="); dec_u(stable_passes);
            if (sh_run_seconds) { str(" manual_seconds="); dec_u((u64)sh_run_seconds); }
            str("\r\n");
        }
        return;
    }
    if (sh.state == SH_PREWARM) {
        int r;
        u64 op_t0;
        if (sh_run_seconds == 0 && worker_real_pda_open(&sh.ctx.manager)) {
            str("PDA_SHADOW_SKIP real_open\r\n");
            sh.state = SH_IDLE; sh_run_seconds = 0; manual_pending_seconds = 0;
            return;
        }
        if (now < sh.delay_until) return;
        if (now > sh.retry_deadline) {
            str("PDA_PREWARM_REJECT timeout\r\n");
            sh.state = SH_IDLE; sh_run_seconds = 0; manual_pending_seconds = 0;
            return;
        }
        job_action = ACT_PREWARM; sh.reason[0] = 0;
        op_t0 = GetTickCount64();
        r = schedule_job(shadow_job, &sh.ctx.engine, 3000);
        if (r == 1) {
            u64 op_t1 = GetTickCount64();
            diag_perf_pair("prewarm", "ms", op_t1 - op_t0, "since_ready_ms", op_t1 - diag_ready_tick);
            sh.state = SH_WAIT_START;
            sh.retry_deadline = now + 120000ULL;
            sh.delay_until = now + 250ULL;
            sh.next_tick_at = now + 100ULL;
        } else if (r == 2) {
            sh.delay_until = now + 100ULL;
        } else if (r < 0) {
            if (!sh.sched_defer_logged) {
                sh.sched_defer_logged = 1;
                str("PDA_PREWARM_DEFER schedule_reject\r\n");
            }
            sh.delay_until = now + 100ULL;
        } else {
            str("PDA_PREWARM_REJECT schedule_or_call_failed\r\n");
            sh.state = SH_IDLE; sh_run_seconds = 0; manual_pending_seconds = 0;
        }
        return;
    }
    if (sh.state == SH_WAIT_START) {
        if (sh_run_seconds == 0 && worker_real_pda_open(&sh.ctx.manager)) {
            str("PDA_SHADOW_SKIP real_open\r\n");
            sh.state = SH_IDLE; sh_run_seconds = 0; manual_pending_seconds = 0;
            sh.abort_requested = 0;
            return;
        }
        if (now < sh.delay_until) return;
        if (now > sh.retry_deadline) {
            str("PDA_SHADOW_TIMEOUT\r\n");
            sh.state = SH_IDLE; sh_run_seconds = 0; manual_pending_seconds = 0;
            scan_restart(); return;
        }
        job_action = ACT_START;
        {
            int r = schedule_job(shadow_job, &sh.ctx.engine, 3000);
            if (r == 1) {
                sh.active_started_at = GetTickCount64();
                diag_perf_pair("shadow_start", "since_ready_ms",
                               sh.active_started_at - diag_ready_tick, 0, 0);
                sh.state = SH_ACTIVE;
                sh.next_tick_at = now + 100ULL;
                sh.active_fail_since = 0;
                sh.active_fail_count = 0;
                str("PDA_SHADOW_ACTIVE\r\n");
            } else if (r == 3) {
                sh.state = SH_IDLE;
                sh_run_seconds = 0; manual_pending_seconds = 0;
                sh.abort_requested = 0;
                sh.active_started_at = 0;
            } else if (sh.state == SH_CONFLICT) {
                sh_run_seconds = 0; manual_pending_seconds = 0;
                sh.active_started_at = 0;
                if (!sh.conflict_logged) { sh.conflict_logged = 1; str("PDA_CONFLICT_DISABLED\r\n"); }
            } else {
                sh.delay_until = now + 250ULL;
            }
        }
        return;
    }
    if (sh.state == SH_ACTIVE) {
        if (sh.abort_requested) {
            if (now < sh.next_tick_at) return;
            job_action = ACT_ABORT;
            {
                int r = schedule_job(shadow_job, &sh.ctx.engine, 3000);
                if (r == 1) {
                    str("PDA_SHADOW_ABORTED\r\n");
                    sh.abort_requested = 0; sh_run_seconds = 0; manual_pending_seconds = 0;
                    sh.state = SH_IDLE; sh.active_fail_since = 0; sh.active_fail_count = 0;
                    sh.active_started_at = 0;
                    scan_restart();
                } else if (sh.state == SH_CONFLICT) {
                    sh.abort_requested = 0; sh_run_seconds = 0; manual_pending_seconds = 0;
                    sh.active_started_at = 0;
                    if (!sh.conflict_logged) { sh.conflict_logged = 1; str("PDA_CONFLICT_DISABLED\r\n"); }
                } else {
                    active_sched_fail(now);
                }
            }
            return;
        }
        if (now < sh.next_tick_at) return;
        job_action = ACT_TICK;
        {
            int r = schedule_job(shadow_job, &sh.ctx.engine, 3000);
            if (r == 1) {
                u64 done_at = GetTickCount64();
                if (sh.active_started_at && done_at >= sh.active_started_at)
                    diag_perf_pair("shadow_end", "ms", done_at - sh.active_started_at,
                                   "since_ready_ms", done_at - diag_ready_tick);
                str("PDA_SHADOW_DONE\r\n");
                sh.state = SH_IDLE; sh_run_seconds = 0; manual_pending_seconds = 0; sh.abort_requested = 0;
                sh.active_fail_since = 0; sh.active_fail_count = 0;
                sh.active_started_at = 0;
                scan_restart();
            } else if (r == 2) {
                sh.active_fail_since = 0; sh.active_fail_count = 0;
                sh.next_tick_at = now + 100ULL;
            } else if (r == 3) {
                /* defensive: job_start skip for auto mode (normally handled above) */
                sh.state = SH_IDLE; sh_run_seconds = 0; manual_pending_seconds = 0;
                sh.abort_requested = 0; sh.active_started_at = 0;
            } else if (sh.state == SH_CONFLICT) {
                sh_run_seconds = 0; manual_pending_seconds = 0;
                sh.active_started_at = 0;
                if (!sh.conflict_logged) { sh.conflict_logged = 1; str("PDA_CONFLICT_DISABLED\r\n"); }
            } else {
                /* bounded retry on scheduler/job failure */
                active_sched_fail(now);
            }
        }
        return;
    }
}

/* ---------- init / exports ---------- */
static int wait_layout(void) {
    int i;
    for (i = 0; i < 1200; i++) {
        u8 h[32], h2[32], sample[24 * 128];
        u64 chunks;
        u32 max, num, mc, nc, good = 0, bad = 0, n, k;
        if (!rd(arr_base(), h, 32)) { Sleep(100); continue; }
        chunks = from8(h); max = u32le(h + 16); num = u32le(h + 20); mc = u32le(h + 24); nc = u32le(h + 28);
        if (!chunks || !num || !max || !num || num > max || max > 16000000u || !nc || nc > mc ||
            mc > 1024u || (u64)nc * 65536ULL < (u64)num) {
            if (i == 0) str("LAYOUT_WAIT object array initialization\r\n");
            Sleep(100); continue;
        }
        n = num < 128u ? num : 128u;
        {
            u64 ch0 = qv(chunks);
            if (!ch0 || !rd(ch0, sample, (U)n * 24u)) { Sleep(100); continue; }
        }
        for (k = 0; k < n; k++) {
            u64 o = from8(sample + k * 24u), cls;
            u8 ob[24];
            if (!o) continue;
            if (!rd(o, ob, 24)) { bad++; continue; }
            if (u32le(ob + 12) != k || !(cls = from8(ob + 16)) || !qv(cls)) { bad++; continue; }
            good++;
        }
        if (!rd(arr_base(), h2, 32) || !same(h, h2, 32)) { Sleep(100); continue; }
        if (bad > good) return -1;
        if (good >= 8) return 1;
        Sleep(100);
    }
    return 0;
}

static int worker_init(void) {
    self_process = GetCurrentProcess();
    image_base = (u64)GetModuleHandleW(0);
    diag_start_tick = GetTickCount64();
    {
        W path[1024];
        D n = GetModuleFileNameW(core_module, path, 1024);
        D len = 0;
        const char tail[] = "PDAReady.log";
        H f;
        if (!n || n >= 1000) return 0;
        while (n && path[n - 1] != L'\\') n--;
        if (!n) return 0;
        while (tail[len]) { path[n + len] = (W)(unsigned char)tail[len]; len++; }
        path[n + len] = 0;
        f = CreateFileW(path, 4, 3, 0, 4, 0x80, 0);
        if (f != (H)-1) logf = f;
    }
    str("PDA Native Core 1.2 Alpha 3\r\n");
    str("PDA_ADAPTER="); str(atom_load_long(&core_adapter) == 1 ? "ASI" : "UE4SS"); str("\r\n");
    str("PDA_LOG_FILE=PDAReady.log\r\n");
    if (!image_base) { str("PDA_REJECT executable image\r\n"); return 0; }
    if (!discover_engine()) return 0;
    {
        int layout = wait_layout();
        if (layout != 1) { str("LAYOUT_REJECT object array\r\n"); return 0; }
        str("LAYOUT_OBJECT_ARRAY_OK\r\n");
    }
    (void)reflect_names_init();
    load_config_from_dir();
    if (!eng.ok) return 0;
    diag_ready_tick = GetTickCount64();
    str("PDA_READY; unified native core; ASI/UE4SS thin wrappers; dynamic discovery\r\n");
    return 1;
}

static D worker_thread(void* unused) {
    (void)unused;
    if (!worker_init()) { atom_store_long(&core_status, 3); return 0; }
    atom_store_long(&core_status, 2);
    for (;;) {
        u64 now = GetTickCount64();
        int scan_wanted = !scan_settled || (config_loaded && cfg.diagnostics);
        if (scan_wanted) {
            scan_step();
        } else if (now >= next_context_watch) {
            next_context_watch = now + 500ULL;
            if (live_valid && !live_context_still_valid()) mark_context_lost();
        }
        if (diag_pending) {
            diag_pending = 0;
            diagnostics_update();
        }
        if (now >= next_shadow_check) {
            next_shadow_check = now + 50ULL;
            shadow_worker_step(now);
        }
        Sleep((D)pda_worker_sleep_ms(scan.active ? 1 : 0, scan_settled ? 1 : 0, sh.state));
    }
}


/* Thin UE4SS Lua bridge entries: no Lua API calls, return 0 Lua results. */
static void submit_shadow_command(long code) {
    int i;
    for (i = 0; i < 200; i++) {
        if (atom_cas_long(&cmd_slot, 0, code)) return;
        Sleep(1);
    }
}
__declspec(dllexport) int PDA_LuaShadowTest3(void* lua_state) { (void)lua_state; submit_shadow_command(1); return 0; }
__declspec(dllexport) int PDA_LuaShadowTest5(void* lua_state) { (void)lua_state; submit_shadow_command(2); return 0; }
__declspec(dllexport) int PDA_LuaShadowAbort(void* lua_state) { (void)lua_state; submit_shadow_command(3); return 0; }

static int adapter_claim(unsigned edition) {
    if (edition < 1 || edition > 2) return 0;
    if (atom_cas_long(&core_adapter, -1, (long)edition)) return 1;
    return atom_load_long(&core_adapter) == (long)edition;
}

__declspec(dllexport) int PDA_StartWithEdition(unsigned edition) {
    long expected = 0;
    H t;
    if (!adapter_claim(edition)) { str("PDA_REJECT adapter mismatch\r\n"); return 0; }
    if (!atom_cas_long(&core_status, expected, 1)) return atom_load_long(&core_status) != 3;
    {
        H pinned = 0;
        if (!GetModuleHandleExW(5, (const W*)(u64)&PDA_StartWithEdition, &pinned)) {
            atom_store_long(&core_status, 3); return 0;
        }
    }
    t = CreateThread(0, 0, worker_thread, 0, 0, 0);
    if (!t) { atom_store_long(&core_status, 3); return 0; }
    (void)CloseHandle(t);
    return 1;
}
__declspec(dllexport) int PDA_Status(void) { return (int)atom_load_long(&core_status); }
__declspec(dllexport) int PDA_Start(void) { return PDA_StartWithEdition(1); }

extern void __security_init_cookie(void);
__attribute__((no_stack_protector))
int DllMain(H m, D reason, void* r) {
    (void)r;
    if (reason == 1) {
        __security_init_cookie();
        core_module = m;
    }
    return 1;
}
