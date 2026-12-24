# Отчёт итерации 10 — короткий пост-простойный контроль и финальный 2ч+ soak `2bf5cd2`

**Дата:** 2026-12-24
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветка:** `dev/1.2`
**Проверенный runtime SHA:** `2bf5cd2b0abbbd0d8ce8e51f9be71eb4ded95d1d`
**Стадия:** 3/7 (полностью завершены 2/7)
**Взвешенный прогресс:** **77/100 (77%)** — +1 B6 (`PDA-WI-008b` 14→15/16;
B6 18→19/20) за финальный 2ч+ soak на точном SHA; G-106n — дополнительный
PASS без баллов. Инженерная оценка по `quality/WORK_PROGRESS.md`, не
разрешение на релиз.
**Рекомендуемый уровень размышлений:** high
**ID задач:** `PDA-WI-008b` (B6, +1), `PDA-WI-005b`/`PDA-WI-008b`
(дополнительное доказательство G-106n).

## 1. Артефакты и окружение

- **Артефакт:** `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-2bf5cd2\PDA-Ready-1.2-Alpha1-UE4SS-stage.zip`,
  39 775 байт, SHA256 `99bdb7c03362d69c961f08d3ebc294e3b102931e653839a1c83cd222eacfd90b`.
- Общее нативное ядро `PDANativeCore.dll` 76 800 байт, SHA256
  `d1c74f5f014ce3b3383666c44a2239634d172249b1331bcfb2c1ecf4d896cbee`;
  тонкий `main.lua` SHA256
  `2d7290d52d5d395f366810717d14305e4867886b7af272ef6b51df931198278d`.
- **Игра:** GOG 2.1.0 (`D:\Program Files (x86)\STALKER 2 Heart of Chornobyl`),
  UE4SS 3.0.1 Beta #0, hidden-desktop слот TurnQueue v2 (`OpenCode-PDA`),
  полный локальный 13-модовый профиль + `PDALifecycleProbe`.
- **Документация:** docs-коммит `e6db4df1fa32eecf3d6159ba7eacc0f83adee2f4`
  (G-106n), CI push [51500380518](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51500380518) — success;
  docs-коммит `9ca663d41f13d78ba14e197236adde209f4e6aaa` (G-106o),
  CI push [51518135130](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51518135130) — success;
  повторное наблюдение PDAR-001 добавлено в Issue #1:
  https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/1#issuecomment-8022093528
  (статус OPEN/P1 не изменён).
- **Хранение:** проверенные артефакты и `source-snapshot` находятся в
  `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-2bf5cd2\`;
  старые версии — в `archives\PDA-Development-History\`.

## 2. G-106n — короткий пост-простойный контроль закрытия/контекста

- **Сценарий:** GOG 2.1.0 hidden-desktop, UE4SS 3.0.1, `2bf5cd2`, полный
  локальный профиль + `PDALifecycleProbe`, `AutoShadow=0, ShadowSeconds=3,
  Diagnostics=1`; 2 цикла открыть/закрыть КПК до простоя, простой 240,3 с,
  2 цикла после. Workdir:
  `C:\Users\РусланПК\AppData\Local\Temp\opencode\pda_diagidle_UE4SS_a0_s3_d1_20261224-041553`.
- **Результат:** `Phase=completed`, 840,1 с (от `PDA_READY` 818,3 с),
  `pre_cycles=2`, `post_cycles=2`, `PDA_DIAG_VIEW OPEN/CLOSE` 4/4,
  `NEW=1`, `GONE=0`, один экземпляр. После простоя открытие подтвердилось с
  5-й P-попытки (`OPEN` t_s=790), закрытие подтверждено (`CLOSE` t_s=797 и
  818), `post_context_stable=true` (последний `PDA_DIAG state=0 scan=1
  live=1 stable=11`), `PDA_DIAG` 163, 159 CSV-сэмплов.
- **Ошибки/окружение:** 0 ошибок Lua/AOB/`ACCESS_VIOLATION`, 0 новых
  каталогов `Crashes`, `other_stalker_seen=false`; `GOGSavesRestored`,
  `SaveCfgUnchanged`, `S2AeRestored`, `ModsTxtRestored`, `UeLogRestored`,
  `PdaLogRemoved`, `RuntimeClean` = true; `Leftovers=[]`,
  `CleanupErrors=[]`, `GameAlive=false`.
- **Ограничение harness (не продукт):** первый автоматический wake
  `P,P,Esc,Esc` в 04:17:37 был до готовности S2AE и мир не загрузил
  (S2AE-маркер 04:18:38); wake повторён вручную в 04:22:35; после загрузки
  мира первый зонд закрыл оставшийся реальный КПК, далее чистые 2+2 цикла.
  Предшествующий запуск 04:04:20 остановлен до готовности UI, не зачтён;
  окружение восстановлено. Баллы за G-106n не начислялись.

## 3. G-106o — финальный 2ч+ soak на `2bf5cd2`

- **Сценарий:** GOG 2.1.0 hidden-desktop, UE4SS 3.0.1, `2bf5cd2`, полный
  локальный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=1,
  ShadowSeconds=3, Diagnostics=1`, 7200 с после `PDA_READY`. Workdir:
  `C:\Users\РусланПК\AppData\Local\Temp\opencode\pda_soak2_UE4SS_a1_s3_d1_20261224-062304`.
