# Итерация 23 — 1.2 Alpha 2 (dev): остановка idle-скана, отмена auto-shadow после реального КПК, PDAR-022..026

Дата: 2026-12-24
Стадия: 3/7 (разработка runtime-кандидата; завершены 2/7 этапов)
Оценочный взвешенный прогресс: **81/100 (81%)** — восстановлены 2 балла B7
после закрытия PDAR-021 по решению владельца 2026-12-24; B7 3/5; стадия 3/7
(завершены 2/7). D04-отчёт принят владельцем для внутреннего тестирования с
условиями; PDAR-024/025 и P3 PDAR-027/028/029 остаются условиями до
стабильного релиза. `PDAR-024`/`PDAR-025` — открытые ограничения/наблюдения;
стабильный релиз/Nexus не одобрены.
Рекомендуемый уровень размышлений: **высокий**.

## ID задач и границы

- `PDA-WI-009` (B7, prerelease/документация) и `PDA-WI-007b` (B5, тесты
  политики/негативные проверки) — развитие следующей dev-версии **1.2 Alpha 2**.
- Зарегистрированы до изменения runtime: **PDAR-022** (Issue #5), **PDAR-023**
  (Issue #6), **PDAR-024** (Issue #7), **PDAR-025** (Issue #8); по результату
  первого GOG hidden-прогона Alpha 2 до исправления зарегистрирован
  **PDAR-026** (Issue #9, P1: сброс скана при росте `GUObjectArray`).
- Изменения только в исходниках ядра/политики/тестов/доков; релиз, тег,
  prerelease и Nexus не публиковались, существующие test1/test2/test3 и
  локальные копии не изменялись.

## Что фактически сделано

1. **PDAR-022 — остановка полного скана `GUObjectArray` в idle/conflict.**
   - `source/native/pda_core.c`: после `stable_passes >= 4` при `Diagnostics=0`
     полный скан останавливается; worker раз в ~500 мс проверяет bindings
     `live_snap` (`manager`/`controller`/`pawn`/`engine`) и при изменении
     пишет `PDA_CONTEXT_LOST`, перезапуская скан для нового мира/контроллера.
   - При `Diagnostics=1` сохранён медленный диагностический монитор
     (`PDA_DIAG`/`PDA_DIAG_VIEW`/`PDA_DIAG_OPENVIEWS`): шаг 1024 объекта +
     пауза 20 мс; это не влияет на штатный `Diagnostics=0`.
   - Добавлена `pda_worker_sleep_ms` (5 мс — активная подготовка; 25 мс —
     неудачный старт скана; 20 мс — диагностический монитор; 20 мс — активное
     shadow-состояние без скана; 50 мс — idle/`SH_CONFLICT`).
2. **PDAR-023 — паритет `shadowSeenRealOpen` 1.1.**
   - В `SH_IDLE` auto-режим проверяет существующий `W_PDABookView_C`
     (`scan.pda_any_seen`/`OpenViews`): при наличии потребляет контроллер и
     пишет `AUTO_SKIP existing_pda controller=<index>:<serial>`, без prewarm
     и без shadow.
   - В `SH_PREWARM`/`SH_WAIT_START` и в `job_start` при `PDA_PLAN_REAL_PDA_OPEN`
     auto-попытка завершается `PDA_SHADOW_SKIP real_open` без записи в
     `OpenViews` (`job_result=3`); ручные команды `PDAShadowTest*` сохраняют
     прежний контракт `defer`/`timeout`.
3. **Диагностика времени (только `Diagnostics=1`).**
   - `PDA_PERF event=context_stable|prewarm|shadow_start|shadow_end ...` с
     `ms`/`since_ready_ms`/`t_s` (без адресов). При `Diagnostics=0` строки
     `PDA_PERF` не пишутся.
4. **Версия/сборка/документация.**
   - Runtime-маркер `1.2 Alpha 2`; обновлены `source/native/README.md`,
     `README.md`, `CHANGELOG.md`, конфиг-комментарий, имена стадий CI,
     `tools/verify_native_build.py` (маркеры `PDA_PERF`, `PDA_CONTEXT_LOST`,
     `PDA_SHADOW_SKIP real_open`, `AUTO_SKIP existing_pda`),
     `tools/package_native_vortex.py` (default `1.2-Alpha2`).
   - Host-тесты: `source/native/tests/test_policy.c` +12 проверок (итого
     101 на `30c0a61`): `pda_worker_sleep_ms` (включая `SH_CONFLICT` → 50 мс),
     `pda_auto_skip_for_real_open`; после PDAR-026 добавлено ещё 7 проверок
     `pda_scan_registry_compatible` (итого **108 check** на `cc53fc7`).
5. **PDAR-026 — устойчивость скана к росту `GUObjectArray`.**
   - Первый GOG hidden-прогон Alpha 2 (`30c0a61`, ~100-модовый профиль) не
     стабилизировал контекст за 337,9 с: 68× `PDA_DIAG state=0 scan=1 live=0
     stable=0`, мир/HUD работали, 0 ошибок/крашей, окружение/test3
     восстановлены (`PreExistingRestored=true`); `cycle_timeout`.
   - Причина: `scan_step`/`scan_finish_pass` требовали строгого равенства
     `num == scan.num`; любое добавление объекта во время прохода сбрасывало
     проход в cursor=0.
   - Исправление `cc53fc7`: `pda_scan_registry_compatible(start_num,
     start_chunks, cur_num, cur_chunks)` разрешает append-only рост `num` при
     неизменных chunks; уменьшение `num` или смена chunks по-прежнему
     fail-closed сбрасывают проход; используется в `scan_step`/
     `scan_finish_pass`; `PDA_WORKER_SLEEP_DIAG_MS` = 20 мс.
6. **GitHub Issues:** созданы #5 (PDAR-022), #6 (PDAR-023), #7 (PDAR-024),
   #8 (PDAR-025), #9 (PDAR-026) после проверки отсутствия дублей.

## Коммиты и CI

- `6169e65` — регистрация PDAR-022..025 до исправлений.
- `6626732` — основные изменения Alpha 2 (runtime/тесты/CI/verifier/package).
- `30c0a61` — исправление политики worker pacing для `SH_CONFLICT` (idle 50 мс)
  по результату первого CI-прогона.
- **Отрицательный результат (сохранён):** push CI run
  [51607739252](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51607739252)
  на `6626732` — `Offline verify` success, `Native core build and verification`
  **failure** на шаге host-тестов: `test_policy.c:103:
  pda_worker_sleep_ms(0,1,PDA_SH_CONFLICT) == PDA_WORKER_SLEEP_IDLE_MS` (1 из
  101 проверок). Причина — тест/политика расходились в трактовке `SH_CONFLICT`;
  исправлено в `30c0a61` (conflict считается idle-состоянием).
- **Положительный результат:** push CI run
  [51607913163](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51607913163)
  на `30c0a61d681a6da80ba26352c847ede5183dd437` — **success**:
  `Offline verify` (baseline/package/Lua mocks), `Native core build and
  verification` (101 host проверка, clang/lld сборка ASI+UE4SS,
  `verify_native_build.py` PASS).
- **workflow_dispatch** run
  [51608200459](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51608200459)
  на `30c0a61` — **success**; внутренние CI-артефакты (не релиз):
  - `PDA-Ready-1.2-Alpha2-ASI-stage.zip` 33 881 Б SHA256
    `66f3ced6acf4790d969056d66b204669f42284190f13c2c9cff6e99c605a207d`;
  - `PDA-Ready-1.2-Alpha2-UE4SS-stage.zip` 36 098 Б SHA256
    `fd8b3757e9dda1db340b41edf83ab1ad3b4e80bae8adbd479dcacda9e1f200c7`.
  - Скачаны и проверены после распаковки: `PDANativeCore.dll` 63 488 Б SHA256
    `28cdb51b98b876d919d3894dc2ddf89b478eb145a028a9ba502c9e22209fef3b`
    (байт-в-байт в ASI/UE4SS), `PDAReadyASI.asi` 4 096 Б
    `f2aa6ea0bc6a9b14fabd08113ba0a8620f535184ae81bca8d62f80d3e46caa70`,
    `PDABootstrap.dll` 4 608 Б
    `f1f1ea849c1e61e229aa79b37ee634296d703aed812673ba9618ff2bdcfc84a3`,
    `main.lua` 4 148 Б
    `edb9d1582f88d0b3766b50eb97833c798f773572c88905438ebba26f7626b662`,
    `PDAShadowConfig.txt` 162 Б
    `98debcd4d260525ad06a620acbf9fc58f69978c13465b8aa9c37dc6f8172aa41`;
    `verify_native_build.py`: **NATIVE BUILD VERIFY: PASS**, SSP guard calls
    35/1/2 (core/ASI/bootstrap), экспорты/импорты/маркеры/layout PASS.
- **Windows host-load smoke** (`pda_alpha2_30c0a61`, изолированные temp-копии,
  Python 3.15 ctypes, без запуска игры): `PDANativeCore.dll` загружена,
  `status_before=0`, `start_ret=1`, `status_after=3` (ожидаемо без
  executable-образа игры, без падения), лог `PDA Native Core 1.2 Alpha 2`,
  `PDA_ADAPTER=UE4SS`; `PDAReadyASI.asi` загружена, `alive=1`, лог
  `PDA_ADAPTER=ASI`. Это host smoke, не игровая проверка.
- **PDAR-026 fix (`cc53fc7`):** push CI run
  [51611611562](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51611611562)
  — **success** (108 host, 71 Lua, native verify PASS); workflow_dispatch run
  [51611757583](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51611757583)
  — **success**: ASI stage 33 886 Б `56a8c36491c5645eabfc463312d8107346f9115b58efeaf29460847ca9e73a27`,
  UE4SS stage 36 103 Б `f8ec5118c79fe8daa7c5a70244b00648cbec261fa946db9cc6eb827573e987bb`;
  `PDANativeCore.dll` 63 488 Б `6aeaf91fae80c32a024feb1bddb0def9b9ee825bf35f40eea0ae303430ff3831`
  (ASI/bootstrap без изменений: `f2aa6ea0…`/`f1f1ea84…`), `verify_native_build.py`
  PASS (SSP 35/1/2, маркеры/layout/exports).

## Игровая проверка Alpha 2

- **GOG 2.1.0 hidden-desktop, попытка 1 (`30c0a61`, ~100-модовый профиль
  владельца, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-Cycle
  -WakeEnter`, TurnQueue v2): FAIL — `Phase=cycle_timeout` (360,4 с, 337,9 с
  после `PDA_READY`).** Мир загрузился, моды/HUD работали, но ядро не
  стабилизировало контекст: 68× `PDA_DIAG state=0 scan=1 live=0 stable=0`
  (66 из 68 `scan=1`), `PDA_CONTEXT_STABLE`/`PDA_PREWARM_OK`/`SHADOW_*`
  отсутствуют; `PDA_DIAG_OPENVIEWS count=1 cap=2 ... t_s=281`; 0 ошибок
  Lua/AOB/ACCESS, игра жива, сохранения/S2AE/mods/UE4SS.log и развёрнутый
  test3 восстановлены (`PreExistingRestored=true`, `Leftovers=[]`).
  Зарегистрирован **PDAR-026** (Issue #9, P1): `scan_step()`/`scan_finish_pass()`
  сбрасывают проход при любом росте `GUObjectArray` (`num != scan.num`);
  на ~100-модовом профиле с churn проход не успевал завершиться 4 раза.
  Исправление — коммит `cc53fc7` (`pda_scan_registry_compatible`: допускается
  append-only рост при неизменных chunks; уменьшение/смена chunks —
  fail-closed сброс), host-проверок 108.
- **GOG hidden, попытка 2 (`cc53fc7`, G-202n, wake-loop ещё старый):
  PARTIAL.** `PDA_CONTEXT_STABLE since_ready_ms=58219`,
  `PDA_PREWARM_OK 377154:123823`, `PDA_PERF event=prewarm ms=187` — PDAR-026
  fix подтверждён; но полный цикл не завершён из-за `PDA_SHADOW_TIMEOUT`
  (120 с): harness прекращал WakeEnter Space при `PDA_PREWARM_OK`, поэтому
  загрузочный экран не закрылся, `OpenViews count=0`, HUD не готов,
  23× `PDA_TICK_SLOT_REJECT`; 0 ошибок Lua/AOB/ACCESS/Crash,
  окружение/test3 восстановлены.
- **GOG hidden, попытка 3 (`cc53fc7`, G-202o, wake-loop исправлен:
  Space до `SHADOW_BEGIN`/`DONE`/timeout; тот же ~100-модовый профиль):
  PASS (`cycle_done`).** 93,9 с (70,5 с от `PDA_READY`): `PDA_CONTEXT_STABLE`
  `since_ready_ms=65078`, `PDA_PREWARM_OK 386085:132899`
  (`PDA_PERF prewarm ms=110`), `SHADOW_BEGIN_3000MS`/`SHADOW_MODE_BACKGROUND`/
  `PDA_SHADOW_ACTIVE`, 1 транзиентный `PDA_TICK_SLOT_REJECT`,
  `SHADOW_RESTORED reason=closed` (`PDA_PERF shadow_end ms=3094`),
  `PDA_SHADOW_DONE`; `PDA_DIAG` 14 (timeout=0, conflict=0), metrics 18
  (WS max 21 259 МБ, private max 15 105 МБ), 0 ошибок Lua/AOB/reflection/
  ACCESS/Crash; FMTX/FJ успели добавить вкладки и построить страницы в
  теневом окне; сохранения/S2AE/mods/UE4SS.log/test3 восстановлены
  (`PreExistingRestored=true`, `RuntimeClean=true`, `GameAlive=false`).
  Workdir: `pda_matrix_UE4SS_a1_s3_d1_20261224-181909`. Это GAME-PASS только
  базового hidden-цикла Alpha 2; целевые сценарии PDAR-022 (`Diagnostics=0`
  idle-stop после цикла/конфликта) и PDAR-023 (реальное открытие КПК до/во
  время prewarm) в этом прогоне не выполнялись.
- **GOG hidden, целевой сценарий PDAR-023 (`cc53fc7`, G-202p, `-OpenPdaOnHud`,
  тот же ~100-модовый профиль, D1): PASS (`skip_done`).** 91,0 с (64,5 с от
  ready), keys_rounds=5 (4 Space + P). `PDA_DIAG_OPENVIEWS count=1 cap=2
  t_s=59` → P нажат при HUD → `PDA_CONTEXT_STABLE` (`since_ready_ms=62203`) →
  `PDA_DIAG_OPENVIEWS count=2 cap=2` (HUD + реальный `W_PDABookView_C`) →
  **`AUTO_SKIP existing_pda controller=284828:82261`**; `prewarm_ok=0`,
  `SHADOW_BEGIN/ACTIVE/DONE` отсутствуют, conflict/timeout=0; 0 ошибок
  Lua/AOB/ACCESS/Crash; FMTX/FJ открыли/построили вкладки при реальном
  открытии; сохранения/S2AE/mods/UE4SS.log/test3 восстановлены
  (`PreExistingRestored=true`, `RuntimeClean=true`, `GameAlive=false`).
  Workdir: `pda_matrix_UE4SS_a1_s3_d1_20261224-185235`. Ветка
  `PDA_SHADOW_SKIP real_open` (открытие КПК в prewindow после prewarm) отдельным
  сценарием не проверялась; покрыта host/CI-тестами.
- **GOG hidden, целевой сценарий PDAR-022 (`cc53fc7`, G-202q, `Diagnostics=0`,
  `-Cycle -WakeEnter -IdleAfterDoneSec 20`): PASS (`cycle_done_idle`).**
  107,6 с (84,1 с от ready). `PDAReady.log` 39 строк:
  `SHADOW_CONFIG auto=true seconds=3 diagnostics=false`, `PDA_READY`→3
  reflection→`PDA_CONTEXT_STABLE`→`AUTO_QUEUED`→`PDA_PREWARM_OK 382198:129164`
  →`SHADOW_BEGIN_3000MS`/`SHADOW_MODE_BACKGROUND`/`PDA_SHADOW_ACTIVE`→
  `SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`; затем 20 с idle:
  процесс жив, `PDA_CONTEXT_LOST`=0, 0 ошибок/конфликтов/timeout,
  `PDA_DIAG`=0 и `PDA_PERF`=0 (штатный D0), 0 Lua/AOB/ACCESS/Crash; metrics
  17 сэмплов (WS max 21 763 МБ, private max 15 136 МБ); сохранения/S2AE/mods/
  UE4SS.log/test3 восстановлены (`PreExistingRestored=true`, `RuntimeClean=true`,
  `GameAlive=false`). Workdir: `pda_matrix_UE4SS_a1_s3_d0_20261224-185428`.
  Оговорка: D0-лог не содержит `scan=0`; остановка скана подтверждается
  кодом/хост-тестом, отсутствием `PDA_CONTEXT_LOST`/ошибок за 20 с idle;
  изолированный замер CPU worker не выполнялся.
- **GOG hidden, ASI-редакция Alpha 2 (`cc53fc7`, G-202r, тот же ~100-модовый
  профиль, D1): PASS (`cycle_done`).** 104,4 с (80,4 с от ready);
  `PDA_ADAPTER=ASI`, `PDA_CONFIG_FILE=PDAShadowConfig.txt`; `PDA_CONTEXT_STABLE
  since_ready_ms=74734`, `PDA_PREWARM_OK` (`prewarm ms=235`),
  `SHADOW_BEGIN_3000MS`/`SHADOW_MODE_BACKGROUND`/`PDA_SHADOW_ACTIVE`/
  `SHADOW_RESTORED reason=closed` (`shadow_end ms=3000`)/`PDA_SHADOW_DONE`;
  tick reject=0, conflict/timeout=0, `PDA_DIAG` 16, metrics 20 (WS max
  20 872 МБ, private max 14 928 МБ), 0 ошибок Lua/AOB/ACCESS/Crash; сохранения/
  S2AE/mods/UE4SS.log/test3 восстановлены (`PreExistingRestored=true`,
  `RuntimeClean=true`, `GameAlive=false`). Workdir:
  `pda_matrix_ASI_a1_s3_d1_20261224-190449`.
- **Попытка hidden-сценария `PDA_SHADOW_SKIP real_open` в prewindow (`cc53fc7`,
  G-202s, `-OpenPdaOnPrewarm`): INVALID (harness timing miss).** P отправлен
  через 30-мс polling после `PDA_PREWARM_OK`, но игра обработала его уже после
  `SHADOW_BEGIN_3000MS`/`PDA_SHADOW_ACTIVE`; harness остановился по
  `prewindow_missed` до завершения окна. `PDA_SHADOW_SKIP` не появился,
  conflict=0, 0 ошибок, окружение/test3 восстановлены (`PreExistingRestored=true`);
  ветка остаётся не упражнённой игрой (host/CI покрытие), окно ~180–250 мс
  слишком узко для hidden PostMessage+чтения лога; нужен видимый/ручной сценарий.
  Workdir: `pda_matrix_UE4SS_a1_s3_d1_20261224-191901`.
- **Steam 2.1.5 visible** — NOT RUN для Alpha 2; Visual/DeskDive-проверки не
  выполнялись.
- Независимая D04-дельта-ревизия `3aca70d..cc53fc7` — **выполняется отдельной
  моделью** (Muse Ember 1.1 недоступна в регионе; выбран Qwen4 Max, отдельный
  агент/вендор); прежние D04-отчёты ограничены `3aca70d`. До получения и
  принятия отчёта релизных выводов нет.

## Отрицательные/положительные результаты и что осталось

- **Подтверждено офлайн:** исправления компилируются, host-проверки 108/108,
  PE/маркеры/стадии PASS; baseline/Lua-пакет проверок не сломан; первый
  провал CI сохранён и исправлен; артефакты `cc53fc7` подтверждены
  `verify_native_build.py` PASS.
- **Не подтверждено игрой для целевых сценариев:** ветка `PDA_SHADOW_SKIP
  real_open` (открытие КПК именно в prewindow после prewarm — G-202p проверил
  `AUTO_SKIP existing_pda` до prewarm) отдельным сценарием не упражнялась;
  для PDAR-022 D0-лог не показывает `scan=0`, изолированный замер CPU worker
  не выполнялся (подтверждены код/хост-тест, D0-цикл и 20 с idle без
  `PDA_CONTEXT_LOST`/ошибок); Steam Alpha 2, ASI Alpha 2 и D04-дельта-ревизия
  Alpha 2 не завершены. Закрывать PDAR-022/023/026 до этих проверок и
  принятия/review нельзя.
- **PDAR-024 (OPEN/BLOCKED):** сторонние вкладки FMTX/FJStart/ZoneRanking
  строятся при реальном открытии; ядро это не меняет — нужно решение владельца
  (кооперация с модами или waiver).
- **PDAR-025 (OPEN):** снижение FPS 17:27–17:34 не имеет доказанной причины;
  после остановки скана нужен чистый A/B на одном сохранении/локации.
- **PDAR-021:** исправление упаковки test3 подтверждено логами (ядро
  запускалось в GOG), но закрытие всё ещё требует явного подтверждения
  владельцем; баллы B7 не восстановлены.
- **Релиз:** не готов; стабильный релиз/Nexus/prerelease Alpha 2 не
  публиковались; веса и баллы не менялись.

## D04-дельта-ревизия Alpha 2 (OFF-034)

- **Ревизор:** Qwen4 Max (`opencode-go/qwen4-max`), отдельный субагент/вендор,
  не участвовавший в разработке дельты; Muse Ember 1.1 (прежний ревизор)
  оказалась недоступна в регионе — отражено как ограничение независимости.
- **Отчёт:** `quality/results/2026-12-24-D04-ai-security-review-alpha2-cc53fc7.md`.
- **Вердикт:** **PASS WITH CONDITIONS.** Новых P0/P1/P2 нет. Проверены
  заморозка runtime (`cc53fc7..HEAD` — только документация), вся дельта
  `3aca70d..cc53fc7`, 7 артефактов (размеры/SHA256/PE/SSP 35/1/2/маркеры),
  production-верификатор на локальных копиях (PASS), арифметика 108 host
  проверок (89+12+7), отсутствие ослабления fail-closed/планировщика/логов/
  границ; игровые записи G-202m/n/o/p/q приняты как записи разработчика
  (ревизор их не воспроизводил).
- **P3-наблюдения зарегистрированы как OPEN:** **PDAR-027** (R-07:
  `AUTO_SKIP existing_pda` по `scan.pda_any_seen` может пропустить прогрев
  при respawn/смене контроллера в том же мире из-за собственного
  предпрогретого вида), **PDAR-028** (R-08: неатомарный кэш `sh.ov_*`
  worker↔game-thread, худший исход — ложный defer/skip, не запись),
  **PDAR-029** (R-09: CI-зеркала стадий без combo-маркера; публичная доставка
  только через `package_native_vortex.py`).
- **Условия до стабильного релиза:** принятие отчёта/закрытия PDAR-022/023/026
  владельцем; целевые сценарии D0+смена мира, `PDA_SHADOW_SKIP real_open` в
  prewindow, respawn/смена контроллера, GOG ASI; решение/waiver по
  PDAR-027/028/029 и прежним остаточным усилениям; внешние ворота
  (Steam/матрица/soak/производительность) не заменены. Ревизия не является
  разрешением на релиз и не начисляет баллы.

## Следующая контрольная точка

1. **GOG hidden Alpha 2 (cc53fc7, ~100 модов):** G-202o PASS базового цикла;
   **G-202p PASS** ветки `AUTO_SKIP existing_pda` (реальный КПК открыт при HUD
   до prewarm; prewarm/shadow не запускались); **G-202q PASS** D0-цикла + 20 с
   idle после `PDA_SHADOW_DONE` (без `PDA_CONTEXT_LOST`/ошибок; D0-лог не
   содержит `scan=0`, отдельный CPU worker не измерялся). Остаётся при
   необходимости: отдельный сценарий ветки `PDA_SHADOW_SKIP real_open`
   (открытие КПК в prewindow после prewarm), ASI-редакция Alpha 2 и Steam.
2. Получить и принять независимую D04-дельта-ревизию Alpha 2
   (`3aca70d..cc53fc7`) — выполняется отдельной моделью Qwen4 Max (Muse Ember
   1.1 недоступна в регионе); решение владельца по PDAR-024/025 и
   подтверждение PDAR-021.
3. Только после этого рассматривать упаковку/публикацию нового test candidate
   (prerelease) и обновление баллов B7 по правилам `quality/ACCEPTANCE.md`.

## Итог на момент отчёта

- **Офлайн/CI:** PDAR-022/023/026 исправлены в исходниках; `cc53fc7` —
  108 host, 71 Lua, native build/verify PASS, dispatch-артефакты проверены;
  Windows host-load smoke PASS (без игры); baseline/Lua-пакет не сломан;
  первый fail CI 51607739252 сохранён и исправлен.
- **Игра GOG hidden (~100 модов):** G-202m (`30c0a61`) FAIL/REPRO PDAR-026
  (context не стабилизировался); G-202n (`cc53fc7`) PARTIAL (context
  stable/prewarm подтверждены, shadow timeout из-за wake-harness); **G-202o
  (`cc53fc7`) PASS `cycle_done`** — полный базовый цикл (UE4SS); **G-202p
  (`cc53fc7`) PASS `skip_done`** — реальный КПК открыт до prewarm,
  `AUTO_SKIP existing_pda`, prewarm/shadow не запускались; **G-202q
  (`cc53fc7`) PASS `cycle_done_idle`** — D0-цикл + 20 с idle без
  `PDA_CONTEXT_LOST`/ошибок; **G-202r (`cc53fc7`) PASS `cycle_done`** — ASI
  (`PDA_ADAPTER=ASI`), 104,4 с, context stable 74,7 с, prewarm 235 мс, shadow
  3000 мс, 0 ошибок/тик-режектов/конфликтов/timeout. Во всех прогонах 0 ошибок
  Lua/AOB/REFLECTION/ACCESS/Crash, сохранения/S2AE/mods/UE4SS.log/test3
  восстановлены (`PreExistingRestored=true`, `Leftovers=[]`).
- **Решение владельца 2026-12-24:** D04-дельта-ревизия Alpha 2 принята для
  внутреннего тестирования с условиями; **PDAR-021 CLOSED** (Issue #4;
  test3 подтверждён логами и владельцем) — восстановлены 2 балла B7,
  прогресс **81/100 (81%)**, B7 3/5, стадия 3/7 (2/7 завершены); PDAR-024/025
  и P3 PDAR-027..029 остаются условиями до стабильного релиза; Alpha 2 не
  публиковался.
- **Не выполнено/открыто:** ветка `PDA_SHADOW_SKIP real_open` в prewindow
  отдельно не упражнялась (G-202s — INVALID/harness timing miss, нужен
  видимый/ручной сценарий); D0-лог не содержит `scan=0`, отдельный CPU worker
  не измерялся; D0+смена мира, respawn/смена контроллера, Steam Alpha 2 не
  запускались; PDAR-024 OPEN/BLOCKED; PDAR-025 OPEN; PDAR-027/028/029 (P3 D04)
  OPEN как условия до stable; PDAR-022/023/026 не CLOSED; тестовый prerelease
  Alpha 2 готовится/публикуется отдельно; стабильный релиз/Nexus не одобрены.
- **Решение владельца:** D04-отчёт принят для внутреннего тестирования с
  условиями; **PDAR-021 CLOSED** (Issue #4); восстановлены 2 балла B7 —
  **81/100 (81%)**, B7 3/5, стадия 3/7 (2/7); баллы больше не менялись.
