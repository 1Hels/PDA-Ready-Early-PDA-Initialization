# Дополнение к итерации 25 — hidden smoke dev 1.2 Alpha 3 (`643ab12`): G-205a/BLOCKED → G-205b PASS

**Дата:** 2026-12-25
**Runtime-SHA:** `643ab12b4a162cb4b02a0197a86400f172246dbe` (`1.2 Alpha 3`)
**Артефакт:** CI stage artifact ZIP `PDA-Ready-1.2-Alpha3-UE4SS-stage.zip`
(SHA256 `ebcda2c109046d34a73990e0cb32e457079d124a3255be343f5c37645d8c3fcf`),
внутри `PDANativeCore.dll` 63 488 Б
`57eb350171457a92a931c8214559f173c06c7b50f4db3416e7ce01e760bec1ab`.
**Окружение:** GOG 2.1.0, UE4SS 3.0.1 Beta #0, hidden desktop, TurnQueue v2
(`OpenCode-PDA`), профиль владельца ~100 модов, `AutoShadow=1, ShadowSeconds=3,
Diagnostics=1`, `-Cycle -WakeEnter`.

## G-205a — первая попытка: PARTIAL/BLOCKED (hidden HUD not ready, не product FAIL)

- Workdir `pda_matrix_UE4SS_a1_s3_d1_20261225-021749`; Phase `timeout`
  (223,0 с; ready 30,8 с; fromReady 192,2 с; keys 12).
- Лог: `PDA Native Core 1.2 Alpha 3`, `PDA_ADAPTER=UE4SS`,
  `PDA_DISCOVERY_OK`, 3 `PDA_REFLECT_FUNCTION`, `PDA_CONTEXT_STABLE`
  `since_ready_ms=71781`, `AUTO_QUEUED controller=284826:82261 stable=4`,
  `PDA_ASSET_REGISTRY_OK/PATH_OK/LOADED`, `PDA_PREWARM_OK 364246:107454`
  (`PDA_PERF prewarm ms=485 since_ready_ms=72391`).
- `PDA_SHADOW_DEFER hud_not_ready count=0 cap=0 first_id=0xFFFFFFFF fg=0` →
  `PDA_SHADOW_TIMEOUT`; `OpenViews` оставался пуст (hidden HUD не поднялся),
  shadow не начался. 0 конфликтов/ошибок Lua/AOB/ACCESS/Crash; `PDA_DIAG` 36.
- Окружение/сейвы восстановлены (`GOGSavesRestored=true`,
  `PreExistingRestored=true`, runtime Alpha2 test1 восстановлен). Не FAIL
  продукта; известное ограничение hidden harness/окружения (как baseline 1.1
  G-204a/a2).

## G-205b — повторная попытка: PASS базового hidden-цикла

- Workdir `pda_matrix_UE4SS_a1_s3_d1_20261225-022203`; `Phase=cycle_done`,
  elapsed **208,6 с** (ready 39,9 с; fromReady **168,7 с**; keys 11).
- `PDAReady.log` 77 строк: `PDA Native Core 1.2 Alpha 3`,
  `PDA_ADAPTER=UE4SS`, `PDA_DISCOVERY_OK`, 3 `PDA_REFLECT_FUNCTION`,
  `PDA_CONTEXT_STABLE manager=37709:1605` `since_ready_ms=64469`,
  `AUTO_QUEUED controller=284826:82261 stable=4`, `PDA_ASSET_REGISTRY_OK/PATH_OK/
  LOADED`, `PDA_PREWARM_OK 363348:107563` (`PDA_PERF prewarm ms=390
  since_ready_ms=64984`), `PDA_SHADOW_DEFER hud_not_ready` (fg=0),
  `SHADOW_BEGIN_3000MS` (`PDA_PERF shadow_start since_ready_ms=163188`),
  `SHADOW_MODE_BACKGROUND`, `SHADOW_OPEN_MEMBER 363348:107563`,
  `PDA_SHADOW_ACTIVE`, `SHADOW_RESTORED reason=closed` (`PDA_PERF shadow_end
  ms=3734 since_ready_ms=166922`), `PDA_SHADOW_DONE`.
- `PDA_DIAG` 33, `PDA_DIAG_OPENVIEWS` 1; `PDA_TICK_SLOT_REJECT`=0,
  conflict=0, timeout=0; 0 ошибок Lua/AOB/ACCESS/Crash; 40 CSV-сэмплов
  (WS max 21 195,2 МБ, private max 15 577,1 МБ; hidden, не производительность).
- FMTX/FJStart в теневом окне построили страницы (`cells: 196 built`,
  `page 'My Faction' built`), затем `PDA closed - display kept (no rebuild
  needed)`.
- Окружение/сейвы восстановлены (`GOGSavesRestored=true`,
  `PreExistingRestored=true`, `RuntimeClean=true`, runtime Alpha2 test1
  восстановлен).

## Статус и ограничения

- Это **GAME-PASS только базового hidden-цикла Alpha 3**; целевые сценарии
  Alpha 3 (respawn/смена контроллера PDAR-027, D0+смена мира PDAR-022,
  `PDA_SHADOW_SKIP real_open` prewindow PDAR-023, Steam/ASI), soak,
  производительность/память и видимый A/B PDAR-030 — NOT RUN/BLOCKED.
- PDAR-027/028/029/031/032/033 не CLOSED/не подтверждены владельцем; D04
  Alpha 3 + addendum (PASS WITH CONDITIONS) ожидают принятия владельцем.
- Runtime `643ab12` не публиковался; последний публичный тест-кандидат —
  Alpha 2 test1 `cc53fc7`; баллы 81/100 (81%) без изменений.
