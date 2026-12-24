# Итерация 25 — dev 1.2 Alpha 3: исправления P3 D04 (PDAR-027/028/029), CI-артефакты, статус A/B 1.1 vs Alpha 2

**Дата:** 2026-12-25
**Стадия:** 3/7 (завершены 2/7)
**Взвешенный прогресс:** **81/100 (81%) — без изменения баллов**; веса не менялись;
B7 3/5. Новые P3-исправления требуют независимой ревизии/принятия и целевых
игровых проверок, поэтому баллы не начислялись.
**Рекомендуемый уровень размышлений:** высокий.

## 1. Постановка и регистрация

- Продолжение работ после сообщения владельца «приступай» и уточнения, что
  сравнение «1.1 стабильнее 1.2.1» относится к **PDA Ready 1.1 против
  последнего выпущенного тестового кандидата 1.2 Alpha 2 test1
  (`cc53fc7`)**; мост 0.4.0/ESR-ZoneRanking-Bridge из сравнения исключён
  (ESRZR-007 снят, Issue #3 закрыт).
- Зарегистрирован **PDAR-030** (Issue #10): жалобы на фризы при открытии КПК
  и непрогретые вкладки; сравнение 1.1 vs Alpha 2.
- Параллельно, в рамках доступной независимой работы, исправлены три
  P3-находки независимой D04-дельта-ревизии Alpha 2:
  **PDAR-027 (R-07), PDAR-028 (R-08), PDAR-029 (R-09)**.

## 2. Runtime-изменения (dev 1.2 Alpha 3)

**Коммит:** `643ab12b4a162cb4b02a0197a86400f172246dbe` (`643ab12`).
**Маркер версии:** `1.2 Alpha 3` (core/log/verifier/config/comment).

1. **PDAR-027 (R-07):** удалён `scan.pda_any_seen` (поле и установка в
   `scan_step`); в `shadow_worker_step` (`SH_IDLE`) auto-skip теперь требует
   только `worker_real_pda_open(&live_snap.manager)` — реальный открытый КПК в
   `OpenViews`, а не любой существующий экземпляр `W_PDABookView_C` (включая
   собственный предпрогретый вид). `job_start`/`PDA_SHADOW_SKIP real_open` не
   изменены. Устраняет пропуск prewarm для нового контроллера после
   respawn/смены контроллера в том же мире.
2. **PDAR-028 (R-08):** удалены общие поля `sh.openviews_prop_off`,
   `sh.ov_prop_known`, `sh.ov_cls` и запись из `job_start`; введены раздельные
   кэши `ovprop_game_cache` (только game-thread jobs через `read_openviews`) и
   `ovprop_worker_cache` (только worker через `worker_read_openviews`;
   `worker_real_pda_open`, `diagnostics_update`). Общий `read_openviews_ex`
   принимает кэш явно. Кросс-поточных чтений/записей кэша нет; проверки
   заголовка/двойного чтения/fail-closed не ослаблены.
3. **PDAR-029 (R-09):** в `.github/workflows/ci.yml` (`package` job) после
   `verify_native_build.py` и перед upload добавлено создание пустого
   `Stalker2/Binaries/Win64/PDAReadyComboMarker.pak` в обеих стадиях;
   артефакты переименованы в `PDA-Ready-1.2-Alpha3-ASI-stage`/`-UE4SS-stage`.
   `tools/package_native_vortex.py::read_stage` принимает опциональный пустой
   combo-маркер в CI-стадии (непустой отклоняется) и канонически пересоздаёт
   маркер в финальном ZIP. `--version` по умолчанию `1.2-Alpha3`;
   `tools/verify_native_build.py` ожидает маркер `1.2 Alpha 3`.

Изменённые файлы: `source/native/pda_core.c`, `PDAShadowConfig.txt`,
`build.sh`, `ue4ss_main.lua`, `.github/workflows/ci.yml`,
`tools/package_native_vortex.py`, `tools/verify_native_build.py`.
Локальная проверка упаковщика Python: без маркера и с пустым маркером
получены идентичные детерминированные ZIP; `py_compile` PASS.

## 3. CI и артефакты (HOST-PASS)

- **Push CI run [51683141653](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51683141653)** на `643ab12` — **success**:
  - Offline verify (baseline, package, Lua mocks): **Lua 71 passed, 0 failed**;
  - Host policy/pattern tests: **108 checks, 0 failures**;
  - Native core build and verification (ASI + UE4SS): **success**,
    `NATIVE BUILD VERIFY: PASS` (PE x64, exports/imports, маркеры, layout,
    SSP guard).
- **Workflow dispatch [51683248984](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51683248984)** на `643ab12` — **success** (включая `Package staged Vortex contents (manual)`):
  - `PDA-Ready-1.2-Alpha3-ASI-stage` (artifact id `17808205557`), ZIP 34 080 Б,
    SHA256 `ca6ad6ea6de3c21c67c93436681679e56ab6fe4784553e990d89a8e48603b6cd`;
  - `PDA-Ready-1.2-Alpha3-UE4SS-stage` (artifact id `17806718820`), ZIP 36 297 Б,
    SHA256 `ebcda2c109046d34a73990e0cb32e457079d124a3255be343f5c37645d8c3fcf`;
  - После извлечения оба содержат только `Stalker2/`, пустой
    `PDAReadyComboMarker.pak` 0 Б `e3b0c442…`, одинаковый
    `PDANativeCore.dll` 63 488 Б
    `57eb350171457a92a931c8214559f173c06c7b50f4db3416e7ce01e760bec1ab`;
    ASI `f2aa6ea0…`, `PDABootstrap.dll` `f1f1ea84…` не изменялись.
- **Это внутренние CI-зеркала стадий, не публичный релиз.** Новый тестовый
  prerelease / стабильный релиз / Nexus **не публиковались**; последний
  публичный тестовый кандидат — `v1.2-alpha2-test1-cc53fc7` (`cc53fc7`).
- **Статусы:** PDAR-027/028/029 переведены в
  `FIXED-SOURCE + HOST-PASS/CI`, **не CLOSED** — требуется независимая
  D04-дельта-ревизия/принятие, а для PDAR-027 также игровой сценарий
  respawn/смена контроллера после цикла. Остальные условия до stable
  (PDAR-024/025, PDAR-022/023/026, Steam/внешние ворота) не закрыты.

## 4. PDAR-030 — A/B 1.1 против Alpha 2 / видимый тест

- **G-204a (hidden GOG ~100 модов, baseline 1.1, `ab5956d8…`)**:
  new world 22:16:26 → prewarm 22:16:51.667 = **25,1 с**; native
  `SHADOW_REQUEST_ACCEPTED`→`SHADOW_DEFER_HUD_NOT_READY` (`open_num=0`),
  harness остановился до HUD (PARTIAL, не product FAIL; 0 ошибок/крашей).
- **G-204a2** (hidden GOG ~100 модов, baseline 1.1): new world 22:20:52 →
  `PLAYER_CONTEXT` 22:21:05 → prewarm 22:21:19.194 = **27,0 с**; FMTX/FJ
  добавили только вкладки при prewarm; shadow не начался за 80 с
  (`SHADOW_DEFER_HUD_NOT_READY`, `open_num=0`); Lua 1.1 — watchdog stalls /
  `SHADOW_BACKUP_REQUEUE_ORPHAN total=500` / `SNAPSHOT_REQUEUE_ORPHAN`; harness
  timeout 175,6 с (PARTIAL; 0 конфликтов/crash/ACCESS; 1× нефатальный
  `Ref was not function`; окружение/сейвы восстановлены).
- Сравнение: Alpha 2 hidden G-202o prewarm ~22 с после new world, видимая
  сессия Alpha 2 `PDA_CONTEXT_STABLE` 23–24 с; **1.1 в hidden не быстрее**
  (25–27 с). Гипотеза (1) PDAR-030 о радикально более быстром prewarm 1.1
  **не подтверждена**.
- **G-204v (видимый baseline 1.1, приватный DeskDive)**: игра запущена видимо,
  prewarm 01:59:14.958, shadow request 01:59:15.850; но DeskDive вернул
  `Clean capture unavailable while another DeskDive window or capture is active`
  и затем `Action rejected: session is currently paused`; ввод не прошёл,
  harness `visible_input_error` (204 с). **INVALID/BLOCKED внешним
  DeskDive-конфликтом/paused-сессией**, не product FAIL; paused/Confirm не
  обходились; окружение/сейвы восстановлены, приватный DeskDive остановлен.
  Активные DeskDive UI/MCP PID 33916/37024 не трогались.
- Для продолжения видимого A/B нужен свободный DeskDive (либо видимый запуск
  владельцем); без этого видимый сценарий PDAR-030 остаётся BLOCKED.

## 5. Блокеры и следующие шаги

1. **PDAR-030:** видимый A/B 1.1 vs Alpha 2 test1 заблокирован DeskDive
   host conflict/paused; hidden A/B не показал преимущества 1.1 по prewarm.
   Нужно освободить DeskDive/провести видимый тест и/или уточнить у владельца
   конкретные моменты фризов.
2. **D04-дельта-ревизия Alpha 3 (`cc53fc7..643ab12`)**: независимый
   read-only ревьюер должен проверить PDAR-027/028/029 и новые артефакты;
   до принятия PDAR-027/028/029 не CLOSED, новый кандидат не публикуется.
3. **Целевые игровые сценарии Alpha 3:** respawn/смена контроллера в том же
   мире после цикла (PDAR-027), D0+смена мира/`PDA_CONTEXT_LOST` (PDAR-022),
   `PDA_SHADOW_SKIP real_open` prewindow (PDAR-023), Steam/ASI; PDAR-024/025
   (сторонние вкладки/FPS) остаются OPEN/BLOCKED.
4. Стабильный релиз/Nexus не одобрены; последний опубликованный тестовый
   кандидат — `v1.2-alpha2-test1-cc53fc7`; RPM/память/производительность
   Alpha 3 в игре ещё не измерялись.
