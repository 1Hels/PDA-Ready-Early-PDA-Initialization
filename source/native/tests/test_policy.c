/* Host tests for portable PDA policy/pattern code (no Windows APIs). */
#include "../pda_policy.h"
#include <stdio.h>
#include <string.h>

static int failures = 0;
static int checks = 0;
#define CHECK(c) do { checks++; if (!(c)) { failures++; printf("FAIL %s:%d: %s\n", __FILE__, __LINE__, #c); } } while (0)

static void test_config(void) {
    PdaConfig c;
    const char* shipped =
        "# PDA Shadow Open 1.2\r\n"
        "AutoShadow=1\r\n"
        "ShadowSeconds=5\r\n"
        "# diagnostics\r\n"
        "Diagnostics=1\r\n";
    CHECK(pda_parse_config(shipped, (unsigned)strlen(shipped), &c) == 1);
    CHECK(c.valid && c.auto_shadow == 1 && c.shadow_seconds == 5 && c.diagnostics == 1);
    CHECK(pda_parse_config("AutoShadow=0\nShadowSeconds=3\nDiagnostics=0\n", (unsigned)strlen("AutoShadow=0\nShadowSeconds=3\nDiagnostics=0\n"), &c) == 1);
    CHECK(!c.auto_shadow && c.shadow_seconds == 3 && !c.diagnostics);
    /* missing keys keep safe defaults: auto off, 3s, diagnostics off */
    CHECK(pda_parse_config("# only comment\n", (unsigned)strlen("# only comment\n"), &c) == 1);
    CHECK(!c.auto_shadow && c.shadow_seconds == 3 && !c.diagnostics);
    /* invalid values/keys/duplicates disable auto and mark invalid */
    CHECK(pda_parse_config("AutoShadow=2\n", (unsigned)strlen("AutoShadow=2\n"), &c) == 0 && !c.valid && !c.auto_shadow);
    CHECK(pda_parse_config("AutoShadow=1\nBogus=1\n", (unsigned)strlen("AutoShadow=1\nBogus=1\n"), &c) == 0 && !c.auto_shadow);
    CHECK(pda_parse_config("AutoShadow=1\nAutoShadow=0\n", (unsigned)strlen("AutoShadow=1\nAutoShadow=0\n"), &c) == 0 && !c.auto_shadow);
    CHECK(pda_parse_config("ShadowSeconds=4\n", (unsigned)strlen("ShadowSeconds=4\n"), &c) == 0 && !c.valid);
    CHECK(pda_parse_config("Diagnostics=1\nAutoShadow=1x\n", (unsigned)strlen("Diagnostics=1\nAutoShadow=1x\n"), &c) == 0 && !c.valid);
    /* content is data only; super-long input rejected */
    CHECK(pda_parse_config("AutoShadow=1 # not allowed\n", (unsigned)strlen("AutoShadow=1 # not allowed\n"), &c) == 0 && !c.auto_shadow);
}

static PdaOpenViewsView good_view(void) {
    PdaOpenViewsView v;
    memset(&v, 0, sizeof(v));
    v.header_ok = 1; v.data_ptr_ok = 1; v.entries_readable = 1;
    v.count = 1; v.capacity = 4; v.data_ptr = 0x100000;
    v.first_binding_valid = 1; v.first_view_id = PDA_VIEW_ID_HUD;
    v.spare_readable = 1; v.spare_old = 0;
    v.target_valid = 1; v.target_obj = 0x200000;
    return v;
}

