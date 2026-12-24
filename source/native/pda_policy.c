/* PDA Ready 1.2 unified native core: portable policy/pattern implementation. */
#include "pda_policy.h"

static int pda_is_space(char c) { return c == ' ' || c == '\t'; }
static int pda_is_digit(char c) { return c >= '0' && c <= '9'; }

int pda_path_join_fits(unsigned dir_len, unsigned tail_len, unsigned cap) {
    if (cap == 0) return 0;
    if (dir_len >= cap || tail_len >= cap) return 0;
    return (dir_len + tail_len) < cap;
}

int pda_active_sched_should_abort(pda_u64 now_ms, pda_u64 first_fail_ms, unsigned failures) {
    if (failures < 3u) return 0;
    if (now_ms < first_fail_ms) return 0;
    return (now_ms - first_fail_ms) >= (pda_u64)PDA_ACTIVE_SCHED_GIVEUP_MS;
}

int pda_schedule_timeout_can_clear(int state, int cancel_attempted, int cancel_ok) {
    if (state == 3) return 1;
    if (state == 1 && cancel_attempted && cancel_ok) return 1;
    return 0;
}

void pda_config_defaults(PdaConfig* out) {
    if (!out) return;
    out->auto_shadow = 0;
    out->shadow_seconds = 3;
    out->diagnostics = 0;
    out->valid = 1;
    out->present = 0;
}

int pda_config_equal(const PdaConfig* a, const PdaConfig* b) {
    if (!a || !b) return 0;
    return a->auto_shadow == b->auto_shadow &&
           a->shadow_seconds == b->shadow_seconds &&
           a->diagnostics == b->diagnostics &&
           a->valid == b->valid && a->present == b->present;
}

int pda_parse_config(const char* text, unsigned len, PdaConfig* out) {
    int invalid = 0;
    int seen_auto = 0, seen_seconds = 0, seen_diag = 0;
    int auto_shadow = 0, diagnostics = 0;
    unsigned shadow_seconds = 3;
    unsigned pos = 0;
    if (!out) return 0;
    pda_config_defaults(out);
    out->present = 1;
    if (!text || len > 4096u) {
        out->valid = 0;
        return 0;
    }
    while (pos < len) {
        unsigned start = pos, end;
        char key[24];
        unsigned klen = 0, vlen = 0;
        const char* v = 0;
        while (pos < len && text[pos] != '\n' && text[pos] != '\r') pos++;
        end = pos;
        while (pos < len && (text[pos] == '\n' || text[pos] == '\r')) pos++;
        while (start < end && pda_is_space(text[start])) start++;
        while (end > start && pda_is_space(text[end - 1])) end--;
        if (start == end) continue;
        if (text[start] == '#') continue;
        {
            unsigned i = start;
            while (i < end && text[i] != '=' && !pda_is_space(text[i])) {
                if (klen + 1 >= sizeof(key)) { invalid = 1; break; }
                key[klen++] = text[i++];
            }
            key[klen] = 0;
            while (i < end && pda_is_space(text[i])) i++;
            if (i >= end || text[i] != '=') { invalid = 1; continue; }
            i++;
            while (i < end && pda_is_space(text[i])) i++;
            v = text + i;
            vlen = end - i;
            while (vlen > 0 && pda_is_space(v[vlen - 1])) vlen--;
        }
        if (invalid) continue;
        /* value must be decimal digits only, non-empty, no extra tokens */
        {
            unsigned i;
            if (vlen == 0 || vlen > 4) { invalid = 1; continue; }
            for (i = 0; i < vlen; i++) if (!pda_is_digit(v[i])) { invalid = 1; break; }
            if (invalid) continue;
        }
        if (klen == 10 && key[0] == 'A' && key[1] == 'u' && key[2] == 't' && key[3] == 'o' &&
            key[4] == 'S' && key[5] == 'h' && key[6] == 'a' && key[7] == 'd' && key[8] == 'o' &&
            key[9] == 'w') {
            if (seen_auto || !(vlen == 1 && (v[0] == '0' || v[0] == '1'))) { invalid = 1; continue; }
            seen_auto = 1; auto_shadow = (v[0] == '1'); continue;
        }
        if (klen == 13 && key[0] == 'S' && key[1] == 'h' && key[2] == 'a' && key[3] == 'd' &&
            key[4] == 'o' && key[5] == 'w' && key[6] == 'S' && key[7] == 'e' && key[8] == 'c' &&
            key[9] == 'o' && key[10] == 'n' && key[11] == 'd' && key[12] == 's') {
            if (seen_seconds || !(vlen == 1 && (v[0] == '3' || v[0] == '5'))) { invalid = 1; continue; }
            seen_seconds = 1; shadow_seconds = (unsigned)(v[0] - '0'); continue;
        }
        if (klen == 11 && key[0] == 'D' && key[1] == 'i' && key[2] == 'a' && key[3] == 'g' &&
            key[4] == 'n' && key[5] == 'o' && key[6] == 's' && key[7] == 't' && key[8] == 'i' &&
            key[9] == 'c' && key[10] == 's') {
            if (seen_diag || !(vlen == 1 && (v[0] == '0' || v[0] == '1'))) { invalid = 1; continue; }
            seen_diag = 1; diagnostics = (v[0] == '1'); continue;
        }
        invalid = 1;
    }
    if (invalid) {
        out->auto_shadow = 0;
        out->shadow_seconds = 3;
        out->diagnostics = 0;
        out->valid = 0;
        return 0;
    }
    out->auto_shadow = auto_shadow;
    out->shadow_seconds = shadow_seconds;
    out->diagnostics = diagnostics;
    out->valid = 1;
    return 1;
}