- **Загрузка и старт:** `READY_AT` 22,9 с; `WORLD_LOADED` 74,1 с (FJSTART
  `player found`/`page 'My Faction' built`); HUD разбужен одним `Space`
  (`HUD_WAKE round=1`, 106,6 с); `S2AE_READY` 170,5 с (wake-раунды не
  потребовались). Это реальный загруженный мир, а не титульный экран.
- **Цикл после загрузки мира:** `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` →
  `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`
  (`shadow_done_after_world=true`); 1 транзиентный `PDA_TICK_SLOT_REJECT
  count=0 last=255` пережит; 0 `PDA_PREWARM_REJECT`, конфликтов, таймаутов.
- **Длительность/метрики:** **7200,2 с после `PDA_READY`** (7223,1 с всего),
  процесс жив; **1349 CSV-сэмплов**. После загрузки (fromReady ≥180 с, 1310
  сэмплов): private 14 470,8→14 901,6 МБ (мин 14 462,9, пик 15 142,8), WS
  20 116,3→18 286,2 МБ (мин 18 234,3, пик 20 134,0), 190–193 threads /
  9077–9184 handles. По всему прогону пик private 15 781,8 МБ / WS
  20 986,6 МБ (включая старт/загрузку); признаков утечки/падений нет.
- **Логи/стабильность:** `PDA_DIAG` 1432; `UE4SS.log` 133 350 байт, 0
  `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/
  AOB/`ACCESS_VIOLATION`; 0 новых каталогов `Crashes`;
  `other_stalker_seen=false`; FMTX 119 heartbeat: 118 `source game` + 1
  стартовый `source none`, все 119 `PDA closed`. Наблюдались 5 кратковременных
  `PDA_DIAG_OPENVIEWS count=2` с другим объектом (id `430442:147577`) без
  `PDA_DIAG_VIEW` OPEN/CLOSE и без конфликтов/таймаутов; это не дефект ESR.
- **Окружение:** при cleanup манифест сохранений отличался и **восстановлен
  из pre-test backup**; итог `GOGSavesRestored=true`,
  `SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/UeLogRestored/PdaLogRemoved/
  RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`.
  Исходные сохранения/конфиги/логи GOG восстановлены; runtime и тестовый мод
  удалены.

### 3.1 Неудачные попытки harness (сохранены, не зачтены)

1. `…20261224-043537` (короткий `-Cycle`, `AutoShadow=1`): после загрузки мира
   без HUD wake ядро корректно `PDA_SHADOW_DEFER hud_not_ready` →
   многократные `PDA_TICK_SLOT_REJECT` → `PDA_SHADOW_TIMEOUT`; окружение
   восстановлено. Ограничение harness, не дефект ESR.
2. `…20261224-044029` (короткий `-Cycle` после добавления HUD wake):
   **PASS** `cycle_done` 109,4 с, `world_loaded=true`,
   `shadow_done_after_world=true`, 0 ошибок — проверка harness перед soak.
3. `…20261224-044247` (2ч soak, попытка 1): исключение PowerShell при чтении
   `PDAReady.log` (`Get-Content -Raw` вернул массив) на 4987,7 с (~83 мин),
   `Phase=error`; 938 CSV-сэмплов; окружение восстановлено. Не зачтён.
4. `…20261224-061314` (2ч soak, попытка 2): `ready_timeout` 300 с из-за
   конфликта разделения при `File.ReadAllText` (не читал живой лог);
   окружение восстановлено. Не зачтён.
5. `…20261224-062304` (попытка 3, после FileStream/FileShare.ReadWrite):
   **PASS**, см. раздел 3.

## 4. Итог, баллы и оставшиеся блокеры

- **Итог:** G-106n PASS; G-106o PASS (финальный 2ч+ soak на точном SHA
  `2bf5cd2`, мир загружен, цикл closed, 0 ошибок/падений/утечек, окружение
  восстановлено).
- **Баллы:** +1 B6 (`PDA-WI-008b` 14→15/16; B6 18→19/20; итого 76→**77/100**).
  G-106n без баллов; веса не менялись; стадия 3/7, завершено 2/7.
- **Остаются/блокеры:** исходный 101-модовый профиль ESR-076 (внешний
  материал владельца/ESR — BLOCKED, 1 балл B6); принятие D04-отчёта/условий
  владельцем и остаточные P3 PDAR-011/015/016 (B7 = 0); Steam full matrix/
  101-профиль/Steam soak — NOT RUN/BLOCKED; собственный REPRO негативного
  контроля 1.1 и root cause — не выполнены; PDAR-001 остаётся **OPEN/P1**
  (Issue #1 открыт). Релиз/Nexus/prerelease не публиковались; артефакты — в
  `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-2bf5cd2\`.
- **Следующий фокус аудита:** решение владельца по D04/условиям и материалам
  101-модового профиля ESR-076; при необходимости — Steam hidden/полная
  матрица; финальные ворота релиза только после явного одобрения владельца.