static void test_shadow_plan(void) {
    PdaOpenViewsView v = good_view();
    CHECK(pda_plan_shadow_insert(&v) == PDA_PLAN_OK);
    CHECK(strcmp(pda_plan_reason(PDA_PLAN_OK), "ok") == 0);

    v = good_view(); v.count = 0; v.capacity = 4; v.first_binding_valid = 0;
    CHECK(pda_plan_shadow_insert(&v) == PDA_PLAN_HUD_NOT_READY);
    v = good_view(); v.count = 0; v.capacity = 0; v.data_ptr = 0; v.first_binding_valid = 0;
    CHECK(pda_plan_shadow_insert(&v) == PDA_PLAN_HUD_NOT_READY);

    v = good_view(); v.real_pda_present = 1;
    CHECK(pda_plan_shadow_insert(&v) == PDA_PLAN_REAL_PDA_OPEN);

    v = good_view(); v.target_present = 1;
    CHECK(pda_plan_shadow_insert(&v) == PDA_PLAN_REAL_PDA_OPEN);

    v = good_view(); v.count = 2;
    CHECK(pda_plan_shadow_insert(&v) == PDA_PLAN_OTHER_VIEW);

    v = good_view(); v.first_view_id = 0x12;
    CHECK(pda_plan_shadow_insert(&v) == PDA_PLAN_OTHER_VIEW);

    v = good_view(); v.first_binding_valid = 0;
    CHECK(pda_plan_shadow_insert(&v) == PDA_PLAN_OTHER_VIEW);

    v = good_view(); v.capacity = 1;
    CHECK(pda_plan_shadow_insert(&v) == PDA_PLAN_NO_SPARE_CAPACITY);

    v = good_view(); v.spare_readable = 0;
    CHECK(pda_plan_shadow_insert(&v) == PDA_PLAN_UNREADABLE_SPARE);

    v = good_view(); v.target_valid = 0; v.target_obj = 0;
    CHECK(pda_plan_shadow_insert(&v) == PDA_PLAN_TARGET_INVALID);

    v = good_view(); v.header_ok = 0;
    CHECK(pda_plan_shadow_insert(&v) == PDA_PLAN_INVALID_ARRAY);
    v = good_view(); v.data_ptr_ok = 0;
    CHECK(pda_plan_shadow_insert(&v) == PDA_PLAN_INVALID_ARRAY);
    v = good_view(); v.entries_readable = 0;
    CHECK(pda_plan_shadow_insert(&v) == PDA_PLAN_INVALID_ARRAY);
}

static void test_input_policy(void) {
    CHECK(pda_input_policy(PDA_FOREGROUND_UNKNOWN, 5000) == PDA_INPUT_DEFER_FOREGROUND_UNKNOWN);
    CHECK(pda_input_policy(PDA_FOREGROUND_OWN, 0) == PDA_INPUT_DEFER_RECENT);
    CHECK(pda_input_policy(PDA_FOREGROUND_OWN, 299) == PDA_INPUT_DEFER_RECENT);
    CHECK(pda_input_policy(PDA_FOREGROUND_OWN, 300) == PDA_INPUT_ALLOW);
    CHECK(pda_input_policy(PDA_FOREGROUND_OTHER, 0) == PDA_INPUT_ALLOW);
}

static void test_worker_pacing(void) {
    CHECK(pda_worker_sleep_ms(1, 0, PDA_SH_IDLE) == PDA_WORKER_SLEEP_PREPARE_MS);
    CHECK(pda_worker_sleep_ms(0, 0, PDA_SH_IDLE) == PDA_WORKER_SLEEP_PREPARE_IDLE_MS);
    CHECK(pda_worker_sleep_ms(1, 1, PDA_SH_IDLE) == PDA_WORKER_SLEEP_DIAG_MS);
    CHECK(pda_worker_sleep_ms(0, 1, PDA_SH_PREWARM) == PDA_WORKER_SLEEP_ACTIVE_MS);
    CHECK(pda_worker_sleep_ms(0, 1, PDA_SH_ACTIVE) == PDA_WORKER_SLEEP_ACTIVE_MS);
    CHECK(pda_worker_sleep_ms(0, 1, PDA_SH_IDLE) == PDA_WORKER_SLEEP_IDLE_MS);
    CHECK(pda_worker_sleep_ms(0, 1, PDA_SH_CONFLICT) == PDA_WORKER_SLEEP_IDLE_MS);
    CHECK(pda_auto_skip_for_real_open(1, PDA_PLAN_OK) == 1);
    CHECK(pda_auto_skip_for_real_open(0, PDA_PLAN_REAL_PDA_OPEN) == 1);
    CHECK(pda_auto_skip_for_real_open(0, PDA_PLAN_OK) == 0);
    CHECK(pda_auto_skip_for_real_open(0, PDA_PLAN_HUD_NOT_READY) == 0);
    CHECK(pda_auto_skip_for_real_open(0, PDA_PLAN_OTHER_VIEW) == 0);
    CHECK(pda_scan_registry_compatible(100u, 0x1000ULL, 100u, 0x1000ULL) == 1);
    CHECK(pda_scan_registry_compatible(100u, 0x1000ULL, 121u, 0x1000ULL) == 1);
    CHECK(pda_scan_registry_compatible(100u, 0x1000ULL, 99u, 0x1000ULL) == 0);
    CHECK(pda_scan_registry_compatible(100u, 0x1000ULL, 121u, 0x2000ULL) == 0);
    CHECK(pda_scan_registry_compatible(100u, 0x1000ULL, 100u, 0x2000ULL) == 0);
    CHECK(pda_scan_registry_compatible(0u, 0x1000ULL, 10u, 0x1000ULL) == 0);
    CHECK(pda_scan_registry_compatible(100u, 0ULL, 100u, 0x1000ULL) == 0);
}