int pda_plan_shadow_insert(const PdaOpenViewsView* v) {
    if (!v) return PDA_PLAN_INVALID_ARRAY;
    if (!v->header_ok || !v->data_ptr_ok || !v->entries_readable) return PDA_PLAN_INVALID_ARRAY;
    if (v->count == 0) return PDA_PLAN_HUD_NOT_READY;
    if (v->real_pda_present || v->target_present) return PDA_PLAN_REAL_PDA_OPEN;
    if (v->count != 1 || !v->first_binding_valid || v->first_view_id != PDA_VIEW_ID_HUD)
        return PDA_PLAN_OTHER_VIEW;
    if (v->capacity <= 1) return PDA_PLAN_NO_SPARE_CAPACITY;
    if (!v->spare_readable) return PDA_PLAN_UNREADABLE_SPARE;
    if (!v->target_valid || !v->target_obj) return PDA_PLAN_TARGET_INVALID;
    return PDA_PLAN_OK;
}

const char* pda_plan_reason(int code) {
    switch (code) {
        case PDA_PLAN_OK: return "ok";
        case PDA_PLAN_INVALID_ARRAY: return "invalid_open_array";
        case PDA_PLAN_HUD_NOT_READY: return "hud_not_ready";
        case PDA_PLAN_REAL_PDA_OPEN: return "real_pda_open";
        case PDA_PLAN_OTHER_VIEW: return "other_view";
        case PDA_PLAN_NO_SPARE_CAPACITY: return "no_spare_capacity";
        case PDA_PLAN_UNREADABLE_SPARE: return "unreadable_spare_slot";
        case PDA_PLAN_TARGET_INVALID: return "target_invalid";
        default: return "unknown";
    }
}

int pda_input_policy(int foreground, unsigned idle_ms) {
    if (foreground < 0) return PDA_INPUT_DEFER_FOREGROUND_UNKNOWN;
    if (foreground == PDA_FOREGROUND_OWN && idle_ms <= PDA_INPUT_IDLE_DEFER_MS)
        return PDA_INPUT_DEFER_RECENT;
    return PDA_INPUT_ALLOW;
}

const char* pda_input_reason(int code) {
    switch (code) {
        case PDA_INPUT_ALLOW: return "ok";
        case PDA_INPUT_DEFER_FOREGROUND_UNKNOWN: return "foreground_unknown";
        case PDA_INPUT_DEFER_RECENT: return "recent_or_invalid_input_stamp";
        default: return "unknown";
    }
}

