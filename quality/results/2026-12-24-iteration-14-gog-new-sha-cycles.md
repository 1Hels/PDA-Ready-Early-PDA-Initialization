# Отчёт итерации 14 — GOG hidden-циклы dev-SHA `173ef9f` (UE4SS и ASI)

**Дата:** 2026-12-24
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветка:** `dev/1.2`
**Проверенный dev-SHA:** `173ef9fb3a48edf0baf119f88a006dbf49e0a79b`
(коммиты `994e4a5`, `a9b7de7`, `173ef9f`)
**Проверенный игровой runtime-артефакт прошлого кандидата:** `2bf5cd2…`
(не изменялся; его доказательства остаются привязанными к нему)
**Стадия:** 3/7 (полностью завершены 2/7)
**Взвешенный прогресс:** **78/100 (78%) — без изменения**; веса не менялись.
**Рекомендуемый уровень размышлений:** high
**ID задач:** `PDA-WI-009` (D04-остаток P3), `PDA-WI-008b`
(дополнительное игровое доказательство нового dev-SHA; без баллов).

## 1. Постановка

- **Цель:** проверить в реальной игре (GOG 2.1.0, hidden desktop, TurnQueue
  v2) новый dev-SHA `173ef9f` с исправлениями D04-остатка P3: атомарная
  построчная запись `PDAReady.log` (`PDAR-015`), канонический Lua fallback
  без traversal (`PDAR-016`), stack protector/self-contained canary
  (`PDAR-011`).
- **Допустимые изменения:** staging/бэкап/восстановление GOG-установки в
  эксклюзивном слоте `turn.lock`; артефакт — внутренний CI-артефакт
  `173ef9f` (не релиз, не новый публичный кандидат). Runtime-артефакты
  `2bf5cd2` и релизные теги не менялись.
- **Критерий проверки:** полный теневой цикл `AutoShadow=1, ShadowSeconds=3,
  Diagnostics=1`, отсутствие ошибок Lua/AOB/reflection/SNAPSHOT/
  ACCESS_VIOLATION, целостные строки лога, восстановление сохранений и
  окружения; неудачные попытки harness сохранять отдельно.

## 2. Результаты GOG 2.1.0 hidden-desktop

### 2.1. G-107a — UE4SS: PASS (GAME-PASS для сценария)

- **Артефакт:** внутренний CI-артефакт UE4SS stage ZIP `173ef9f`, SHA256
  `9707a6c6180b4be3d7feb5cc0025d66d9e4fb5a9af2e3b65afd9d156319df882`
  (35 208 Б; artifact 17750075910), `PDANativeCore.dll` 61 440 Б
  `53e20d4a…519d14`, `main.lua` 3 714 Б `3f447e48…91fb02`.
- **Условия:** GOG 2.1.0, UE4SS 3.0.1 Beta #0, hidden desktop, `turn.lock`,
  полный локальный 13-модовый профиль + `PDALifecycleProbe`,
  `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-WakeEnter` (Space),
  mode cycle; workdir `pda_matrix_UE4SS_a1_s3_d1_20261224-111739`.
- **Итог:** `cycle_done`, 124,5 с (ready 20,7 с, fromReady 103,8 с,
  `keys_rounds=6`); `PDAReady.log` 62 строки, все `CRLF` (`BareLF=0`,
  `NUL=0`); `PDA_ADAPTER=UE4SS`, `PDA_DISCOVERY_OK`, 3
  `PDA_REFLECT_FUNCTION`, `PDA_ASSET_REGISTRY_OK/PATH_OK/LOADED`,
  `PDA_CONTEXT_STABLE`, `AUTO_QUEUED`, `PDA_PREWARM_OK` →
  `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_BACKGROUND` → `SHADOW_OPEN_MEMBER` →
  `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`;
  `PDA_DIAG` 21, `PDA_DIAG_OPENVIEWS` 2; 0 reject/timeout/conflict/
  исключений. `UE4SS.log`: 3 строки `[PDA] Native console command bridged`
  (`PDAShadowTest`, `PDAShadowTest5`, `PDAShadowAbort`), 0 `Ref was not
  function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/
  `ACCESS_VIOLATION`. Сохранения изменились и восстановлены из pre-test
  backup (`GOGSavesRestored=true`), `SaveCfgUnchanged/S2AeRestored/
  ModsTxtRestored/UeLogRestored/PdaLogRemoved/RuntimeClean=true`,
  `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`,
  `other_stalker_seen=false`; 24 CSV-сэмпла (private 14 875 / пик
  15 975,8 МБ; WS 20 184,9 / пик 21 125,2 МБ; hidden, не
  производительность).
- **Значение:** подтверждает `PDAR-015` (целостные строки лога),
  `PDAR-016` (канонический Lua-путь в реальном UE4SS) и `PDAR-011`
  (SSP/cookie) в реальном GOG/UE4SS-сценарии.

### 2.2. G-107b — ASI: PASS (GAME-PASS для сценария)

- **Артефакт:** внутренний CI-артефакт ASI stage ZIP `173ef9f`, SHA256
  `d96775feebc0a29e7bf4fea4ff0874627edc682843c301fbe36b9b6d43877916`
  (33 107 Б; artifact 17749668562), `PDANativeCore.dll` 61 440 Б
  `53e20d4a…519d14` (байт-идентичен UE4SS), `PDAReadyASI.asi` 4 096 Б
  `f2aa6ea0…6caa70`.
- **Условия:** GOG 2.1.0, hidden desktop, `turn.lock`, штатный ASI-загрузчик
  GOG (`dsound.dll`, Ultimate ASI Loader x64), полный локальный 13-модовый
  профиль, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-WakeEnter`
  (Space), mode cycle; workdir
  `pda_matrix_ASI_a1_s3_d1_20261224-112950`.
