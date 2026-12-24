/* PDA Ready 1.2 unified native core: portable config/shadow policy + pattern helpers.
   Host-testable (no Windows headers). See source/native/README.md. */
#ifndef PDA_POLICY_H
#define PDA_POLICY_H

typedef unsigned long long pda_u64;

#define PDA_VIEW_ID_PDA 10u
#define PDA_VIEW_ID_HUD 0x11u
#define PDA_OPENVIEWS_MAX 64u
#define PDA_MAX_PATTERN 96u

/* ---- config (ShadowConfig.txt) ---- */
typedef struct {
    int auto_shadow;          /* effective value: 0/1 */
    unsigned shadow_seconds;  /* 3/5 */
    int diagnostics;          /* 0/1 */
    int valid;                /* 1 = config accepted, 0 = invalid (auto disabled) */
    int present;              /* 1 = file found, 0 = defaults */
} PdaConfig;

/* Bounded path join check: dir_len + tail_len must fit with terminating NUL. */
int pda_path_join_fits(unsigned dir_len, unsigned tail_len, unsigned cap);

/* Active shadow window scheduler failure deadline (bounded retry). */
#define PDA_ACTIVE_SCHED_GIVEUP_MS 15000u
int pda_active_sched_should_abort(pda_u64 now_ms, pda_u64 first_fail_ms, unsigned failures);

/* After a scheduler timeout wait: 1 only when wrapper can no longer use job_*. */
int pda_schedule_timeout_can_clear(int state, int cancel_attempted, int cancel_ok);

void pda_config_defaults(PdaConfig* out);
/* Parses data-only config; never executes content. Returns 1 when accepted. */
int pda_parse_config(const char* text, unsigned len, PdaConfig* out);
int pda_config_equal(const PdaConfig* a, const PdaConfig* b);

/* ---- OpenViews snapshot / shadow insertion plan ---- */
typedef struct {
    int header_ok;            /* count/capacity/data layout valid */
    int data_ptr_ok;          /* data pointer readable/aligned when required */
    int entries_readable;     /* count entries were read and stable */
    unsigned count;
    unsigned capacity;
    pda_u64 data_ptr;
    int first_binding_valid;  /* entry 0 is a live, non-CDO widget */
    unsigned first_view_id;   /* *(u32*)(entry0 + 0x308) */
    int real_pda_present;     /* any entry is a W_PDABookView_C view */
    int target_present;       /* target view already in OpenViews */
    int spare_readable;       /* entry 1 read succeeded */
    pda_u64 spare_old;        /* original spare slot value */
    int target_valid;         /* target prewarmed view binding valid */
    pda_u64 target_obj;
} PdaOpenViewsView;

enum {
    PDA_PLAN_OK = 0,
    PDA_PLAN_INVALID_ARRAY = 1,
    PDA_PLAN_HUD_NOT_READY = 2,
    PDA_PLAN_REAL_PDA_OPEN = 3,
    PDA_PLAN_OTHER_VIEW = 4,
    PDA_PLAN_NO_SPARE_CAPACITY = 5,
    PDA_PLAN_UNREADABLE_SPARE = 6,
    PDA_PLAN_TARGET_INVALID = 7
};
int pda_plan_shadow_insert(const PdaOpenViewsView* v);
const char* pda_plan_reason(int code);

/* ---- foreground/input policy ---- */
#define PDA_INPUT_IDLE_DEFER_MS 299u
#define PDA_FOREGROUND_OTHER 0
#define PDA_FOREGROUND_OWN 1
#define PDA_FOREGROUND_UNKNOWN (-1)
enum {
    PDA_INPUT_ALLOW = 0,
    PDA_INPUT_DEFER_FOREGROUND_UNKNOWN = 1,
    PDA_INPUT_DEFER_RECENT = 2
};
int pda_input_policy(int foreground, unsigned idle_ms);
const char* pda_input_reason(int code);

/* ---- idle scan / worker pacing / real-open auto-skip policy ---- */
#define PDA_WORKER_SLEEP_PREPARE_MS 5u
#define PDA_WORKER_SLEEP_PREPARE_IDLE_MS 25u
#define PDA_WORKER_SLEEP_DIAG_MS 20u
#define PDA_WORKER_SLEEP_ACTIVE_MS 20u
#define PDA_WORKER_SLEEP_IDLE_MS 50u
/* Sleep after a worker loop iteration: prepare scan (5 ms), failed scan start
   (25 ms), slow diagnostics monitor after context settle (20 ms), active
   shadow state without scan (20 ms), idle/conflict settled (50 ms). */