unsigned pda_worker_sleep_ms(int scan_active, int scan_settled, int shadow_state) {
    if (!scan_settled) return scan_active ? PDA_WORKER_SLEEP_PREPARE_MS : PDA_WORKER_SLEEP_PREPARE_IDLE_MS;
    if (scan_active) return PDA_WORKER_SLEEP_DIAG_MS;
    if (shadow_state != PDA_SH_IDLE && shadow_state != PDA_SH_CONFLICT)
        return PDA_WORKER_SLEEP_ACTIVE_MS;
    return PDA_WORKER_SLEEP_IDLE_MS;
}

int pda_scan_registry_compatible(unsigned start_num, pda_u64 start_chunks,
                                 unsigned cur_num, pda_u64 cur_chunks) {
    if (!start_chunks || !cur_chunks) return 0;
    if (cur_chunks != start_chunks) return 0;
    if (start_num == 0 || cur_num < start_num) return 0;
    return 1;
}

int pda_auto_skip_for_real_open(int existing_pda_seen, int plan_code) {
    if (existing_pda_seen) return 1;
    return plan_code == PDA_PLAN_REAL_PDA_OPEN ? 1 : 0;
}

int pda_plan_restore(const PdaRestoreView* v) {
    if (!v) return PDA_RESTORE_CONFLICT_ARRAY;
    if (!v->header_ok || !v->entries_readable || v->data_ptr != v->saved_data ||
        v->capacity != v->saved_capacity)
        return PDA_RESTORE_CONFLICT_ARRAY;
    if (v->count != 2) return PDA_RESTORE_CONFLICT_COUNT;
    if (v->first != v->saved_hud || v->second != v->target) return PDA_RESTORE_CONFLICT_SLOT;
    return PDA_RESTORE_OK;
}

const char* pda_restore_reason(int code) {
    switch (code) {
        case PDA_RESTORE_OK: return "ok";
        case PDA_RESTORE_CONFLICT_ARRAY: return "array";
        case PDA_RESTORE_CONFLICT_COUNT: return "count";
        case PDA_RESTORE_CONFLICT_SLOT: return "slot";
        default: return "unknown";
    }
}

int pda_plan_command_test(const PdaCommandContext* ctx, unsigned seconds, int* reason_out) {
    if (!ctx) { if (reason_out) *reason_out = PDA_CMD_REFUSE_NOT_READY; return PDA_CMD_ACTION_REFUSE; }
    if (seconds != 3u && seconds != 5u) {
        if (reason_out) *reason_out = PDA_CMD_REFUSE_BAD_SECONDS;
        return PDA_CMD_ACTION_REFUSE;
    }
    if (ctx->state == PDA_SH_CONFLICT) {
        if (reason_out) *reason_out = PDA_CMD_REFUSE_CONFLICT;
        return PDA_CMD_ACTION_REFUSE;
    }
    if (ctx->state != PDA_SH_IDLE) {
        if (reason_out) *reason_out = PDA_CMD_REFUSE_BUSY;
        return PDA_CMD_ACTION_REFUSE;
    }
    if (!ctx->config_valid) {
        if (reason_out) *reason_out = PDA_CMD_REFUSE_CONFIG_INVALID;
        return PDA_CMD_ACTION_REFUSE;
    }
    if (!ctx->live_ready) {
        if (reason_out) *reason_out = PDA_CMD_REFUSE_NOT_READY;
        return PDA_CMD_ACTION_REFUSE;
    }
    if (!ctx->reflection_ready) {
        if (reason_out) *reason_out = PDA_CMD_REFUSE_REFLECTION;
        return PDA_CMD_ACTION_REFUSE;
    }
    if (ctx->controller_used) {
        if (reason_out) *reason_out = PDA_CMD_REFUSE_CONTROLLER_USED;
        return PDA_CMD_ACTION_REFUSE;
    }
    if (reason_out) *reason_out = PDA_CMD_OK;
    return PDA_CMD_ACTION_QUEUE;
}