static void test_restore_plan(void) {
    PdaRestoreView r;
    memset(&r, 0, sizeof(r));
    r.header_ok = 1; r.data_ptr = 0x100000; r.count = 2; r.capacity = 4;
    r.entries_readable = 1; r.first = 0x111100; r.second = 0x222200;
    r.saved_capacity = 4; r.saved_data = 0x100000; r.saved_hud = 0x111100;
    r.saved_spare = 0; r.target = 0x222200;
    CHECK(pda_plan_restore(&r) == PDA_RESTORE_OK);
    r.count = 1;
    CHECK(pda_plan_restore(&r) == PDA_RESTORE_CONFLICT_COUNT);
    r.count = 2; r.second = 0x333300;
    CHECK(pda_plan_restore(&r) == PDA_RESTORE_CONFLICT_SLOT);
    r.second = 0x222200; r.data_ptr = 0x100008;
    CHECK(pda_plan_restore(&r) == PDA_RESTORE_CONFLICT_ARRAY);
    r.data_ptr = 0x100000; r.capacity = 8;
    CHECK(pda_plan_restore(&r) == PDA_RESTORE_CONFLICT_ARRAY);
    r.capacity = 4; r.entries_readable = 0;
    CHECK(pda_plan_restore(&r) == PDA_RESTORE_CONFLICT_ARRAY);
}

static void test_patterns(void) {
    PdaPattern p;
    unsigned pos[4];
    unsigned char buf[32];
    CHECK(pda_pattern_compile(&p, "56 57 53 48 83 EC 40 ?? ?? 89 D3") == 1);
    CHECK(p.len == 11 && p.anchor == 0);
    memset(buf, 0x90, sizeof(buf));
    buf[5] = 0x56; buf[6] = 0x57; buf[7] = 0x53; buf[8] = 0x48; buf[9] = 0x83; buf[10] = 0xEC; buf[11] = 0x40;
    buf[12] = 0xAA; buf[13] = 0xBB; buf[14] = 0x89; buf[15] = 0xD3;
    CHECK(pda_pattern_find(&p, buf, sizeof(buf), pos, 4) == 1 && pos[0] == 5);
    buf[15] = 0xD2;
    CHECK(pda_pattern_find(&p, buf, sizeof(buf), pos, 4) == 0);
    CHECK(pda_pattern_compile(&p, "?? ?? 48") == 1 && p.anchor == 2);
    CHECK(pda_pattern_compile(&p, "ZZ") == 0);
    CHECK(pda_pattern_compile(&p, "") == 0);
    CHECK(pda_pattern_compile(&p, "48 8B 05 ?? ?? ?? ??") == 1);
    {
        unsigned char insn[7] = {0x48, 0x8B, 0x05, 0x2D, 0x7F, 0xD3, 0x06};
        /* 0x316BB8C + 7 + 0x06D37F2D = 0x3843AC0? check relative arithmetic */
        unsigned target = pda_resolve_rel32(0x316BB8C, insn, 3, 7);
        CHECK(target == (unsigned)(0x316BB8C + 7 + 0x06D37F2D));
    }
}