unsigned pda_worker_sleep_ms(int scan_active, int scan_settled, int shadow_state);
/* A scan pass may tolerate append-only GUObjectArray growth (same chunks,
   current num >= start num); chunk relocation or object count decrease still
   invalidates the pass (fail-closed restart). */
int pda_scan_registry_compatible(unsigned start_num, pda_u64 start_chunks,
                                 unsigned cur_num, pda_u64 cur_chunks);
/* Auto-shadow attempt must skip/cancel when a real PDA view already exists
   (existing_pda_seen from context discovery) or when job_start observes it
   (PDA_PLAN_REAL_PDA_OPEN); manual commands do not use this skip. */
int pda_auto_skip_for_real_open(int existing_pda_seen, int plan_code);

/* ---- restore preconditions ---- */
typedef struct {
    int header_ok;
    pda_u64 data_ptr;
    unsigned count;
    unsigned capacity;
    int entries_readable;
    pda_u64 first;
    pda_u64 second;
    unsigned saved_capacity;
    pda_u64 saved_data;
    pda_u64 saved_hud;
    pda_u64 saved_spare;
    pda_u64 target;
} PdaRestoreView;

enum {
    PDA_RESTORE_OK = 0,
    PDA_RESTORE_CONFLICT_ARRAY = 1,
    PDA_RESTORE_CONFLICT_COUNT = 2,
    PDA_RESTORE_CONFLICT_SLOT = 3
};
int pda_plan_restore(const PdaRestoreView* v);
const char* pda_restore_reason(int code);

/* ---- manual shadow test / abort commands ---- */
#define PDA_SH_IDLE 0
#define PDA_SH_PREWARM 1
#define PDA_SH_WAIT_START 2
#define PDA_SH_ACTIVE 3
#define PDA_SH_CONFLICT 4

typedef struct {
    int state;             /* PDA_SH_* */
    int config_valid;      /* config loaded and accepted (invalid config fails closed) */
    int live_ready;        /* stable live context (controlling pawn/manager) known */
    int controller_used;   /* one attempt consumed for this controller */
    int reflection_ready;  /* validated reflection preload path available */
} PdaCommandContext;

enum {
    PDA_CMD_ACTION_REFUSE = 0,
    PDA_CMD_ACTION_QUEUE = 1,
    PDA_CMD_ACTION_ABORT_PREWINDOW = 2,
    PDA_CMD_ACTION_ABORT_ACTIVE = 3,
    PDA_CMD_ACTION_ABORT_IDLE = 4
};

enum {
    PDA_CMD_OK = 0,
    PDA_CMD_REFUSE_BUSY = 1,
    PDA_CMD_REFUSE_CONFLICT = 2,
    PDA_CMD_REFUSE_NOT_READY = 3,
    PDA_CMD_REFUSE_REFLECTION = 4,
    PDA_CMD_REFUSE_CONTROLLER_USED = 5,
    PDA_CMD_REFUSE_BAD_SECONDS = 6,
    PDA_CMD_REFUSE_INVALID_STATE = 7,
    PDA_CMD_REFUSE_CONFIG_INVALID = 8
};

int pda_plan_command_test(const PdaCommandContext* ctx, unsigned seconds, int* reason_out);
int pda_plan_command_abort(const PdaCommandContext* ctx, int* reason_out);
const char* pda_command_reason(int code);

/* ---- dynamic PE pattern helpers ---- */
typedef struct {
    unsigned char bytes[PDA_MAX_PATTERN];
    unsigned char mask[PDA_MAX_PATTERN];
    unsigned len;
    unsigned anchor; /* first fixed byte index */
} PdaPattern;

int pda_pattern_compile(PdaPattern* out, const char* spec);
int pda_pattern_match_at(const PdaPattern* p, const unsigned char* window);
unsigned pda_pattern_find(const PdaPattern* p, const unsigned char* buf, unsigned buflen,
                          unsigned* positions, unsigned max_positions);
/* Resolves a 32-bit signed displacement at insn+disp_off relative to end of instruction. */
unsigned pda_resolve_rel32(unsigned insn_rva, const unsigned char* insn, unsigned disp_off,
                           unsigned insn_len);

#endif