int pda_plan_command_abort(const PdaCommandContext* ctx, int* reason_out) {
    if (!ctx) { if (reason_out) *reason_out = PDA_CMD_REFUSE_INVALID_STATE; return PDA_CMD_ACTION_REFUSE; }
    if (ctx->state == PDA_SH_CONFLICT) {
        if (reason_out) *reason_out = PDA_CMD_REFUSE_CONFLICT;
        return PDA_CMD_ACTION_REFUSE;
    }
    if (ctx->state == PDA_SH_ACTIVE) {
        if (reason_out) *reason_out = PDA_CMD_OK;
        return PDA_CMD_ACTION_ABORT_ACTIVE;
    }
    if (ctx->state == PDA_SH_PREWARM || ctx->state == PDA_SH_WAIT_START) {
        if (reason_out) *reason_out = PDA_CMD_OK;
        return PDA_CMD_ACTION_ABORT_PREWINDOW;
    }
    if (ctx->state == PDA_SH_IDLE) {
        if (reason_out) *reason_out = PDA_CMD_OK;
        return PDA_CMD_ACTION_ABORT_IDLE;
    }
    if (reason_out) *reason_out = PDA_CMD_REFUSE_INVALID_STATE;
    return PDA_CMD_ACTION_REFUSE;
}

const char* pda_command_reason(int code) {
    switch (code) {
        case PDA_CMD_OK: return "ok";
        case PDA_CMD_REFUSE_BUSY: return "busy";
        case PDA_CMD_REFUSE_CONFLICT: return "conflict_disabled";
        case PDA_CMD_REFUSE_NOT_READY: return "not_ready";
        case PDA_CMD_REFUSE_REFLECTION: return "reflection_unavailable";
        case PDA_CMD_REFUSE_CONTROLLER_USED: return "controller_used";
        case PDA_CMD_REFUSE_BAD_SECONDS: return "bad_seconds";
        case PDA_CMD_REFUSE_INVALID_STATE: return "invalid_state";
        case PDA_CMD_REFUSE_CONFIG_INVALID: return "config_invalid";
        default: return "unknown";
    }
}

static int pda_hex_val(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}

int pda_pattern_compile(PdaPattern* out, const char* spec) {
    unsigned n = 0, anchor = 0xFFFFFFFFu;
    const char* s = spec;
    if (!out || !spec) return 0;
    while (*s) {
        int hi, lo;
        while (*s == ' ') s++;
        if (!*s) break;
        if (n >= PDA_MAX_PATTERN) return 0;
        if (s[0] == '?' && s[1] == '?') {
            out->bytes[n] = 0; out->mask[n] = 0; s += 2;
        } else {
            hi = pda_hex_val(s[0]); lo = pda_hex_val(s[1]);
            if (hi < 0 || lo < 0) return 0;
            out->bytes[n] = (unsigned char)((hi << 4) | lo);
            out->mask[n] = 1;
            if (anchor == 0xFFFFFFFFu) anchor = n;
            s += 2;
        }
        n++;
        if (*s && *s != ' ') return 0;
    }
    if (n == 0 || anchor == 0xFFFFFFFFu) return 0;
    out->len = n;
    out->anchor = anchor;
    return 1;
}

int pda_pattern_match_at(const PdaPattern* p, const unsigned char* window) {
    unsigned i;
    if (!p || !window || !p->len) return 0;
    if (window[p->anchor] != p->bytes[p->anchor]) return 0;
    for (i = p->anchor; i < p->len; i++)
        if (p->mask[i] && window[i] != p->bytes[i]) return 0;
    return 1;
}

unsigned pda_pattern_find(const PdaPattern* p, const unsigned char* buf, unsigned buflen,
                          unsigned* positions, unsigned max_positions) {
    unsigned i, found = 0;
    if (!p || !buf || !p->len || p->len > buflen) return 0;
    for (i = 0; i + p->len <= buflen; i++) {
        if (buf[i + p->anchor] != p->bytes[p->anchor]) continue;
        if (pda_pattern_match_at(p, buf + i)) {
            if (positions && found < max_positions) positions[found] = i;
            found++;
        }
    }
    return found;
}

unsigned pda_resolve_rel32(unsigned insn_rva, const unsigned char* insn, unsigned disp_off,
                           unsigned insn_len) {
    unsigned raw;
    if (!insn || disp_off + 4 > insn_len) return 0;
    raw = (unsigned)insn[disp_off] | ((unsigned)insn[disp_off + 1] << 8) |
          ((unsigned)insn[disp_off + 2] << 16) | ((unsigned)insn[disp_off + 3] << 24);
    return (unsigned)(insn_rva + insn_len + (unsigned)(int)raw);
}
