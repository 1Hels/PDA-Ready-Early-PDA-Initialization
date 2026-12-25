# Итерация 26 — решение владельца по D04 Alpha 3, закрытие PDAR-031/033, hidden-проверки Alpha 3 (UE4SS D1/D0, ASI)

**Дата:** 2026-12-25
**Стадия:** 3/7 (завершены 2/7)
**Взвешенный прогресс:** **81/100 (81%) — без изменения баллов**; веса не
менялись; B7 3/5.
**Рекомендуемый уровень размышлений:** высокий.

## 1. Решение владельца

Владелец: «принимаю D04 Alpha 3/addendum, продолжай».

- **D04 Alpha 3** (`cc53fc7..643ab12`, Qwen4 Max, PASS WITH CONDITIONS) и
  **addendum** (`643ab12..64b5c01`, PASS WITH CONDITIONS, N-01/N-02 FIXED)
  приняты для внутреннего тестирования с условиями; раскрытое ограничение
  независимости принято.
- **PDAR-031 (N-01) — CLOSED**, **PDAR-033 (N-03) — CLOSED**.
- **PDAR-027/028/029/032**, PDAR-030, PDAR-024/025 остаются открытыми
  условиями/целями; PDAR-022/023/026 не CLOSED; Alpha 3 (`643ab12`) не
  опубликован; последний публичный тест-кандидат — Alpha 2 test1 `cc53fc7`;
  stable/Nexus не одобрены.
- Запись решения: `quality/DEFECT_REGISTER.md` (раздел «Решение владельца
  2026-12-25»), коммит `42f1f46`.

## 2. Hidden-проверки dev Alpha 3 (`643ab12`)

Артефакты CI stage Alpha 3 (внутренние зеркала, не релиз):
- `PDA-Ready-1.2-Alpha3-ASI-stage.zip` 34 080 Б
  `ca6ad6ea6de3c21c67c93436681679e56ab6fe4784553e990d89a8e48603b6cd`;
- `PDA-Ready-1.2-Alpha3-UE4SS-stage.zip` 36 297 Б
  `ebcda2c109046d34a73990e0cb32e457079d124a3255be343f5c37645d8c3fcf`;
- внутри обоих `Stalker2/`, пустой `PDAReadyComboMarker.pak` 0 Б,
  `PDANativeCore.dll` 63 488 Б
  `57eb350171457a92a931c8214559f173c06c7b50f4db3416e7ce01e760bec1ab`.
Окружение: GOG 2.1.0, UE4SS 3.0.1 Beta #0, hidden desktop, TurnQueue v2
(`OpenCode-PDA`), профиль владельца ~100 модов, `AutoShadow=1,
ShadowSeconds=3`, `-Cycle -WakeEnter`.

- **G-205a (UE4SS D1, попытка 1, workdir …20261225-021749):**
  PARTIAL/BLOCKED — `PDA Native Core 1.2 Alpha 3`, context stable
  `since_ready_ms=71781`, `PDA_PREWARM_OK 364246:107454` (`prewarm ms=485`),
  но hidden HUD не поднялся (`PDA_SHADOW_DEFER hud_not_ready count=0` →
  `PDA_SHADOW_TIMEOUT`); harness timeout 223,0 с; 0 конфликтов/ошибок
  Lua/AOB/ACCESS/Crash; окружение/сейвы восстановлены. Не product FAIL.
- **G-205b (UE4SS D1, попытка 2, workdir …20261225-022203):**
  **PASS `cycle_done`** 208,6 с (fromReady 168,7 с):
  `PDA Native Core 1.2 Alpha 3`, `PDA_CONTEXT_STABLE since_ready_ms=64469`,
  `PDA_PREWARM_OK 363348:107563` (`prewarm ms=390`),
  `SHADOW_BEGIN_3000MS` (`shadow_start since_ready_ms=163188`),
  `PDA_SHADOW_ACTIVE`, `SHADOW_RESTORED reason=closed` (`shadow_end ms=3734`),
  `PDA_SHADOW_DONE`; tick reject=0, conflict=0, timeout=0, `PDA_DIAG` 33,
  `PDA_DIAG_OPENVIEWS` 1; 0 ошибок Lua/AOB/ACCESS/Crash; FMTX cells 196 built
  и FJStart page built в теневом окне; runtime/сейвы восстановлены.
