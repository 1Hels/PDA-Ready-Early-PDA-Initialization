# Отчёт итерации 5 — матрица конфигураций ASI/UE4SS на `de3b6ba`, подтверждение `PDA_PREWARM_DEFER` и блокер 2ч soak

**Дата:** 2026-12-23
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветка:** `dev/1.2`
**Проверенный код:** `de3b6bac83959f87c6193813a20e1402746cd76c` (изменений runtime-кода в итерации 5 нет)
**Стадия:** 3/7 (единое нативное ядро + ASI/UE4SS), частично; 2/7 завершены.
**Взвешенный прогресс:** **68/100 (68%)** — было 67/100 (+1: B6 +1). Инженерная
оценка по `quality/WORK_PROGRESS.md`, не разрешение на релиз.
**Рекомендуемый уровень размышлений:** high
**ID задач:** `PDA-WI-004b`, `PDA-WI-005b`, `PDA-WI-008b`.

## 1. Указание владельца и схема прогонов

- По указанию владельца от 2026-12-23 DeskDive сегодня **не используется**;
  проверки выполнены старой скрытой схемой через скрипты
  (`pda_matrix_run.ps1`, временный локальный harness, без входа на видимый
  рабочий стол).
- Правило `AGENTS.md` о DeskDive для будущих видимых проверок не изменялось;
  видимые прогоны в этой итерации не выполнялись.
- Среда: GOG 2.1.0 (`Stalker2-Win64-Shipping.exe` 174 852 656 байт SHA256
  `97801ec2…`), UE4SS 3.0.1 Beta #0 (`c253d5…`), hidden-desktop,
  CI-артефакты `de3b6ba` (UE4SS ZIP SHA256 `8bf2227b…`, ASI ZIP SHA256
  `f5ba6bb0…`). Все прогоны — с резервным копированием/восстановлением
  сохранений, `S2AE.cfg`, `mods.txt`, `UE4SS.log`.
- В G-104f–h/j использован полный локальный 13-модовый профиль (включая
  `NoTutorialTab`, `RIP`, `ZoneMessages`, `ZoneRanking`, `ExpSystemRanks`);
  для UE4SS добавлялся `PDALifecycleProbe : 1`, для ASI — оригинальный
  `mods.txt` без `PDALifecycleProbe`.
- **Внешняя параллельная активность:** во время прогонов работал
  `Stalker2-Win64-Shipping.exe` из другой установки
  (`...-vanila for codex`, другой `UserDir`, другой агент/задача), поэтому
  поля `other_stalker_seen=true` и метрики памяти/производительности этих
  прогонов помечены **загрязнёнными/INVALID**; функциональные результаты
  конфигураций и восстановление окружения это не отменяет.

## 2. Новые игровые проверки (GOG 2.1.0, hidden-desktop, реальная игра)

| ID/прогон | Редакция/артефакт | Конфигурация | Результат |
|---|---|---|---|
| G-104f | UE4SS, ZIP `8bf2227b…` | полный профиль; `AutoShadow=1, ShadowSeconds=5, Diagnostics=0`; `-Cycle` | **PASS (GAME-PASS для сценария)**: `AUTO_QUEUED` → `PDA_TICK_SLOT_REJECT count=0 last=255` → **`PDA_PREWARM_DEFER schedule_reject`** → `PDA_PREWARM_OK` → `SHADOW_BEGIN_5000MS` → `SHADOW_MODE_BACKGROUND` → `SHADOW_OPEN_MEMBER` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `PDA_DIAG` 0; 0 ошибок Lua/AOB; 174,2 с (от `PDA_READY` 158,1 с), 8 раундов имитации ввода до окна; восстановлено |
| G-104g | ASI, ZIP `f5ba6bb0…` | полный профиль; `AutoShadow=1, ShadowSeconds=5, Diagnostics=1`; `-Cycle` | **PASS**: `PDA_ADAPTER=ASI`, 3 `PDA_REFLECT_FUNCTION`, `PDA_PREWARM_OK` → `SHADOW_BEGIN_5000MS` → `SHADOW_MODE_BACKGROUND` → `SHADOW_OPEN_MEMBER` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `PDA_DIAG` 23; 0 ошибок Lua/AOB; 119,7 с (от ready 114,4 с); восстановлено |
| G-104h | ASI, ZIP `f5ba6bb0…` | полный профиль; `AutoShadow=1, ShadowSeconds=3, Diagnostics=0`; `-Cycle` | **PASS**: `PDA_ADAPTER=ASI`, `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_BACKGROUND` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; 11 транзиентных `PDA_TICK_SLOT_REJECT count=0 last=255` в `WAIT_START` пережиты повтором (0 `PDA_PREWARM_REJECT`); `PDA_DIAG` 0; 0 ошибок Lua/AOB; 167,3 с; восстановлено |
| G-104i | UE4SS, ZIP `8bf2227b…` | `AutoShadow=0, ShadowSeconds=5, Diagnostics=1`; 30 с после `PDA_READY` | **PASS (smoke no-write)**: `PDA_ADAPTER=UE4SS`, `PDA_AUTO_DISABLED`, `PDA_PREWARM_OK=0`, `PDA_SHADOW_ACTIVE=0`, `SHADOW_BEGIN=0`, `PDA_DIAG` 7, 0 ошибок Lua/AOB; 54,8 с; восстановлено |
| G-104j | ASI, ZIP `f5ba6bb0…` | `AutoShadow=0, ShadowSeconds=5, Diagnostics=1`; 30 с после `PDA_READY` | **PASS (smoke no-write)**: `PDA_ADAPTER=ASI`, `PDA_AUTO_DISABLED`, `PDA_PREWARM_OK=0`, `PDA_SHADOW_ACTIVE=0`, `PDA_DIAG` 7, 0 ошибок Lua/AOB; 35,8 с; восстановлено |