static void test_commands(void) {
    PdaCommandContext c;
    int r = -1;
    memset(&c, 0, sizeof(c));
    c.state = PDA_SH_IDLE; c.config_valid = 1; c.live_ready = 1;
    c.reflection_ready = 1; c.controller_used = 0;
    CHECK(pda_plan_command_test(&c, 3, &r) == PDA_CMD_ACTION_QUEUE && r == PDA_CMD_OK);
    CHECK(pda_plan_command_test(&c, 5, &r) == PDA_CMD_ACTION_QUEUE && r == PDA_CMD_OK);
    CHECK(strcmp(pda_command_reason(r), "ok") == 0);
    CHECK(pda_plan_command_test(&c, 4, &r) == PDA_CMD_ACTION_REFUSE && r == PDA_CMD_REFUSE_BAD_SECONDS);
    CHECK(strcmp(pda_command_reason(r), "bad_seconds") == 0);
    c.config_valid = 0;
    CHECK(pda_plan_command_test(&c, 3, &r) == PDA_CMD_ACTION_REFUSE && r == PDA_CMD_REFUSE_CONFIG_INVALID);
    c.config_valid = 1;
    c.live_ready = 0;
    CHECK(pda_plan_command_test(&c, 3, &r) == PDA_CMD_ACTION_REFUSE && r == PDA_CMD_REFUSE_NOT_READY);
    CHECK(strcmp(pda_command_reason(r), "not_ready") == 0);
    c.live_ready = 1; c.reflection_ready = 0;
    CHECK(pda_plan_command_test(&c, 3, &r) == PDA_CMD_ACTION_REFUSE && r == PDA_CMD_REFUSE_REFLECTION);
    CHECK(strcmp(pda_command_reason(r), "reflection_unavailable") == 0);
    c.reflection_ready = 1; c.controller_used = 1;
    CHECK(pda_plan_command_test(&c, 3, &r) == PDA_CMD_ACTION_REFUSE && r == PDA_CMD_REFUSE_CONTROLLER_USED);
    CHECK(strcmp(pda_command_reason(r), "controller_used") == 0);
    c.controller_used = 0; c.state = PDA_SH_PREWARM;
    CHECK(pda_plan_command_test(&c, 3, &r) == PDA_CMD_ACTION_REFUSE && r == PDA_CMD_REFUSE_BUSY);
    c.state = PDA_SH_WAIT_START;
    CHECK(pda_plan_command_test(&c, 5, &r) == PDA_CMD_ACTION_REFUSE && r == PDA_CMD_REFUSE_BUSY);
    c.state = PDA_SH_ACTIVE;
    CHECK(pda_plan_command_test(&c, 3, &r) == PDA_CMD_ACTION_REFUSE && r == PDA_CMD_REFUSE_BUSY);
    c.state = PDA_SH_CONFLICT;
    CHECK(pda_plan_command_test(&c, 3, &r) == PDA_CMD_ACTION_REFUSE && r == PDA_CMD_REFUSE_CONFLICT);
    CHECK(strcmp(pda_command_reason(r), "conflict_disabled") == 0);
    c.state = PDA_SH_IDLE;
    CHECK(pda_plan_command_abort(&c, &r) == PDA_CMD_ACTION_ABORT_IDLE && r == PDA_CMD_OK);
    c.state = PDA_SH_PREWARM;
    CHECK(pda_plan_command_abort(&c, &r) == PDA_CMD_ACTION_ABORT_PREWINDOW && r == PDA_CMD_OK);
    c.state = PDA_SH_WAIT_START;
    CHECK(pda_plan_command_abort(&c, &r) == PDA_CMD_ACTION_ABORT_PREWINDOW && r == PDA_CMD_OK);
    c.state = PDA_SH_ACTIVE;
    CHECK(pda_plan_command_abort(&c, &r) == PDA_CMD_ACTION_ABORT_ACTIVE && r == PDA_CMD_OK);
    c.state = PDA_SH_CONFLICT;
    CHECK(pda_plan_command_abort(&c, &r) == PDA_CMD_ACTION_REFUSE && r == PDA_CMD_REFUSE_CONFLICT);
    c.state = 77;
    CHECK(pda_plan_command_abort(&c, &r) == PDA_CMD_ACTION_REFUSE && r == PDA_CMD_REFUSE_INVALID_STATE);
    CHECK(strcmp(pda_command_reason(r), "invalid_state") == 0);
    CHECK(pda_plan_command_test(NULL, 3, &r) == PDA_CMD_ACTION_REFUSE);
    CHECK(pda_plan_command_abort(NULL, &r) == PDA_CMD_ACTION_REFUSE);
}

static void test_scheduler_helpers(void) {
    CHECK(pda_path_join_fits(970u, 53u, 1024u) == 1);
    CHECK(pda_path_join_fits(971u, 53u, 1024u) == 0);
    CHECK(pda_path_join_fits(0u, 0u, 1u) == 1);
    CHECK(pda_path_join_fits(0u, 0u, 0u) == 0);
    CHECK(pda_path_join_fits(1024u, 0u, 1024u) == 0);
    CHECK(pda_active_sched_should_abort(100000ULL, 90000ULL, 2u) == 0);
    CHECK(pda_active_sched_should_abort(104999ULL, 90000ULL, 3u) == 0);
    CHECK(pda_active_sched_should_abort(105000ULL, 90000ULL, 3u) == 1);
    CHECK(pda_active_sched_should_abort(100000ULL, 100001ULL, 5u) == 0);
    CHECK(pda_active_sched_should_abort(200000ULL, 100000ULL, 0u) == 0);
    CHECK(pda_schedule_timeout_can_clear(3, 0, 0) == 1);
    CHECK(pda_schedule_timeout_can_clear(1, 1, 1) == 1);
    CHECK(pda_schedule_timeout_can_clear(1, 1, 0) == 0);
    CHECK(pda_schedule_timeout_can_clear(1, 0, 0) == 0);
    CHECK(pda_schedule_timeout_can_clear(2, 1, 0) == 0);
    CHECK(pda_schedule_timeout_can_clear(2, 1, 1) == 0);
}

int main(void) {
    test_config();
    test_shadow_plan();
    test_input_policy();
    test_worker_pacing();
    test_restore_plan();
    test_commands();
    test_patterns();
    test_scheduler_helpers();
    printf("HOST POLICY TESTS: %d checks, %d failures\n", checks, failures);
    return failures ? 1 : 0;
}