- **G-206a (ASI D1, workdir `pda_matrix_ASI_a1_s3_d1_20261225-120609`):**
  **PASS `cycle_done`** 109,6 с (fromReady 83,1 с):
  `PDA Native Core 1.2 Alpha 3`, `PDA_ADAPTER=ASI`,
  `PDA_CONFIG_FILE=PDAShadowConfig.txt`, context stable
  `since_ready_ms=77594`, prewarm `ms=172`, shadow `ms=3047` closed; 1
  транзиентный `PDA_TICK_SLOT_REJECT` пережит; conflict=0, timeout=0,
  `PDA_DIAG` 17; 0 ошибок Lua/AOB/ACCESS/Crash; runtime Alpha2 test1/сейвы
  восстановлены.
- **G-206b (UE4SS D0 + 20 с idle, workdir
  `pda_matrix_UE4SS_a1_s3_d0_20261225-120816`):** **PASS
  `cycle_done_idle`** 113,5 с (fromReady 87,5 с; 20 с idle после DONE):
  `PDA Native Core 1.2 Alpha 3`, `SHADOW_CONFIG auto=true seconds=3
  diagnostics=false`, `PDA_CONTEXT_STABLE manager=37744:1615`,
  `AUTO_QUEUED stable=4`, `PDA_PREWARM_OK 385899:132755`,
  `SHADOW_BEGIN_3000MS`/`PDA_SHADOW_ACTIVE`/`SHADOW_RESTORED reason=closed`/
  `PDA_SHADOW_DONE`; 1 транзиентный tick reject пережит; conflict/timeout=0;
  `PDA_DIAG`=0, `PDA_PERF`=0 (D0); за 20 с idle `PDA_CONTEXT_LOST`=0; 0 ошибок
  Lua/AOB/ACCESS/Crash; runtime/сейвы восстановлены.
- Все прогоны: `GOGSavesRestored=true`, `PreExistingRestored=true`,
  `RuntimeClean=true`, `GameAlive=false`, `other_stalker_seen=false`; после
  каждого восстановлен runtime Alpha 2 test1 (`PDANativeCore.dll`
  `6aeaf91f…`). Записи: `quality/TEST_MATRIX.md` G-205a/b, G-206a/b.
- **G-206c/G-206d (попытки `PDA_SHADOW_SKIP real_open`):** обе
  **INVALID/harness timing miss** (не product FAIL): окно prewarm→
  `SHADOW_BEGIN` в hidden ~63 мс (63 156→63 219 мс) в G-206c, P обработан после
  `SHADOW_BEGIN`; G-206d `prewindow_missed` 90,9 с; `PDA_SHADOW_SKIP
  real_open` не появился; conflict/timeout=0, 0 ошибок Lua/AOB/ACCESS/Crash;
  runtime/сейвы восстановлены. Ветка остаётся host/CI-покрытой; нужен
  видимый/ручной сценарий или waiver.

## 3. Ограничения и оставшиеся блокеры

- **Alpha 3 не опубликован** (ни prerelease, ни stable/Nexus); публичный
  тест-кандидат остаётся Alpha 2 test1 `cc53fc7`. Причина: неполное
  предыгровое покрытие/условия D04 и внешние блокеры.
- **PDAR-030:** видимый A/B 1.1 vs Alpha 2 заблокирован DeskDive
  host conflict/paused (G-204v, не продукт; обход не выполнялся); hidden A/B
  G-204a/a2 не показал преимущества 1.1 по prewarm (25,1–27,0 с против ~22–24 с).
  DeskDive UI/MCP процессы остаются активными; нужен свободный DeskDive или
  видимый тест владельцем.
- **Целевые сценарии Alpha 3 NOT RUN:** respawn/смена контроллера после цикла
  (PDAR-027), D0+смена мира/`PDA_CONTEXT_LOST` (PDAR-022),
  `PDA_SHADOW_SKIP real_open` prewindow (PDAR-023), Steam/ASI целевые,
  полная матрица, 2ч+ soak, производительность/память и видимый тест.
- **PDAR-024/025** — OPEN/BLOCKED; **PDAR-027/028/029/032** не CLOSED;
  **PDAR-022/023/026** не CLOSED; stable/Nexus не одобрены.
- **Баллы:** 81/100 (81%) без изменений; B7 3/5; стадия 3/7 (2/7).

## 4. Следующие шаги

1. Разблокировать видимый A/B PDAR-030 (свободный DeskDive/видимый запуск
   владельцем) и/или получить от владельца конкретные моменты фризов для
   локализации.
2. Выполнить целевые игровые сценарии Alpha 3 на `643ab12` либо получить явный
   waiver/решение владельца по условиям; после этого рассмотреть подготовку
   нового тестового prerelease Alpha 3 с обязательной проверкой публичных URL.
3. Сохранять условия до stable: PDAR-024/025, Steam/внешние ворота, soak/perf;
   явное одобрение владельца для stable/Nexus.