- **Итог:** `cycle_done`, 130,8 с (ready 23,5 с, fromReady 107,3 с,
  `keys_rounds=7`); `PDAReady.log` 64 строки, все `CRLF` (`BareLF=0`,
  `NUL=0`), `PDA_ADAPTER=ASI`, `PDA_DISCOVERY_OK`, 3
  `PDA_REFLECT_FUNCTION`, `PDA_ASSET_REGISTRY_OK/PATH_OK/LOADED`,
  `PDA_CONTEXT_STABLE`, `AUTO_QUEUED`, `PDA_PREWARM_OK` →
  `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_BACKGROUND` → `SHADOW_OPEN_MEMBER` →
  `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`;
  `PDA_DIAG` 22, `PDA_DIAG_OPENVIEWS` 2; 0 reject/timeout/conflict/
  исключений; ошибок `UE4SS.log` 0 (ASI-мост команд не используется,
  `bridge_lines=[]` ожидаемо). Сохранения изменились и восстановлены
  (`GOGSavesRestored=true`), `SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/
  UeLogRestored/PdaLogRemoved/RuntimeClean=true`, `Leftovers=[]`,
  `CleanupErrors=[]`, `GameAlive=false`, `other_stalker_seen=false`; 25 CSV
  (private 14 917,7 / пик 15 961,5 МБ; WS 18 831,9 / пик 19 773 МБ).
- **Значение:** подтверждает `PDAR-015` (лог) и `PDAR-011` (SSP/cookie) для
  ASI/GOG-сценария; Lua-ветка `PDAR-016` относится только к UE4SS.

### 2.3. G-107a-fail — ошибка harness (не продукт), не зачтена

- Попытка `pda_matrix_UE4SS_a1_s3_d1_20261224-111621` с тем же артефактом
  `173ef9f`, но без `-WakeEnter`: ядро/мост стартовали (`PDA_READY` 35,1 с,
  3 `PDA_REFLECT_FUNCTION`, 3 строки моста, 26 строк лога, 0 ошибок
  Lua/AOB/reflection), однако старый harness `pda_matrix_wake2.ps1` в
  ветке P/P/Esc/Esc передал массив `System.Object[]` в `PostKey` (строка
  246) до загрузки мира; `Phase=error`.
- Не зачтена как игровой PASS; окружение полностью восстановлено
  (`GOGSavesRestored/SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/
  UeLogRestored/PdaLogRemoved/RuntimeClean=true`, `Leftovers=[]`,
  `GameAlive=false`, `CleanupErrors` содержит только ошибку harness).
  Повтор с `-WakeEnter` — G-107a PASS.

## 3. Восстановление и ограничения

- После обоих прогонов проверено: `turn.lock` освобождён (`status=idle`,
  `Stalker2*` процессов 0), GOG `PDANativeCore.dll`/`PDAReadyASI.asi`/
  `PDAShadowConfig.txt`/`PDAReady.log`/`ue4ss\Mods\PDALifecycleProbe`
  отсутствуют, `mods.txt` не содержит `PDALifecycleProbe`, backup-файлов
  `*pda_test_bak*` нет; сохранения/конфиги/логи восстановлены.
- Прогоны — короткие hidden-циклы (~2 минуты) на полном локальном
  13-модовом профиле GOG; это не 2ч+ soak, не Steam-проверка и не
  производительность (hidden desktop). `2bf5cd2` и его прежние soak/матрица
  остаются доказательствами для `2bf5cd2`, не для `173ef9f`.

## 4. Статусы, баллы и что осталось

- `PDAR-011`, `PDAR-015`, `PDAR-016` — **FIXED-SOURCE; HOST-PASS (CI +
  Windows host-load); GAME-PASS для GOG hidden сценария (UE4SS G-107a,
  ASI G-107b); не CLOSED** до независимой D04-дельта-ревизии нового SHA и,
  для полного игрового статуса, Steam/soak/матрицы нового SHA.
- `PDAR-001` — **OPEN/P1** (исходный 101-модовый профиль ESR-076,
  собственный REPRO/root cause 1.1, Steam hidden/101/полная матрица/Steam
  soak — NOT RUN/BLOCKED).
- **Баллы:** без изменений — **78/100 (78%)**; веса не менялись; стадия
  3/7, полностью завершены 2/7. B6 19/20 (остался 101-модовый профиль),
  B7 1/5 (релизная упаковка/документация prerelease, публичные URL,
  финальные ворота и явное одобрение владельца не выполнены).
- Публичный релиз/Nexus/prerelease не выпускались; `173ef9f` — внутренний
  dev-SHA/CI-артефакт, не рекомендован как релизный кандидат до
  независимой ревизии и последующих ворот.

## 5. Следующий шаг

1. Назначить независимую D04-дельта-ревизию `2bf5cd2..173ef9f` (другим
   агентом/моделью) по `PDAR-011/015/016`; при замечаниях — исправить и
   повторить CI + затронутые GOG-циклы.
2. После принятия — при необходимости Steam 2.1.5/2ч+ soak/матрица нового
   SHA; только затем выносить новый runtime-кандидат.
3. Независимо продолжать PDAR-001 при появлении исходного 101-модового
   профиля/материалов ESR-076.