### Подтверждение PDAR-002 (устойчивость планировщика)

- G-104f — **первое игровое подтверждение именно ветки исправления**:
  в состоянии `PREWARM` зафиксировано `PDA_TICK_SLOT_REJECT count=0 last=255`,
  затем `PDA_PREWARM_DEFER schedule_reject`, после чего повтор привёл к
  `PDA_PREWARM_OK` и полному теневому циклу `5 с` без конфликтов.
- G-104h/G-105b дополнительно подтверждают, что транзиентные отказы поиска
  слота в `WAIT_START` переживаются повтором и не приводят к отказу цикла.
- Issue #2 остаётся закрытым; в Issue #2 и `quality/DEFECT_REGISTER.md`
  добавлено наблюдение G-104f.

### Восстановление окружения

Во всех G-104f–j в summary: `GOGSavesRestored=true`, `SaveCfgUnchanged=true`,
`S2AeRestored=true`, `ModsTxtRestored=true`, `UeLogRestored=true`,
`PdaLogRemoved=true`, `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`.
Поле `GameAlive=true` в summary матричного harness оказалось ложноположительным
(гонка/остаточная запись CIM); внешняя проверка после серии:
`own_gog_procs=0`, `PDANativeCore.dll`/`PDAReadyASI.asi`/`PDAShadowConfig.txt`/
`PDAReady.log`/`PDALifecycleProbe` отсутствуют, `mods.txt` без
`PDALifecycleProbe`, `UE4SS.log` 112 663 байта, `PDA-Shadow-1.1-RC1.log`
102 046 байт, `GOG\SaveGames` 45 файлов / 149 053 983 байта,
`SaveGames` 3 файла / 6 677 байт.

## 3. Покрытие матрицы конфигураций на `de3b6ba`

| Редакция | `AutoShadow=1` | `AutoShadow=0` |
|---|---|---|
| UE4SS | `ShadowSeconds=3, Diagnostics=1` — G-104d PASS; `ShadowSeconds=5, Diagnostics=0` — G-104f PASS | `ShadowSeconds=5, Diagnostics=1` — G-104e (ручные команды), G-104i (30 с no-write) PASS |
| ASI | `ShadowSeconds=5, Diagnostics=1` — G-104g PASS; `ShadowSeconds=3, Diagnostics=0` — G-104h PASS | `ShadowSeconds=5, Diagnostics=1` — G-104j PASS |

Матрица **не исчерпана** (все 16 комбинаций `edition × AutoShadow ×
ShadowSeconds × Diagnostics` не прогонялись): не проверены, в частности,
UE4SS `3/0`, `5/1` при `AutoShadow=1` и ASI/UE4SS `AutoShadow=0` с
`Diagnostics=0` и остальные сочетания; это остаётся в `quality/TEST_MATRIX.md`
как PARTIAL.

## 4. Блокер 2ч+ soak и метрик

- Запуск 2ч+ soak (7200 с) на полном профиле **не выполнен**: во время
  проверки работал параллельный `Stalker2-Win64-Shipping.exe` из другой
  установки (`...-vanila for codex`, ~8 ГБ private на 02:25), свободной
  физической памяти было ~5,2 ГБ при 31,7 ГБ всего. Это одновременно нарушает
  требование отсутствия параллельного рендера/чистых метрик и создаёт риск
  OOM/недостоверности прогона.
- Более ранний позитивный контроль G-105b (`de3b6ba`, полный локальный профиль,
  540 с, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`) остаётся в силе;
  540 с не заменяют 7200 с.
- Steam 2.1.5 hidden-desktop/UE4SS остаётся BLOCKED (нужен видимый прогон или
  решение владельца; DeskDive сегодня не используется).

## 5. Итог и следующий шаг

- **Баллы:** 67/100 → **68/100 (+1)**: B6 +1 (WI-008b 9/16: дополнительные
  конфигурации ASI/UE4SS на `de3b6ba`, подтверждение `PDA_PREWARM_DEFER` на
  полном профиле); веса не менялись.
- **PDAR-001:** OPEN/P1; 2ч+ soak, Steam и исходный 101-модовый профиль
  ESR-076 не выполнены.
- **Независимая security-ревизия:** `SKIPPED до новых распоряжений владельца`.
- **Релиз/Nexus/prerelease:** не публиковались.
- **Следующая контрольная точка:** дождаться освобождения машины от чужих
  игровых процессов (либо выделенного окна), выполнить чистый 2ч+ soak на
  `de3b6ba`/следующем SHA с полным профилем и метриками, затем закрыть
  оставшиеся комбинации матрицы и Steam-проверку.
