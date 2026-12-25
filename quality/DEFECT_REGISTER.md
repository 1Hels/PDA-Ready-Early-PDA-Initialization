# Реестр дефектов / Defect register — PDA Ready — Early PDA Initialization

Все записи только дополняются; закрытие возможно только после выполнения
критерия закрытия из `quality/ACCEPTANCE.md`. Сырые пользовательские логи,
сохранения, персональные данные и адреса памяти в публичный репозиторий не
попадают.

---

## PDAR-001 — Падения `UE4SS.dll` и Lua-ошибки при включённом `PDALifecycleProbe` 1.1 RC1 в мультимодовых UE4SS-профилях

| Поле | Значение |
|---|---|
| **ID** | PDAR-001 |
| **Статус** | **CLOSED (2026-12-24, решение/waiver владельца)**; ранее `REPRO` (внешнее воспроизведение по ESR-076; собственное воспроизведение 1.1 не воспроизводилось) — подробности и ограничения ниже |
| **Приоритет** | P1 (стабильность/падение игры в сочетании с другими UE4SS-модами; обычное использование затронуто) |
| **Дата регистрации** | 2026-12-22 |
| **Источник** | Материалы владельца: baseline 1.1 RC1 + read-only отчёт `ExpSystemRanks/quality/results/2026-12-17-ESR-076-diagnostic-pda-shadow-and-reduced-soak.md` (ESR-076 / Issue #28, обновления 2026-12-18) |
| **Затронутая версия** | PDA Shadow Open **1.1 RC1** (`PDALifecycleProbe 1.1-RC1-1Hels`), архив SHA256 `ab5956d8de8d9540579300a12ad2d3f05539c838c255ed1a34c612be4db6e0c7`; `main.lua` SHA256 `12c8c2e3b379fff8884f501971c3650a110013b53d2ff0354c3fe9415d107ba7`, `PDAWarm.dll` SHA256 `2fee4e8400aa9db014a4262241cd78f111d27ea319c2d0493e3178f7f4e0b4c8`. Возможно также влияет на 1.0 RC1 (тот же Lua, другой DLL). |
| **Окружение** | Windows, S.T.A.L.K.E.R. 2 GOG 2.1.0 (`D:\Program Files (x86)\STALKER 2 Heart of Chornobyl`), UE4SS v3.0.1 Beta #0 (`UE4SS.dll` SHA256 `c253d52bda795bc9f76181045d9182c5b5851697ea5cf8ddde552bf65c124c72`), hidden-desktop запуск, сторонний набор UE4SS-модов (включая `NoTutorialTab`, `RIP`, `ZoneMessages`, `ZoneRanking`, `DLFR`, `LiveFactionTab`, `FactionLife`, `MoreQuickSlots`, `InventoryTabs`), внешнее ядро ESR 2.6.1 BT17 (ASI) для контекста диагностики |
| **Симптомы (наблюдаемые в ESR-076)** | • `ACCESS_VIOLATION`, верхний кадр `UE4SS.dll`, 31–36 кадров UE4SS, без кадров ESR core/ASI.<br>• В `UE4SS.log`: `[Lua::Registry::get_function_ref] Ref was not function`, `PDA-LIFE SNAPSHOT_ERROR ... main.lua:27: attempt to concatenate a function value`, `PDALifecycleProbe\Scripts\main.lua:493: attempt to call a table value (for iterator 'for iterator')`, `[Lua::call_function] lua_pcall returned LUA_ERRRUN`.<br>• Падения только в профилях с включённым `PDALifecycleProbe`; без него 2-часовой прогон 100/101 прошёл без ошибок UE4SS. |
| **Ожидаемое поведение** | Мод работает в обычных мультимодовых UE4SS-профилях (в т.ч. с `NoTutorialTab`) без падений игры, без `ACCESS_VIOLATION` в `UE4SS.dll` и без Lua-ошибок `Ref was not function`/`main.lua` в течение длительных сессий. |
| **Фактическое поведение** | Внешние диагностические прогоны 2026-12-17/18 показали падения `UE4SS.dll` и Lua-ошибки при включённом моде; изолированный прогон только с `PDAShadow` 720 с выжил, но в сочетании с `NoTutorialTab` и другими модами зафиксированы падения и ошибки. Причина не локализована до конкретной функции. |
| **Условия/шаги воспроизведения (по внешнему отчёту)** | 1. GOG 2.1.0 + UE4SS v3.0.1 Beta #0 с профилем сторонних модов.<br>2. Включить `PDALifecycleProbe` версии 1.1 RC1 (`enabled.txt`, `mods.txt`).<br>3. Загрузить сохранение/карту, оставить игру в фоне (hidden desktop) на 12–120 минут.<br>4. Наблюдать `UE4SS.log` и CrashContext (локально).<br>Точный набор и порядок модов см. в ESR-076 T2/T3/T6 и 2-часовом soak. |
| **Доказательства** | Внешний отчёт `C:\Users\РусланПК\Documents\Проект по умолчанию\quality\results\2026-12-17-ESR-076-diagnostic-pda-shadow-and-reduced-soak.md` (только чтение; в этом репозитории не дублируется). Сводка: T2 (NoTutorialTab, PDAShadow, RIP, ZoneMessages, ZoneRanking) — crash 75.282 с; T3 (NoTutorialTab, PDAShadow) — crash 426.412 с + `Ref was not function`; T5 (PDAShadow один) — survived 720.012 с без ошибок; T6 (NoTutorialTab+PDAShadow) — survived 720.019 с, но множественные Lua-ошибки; SOAK2H-NOTUTORIAL-BT17 (все, кроме NoTutorialTab; PDAShadow включён) — crash 356.064 с, `main.lua:493`; R2 без PDAShadow (100/101) — survived 7200.032 с, 0 ошибок UE4SS. |
| **Причина и уверенность** | **Не подтверждена.** Гипотезы: **H1** — нагрузка на Lua-ref/колбэки UE4SS (4 цикла `LoopAsync` 20/25/100/1000 мс, `ExecuteInGameThread`, `NotifyOnNewObject`, `FindAllOf`), усиливающаяся в мультимодовом профиле; **H2** — нативные изменения состояния UI `PDAWarm.dll` 1.1 (в 1.0 DLL 26 624 байта, в 1.1 — 27 648) конфликтуют с UE4SS/другими модами; **H3** — внешняя причина в UE4SS 3.0.1/игре, проявляющаяся только при определённом сочетании модов. Уверенность в корреляции с `PDALifecycleProbe` — средняя/высокая (по внешним данным), в конкретной причине — низкая. |
| **Исправление** | Отсутствует. Требуется восстановление исходников `PDAWarm.dll` (см. `source/README.md`) и исправление по плану `docs/NEXT_VERSION_PLAN.md` (P0-1, P0-2). Runtime-код 1.1 не изменялся. |
| **Регрессионный тест (план)** | Негативный контроль: 1.1 RC1 в сценарии, воспроизводящем падение/ошибки; позитивный контроль: исправленный кандидат в том же сценарии на GOG и Steam с актуальным UE4SS; 2-часовой soak с полным профилем; проверка `UE4SS.log` на отсутствие `Ref was not function`, ошибок `main.lua`, `lua_pcall`, AOB и CrashContext нашего PID. |
| **Попытки/история** | • 2026-12-17 (ESR-076): матрица T0–T6 и 2ч soak; выявлена корреляция с PDA-Shadow, T2/T3/soak — crash, T5 — без ошибок, T6 — Lua-ошибки; SOAK2H-NOPDASHADOW-BT17 помечен INVALID (параллельный процесс).<br>• 2026-12-18 (ESR-076 обновление): PDA-Shadow отключён из профиля; R2 reduced-profile 100/101 — PASS 7200 с; ESR-076/Issue #28 остаётся OPEN/P1.<br>• 2026-12-22 (этот репозиторий): baseline 1.1 проверен (SHA/PE/экспорты), внешние доказательства изучены (read-only), дефект зарегистрирован; собственное воспроизведение/исправление — NOT RUN/BLOCKED до решения владельца. |
| **Критерий закрытия** | Причина подтверждена логами/экспериментом; исправленный кандидат проверен в реальной игре на GOG и Steam (актуальные версии/актуальный UE4SS) с негативным контролем 1.1 и позитивным контролем исправления; длительный soak без падений/Lua-ошибок; результаты привязаны к точному SHA/CI; Issue закрыт только после этого. |
| **GitHub Issue** | [#1](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/1) (открыт, содержит PDAR-001) |
| **Статус на 2026-12-22 (итерация 2)** | OPEN (`REPRO` по внешним данным; собственное воспроизведение/исправление NOT RUN). В 1.2 Alpha 1 (clean-room единое ядро + тонкий Lua) Lua-циклы и `FindAllOf` из 1.1 структурно удалены, но это **не является** подтверждением исправления PDAR-001: полный shadow-сценарий в игре и 2ч soak с `NoTutorialTab` ещё не выполнялись. История попыток 2026-12-22: GOG hidden-desktop smoke 1.2 Alpha 1 с `AutoShadow=0` для ASI и UE4SS — PASS только discovery/layout/config/loader (без теневого окна и без PDAR-001 регрессии). |
| **Статус на 2026-12-23 (итерация 4)** | OPEN/P1 (`REPRO` по внешним данным ESR-076). Собственный негативный контроль baseline 1.1 (G-105a) на локальном 13-модовом профиле (включая `NoTutorialTab`) за 540 с **не воспроизвёл** падение/Lua-ошибки: 0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`, 0 новых CrashContext, 1 теневой цикл `SHADOW_CLOSED_RESTORED`; окружение восстановлено. Это ограничивает доказательность локального негативного контроля, но не отменяет внешних REPRO ESR-076. Позитивный контроль 1.2 на `de3b6ba` — см. историю попыток. |
| **История попыток 2026-12-23 (итерация 4)** | • `17a37bf` CI 51166987695/51167222477; `de3b6ba` CI 51172263600/51172492123 — success. • GOG 2.1.0 hidden-desktop `de3b6ba` (UE4SS ZIP `8bf2227b…`): G-104d `AutoShadow=1, ShadowSeconds=3, Diagnostics=1` — `AUTO_QUEUED`→`PDA_PREWARM_OK`→`SHADOW_BEGIN_3000MS`→`PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`, 0 ошибок UE4SS; G-104e `AutoShadow=0`, `PDAShadowTest5`+`PDAShadowAbort` — `SHADOW_RESTORED reason=manual_abort`/`PDA_SHADOW_ABORTED`/`controller_used`/`SHADOW_ABORT_IDLE`; окружение восстановлено. • G-105a baseline 1.1 полный локальный профиль 540 с — survived без ошибок (см. статус выше). • G-105b `de3b6ba` полный локальный профиль 540 с, `Diagnostics=1` — PASS: 540,1 с, процесс жив; `PDA_READY`→`PDA_PREWARM_OK`→`SHADOW_BEGIN_3000MS`→`PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`; `PDA_DIAG` 102; 0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`; 0 новых CrashContext; два транзиентных `PDA_TICK_SLOT_REJECT count=0 last=255` в `SHADOW_WAIT_START` пережиты повтором (следующий повтор через 250 мс нашёл слот); окружение восстановлено. Это короткий 540-секундный позитивный контроль, не 2ч+ soak. • Собственный 2ч+ soak, Steam 2.1.5 и проверка на исходном 101-модовом профиле ESR-076 — NOT RUN/BLOCKED; PDAR-001 не закрывается. |

| **Статус на 2026-12-23 (итерация 6)** | OPEN/P1 (`REPRO` по внешним данным ESR-076). Выполнен чистый 2ч+ soak GOG 2.1.0 hidden-desktop на полном локальном 13-модовом профиле (включая `NoTutorialTab`) с `de3b6ba`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1` (G-106a): **PASS** — 7200,5 с после `PDA_READY` (7228,8 с всего), процесс жив; `PDA_READY`→`PDA_PREWARM_OK`→3 `PDA_REFLECT_FUNCTION`→`PDA_CONTEXT_STABLE`→`SHADOW_BEGIN_3000MS`→`PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`; 1 транзиентный `PDA_TICK_SLOT_REJECT count=0 last=255` пережит, 0 `PDA_PREWARM_REJECT`/конфликтов/таймаутов; `PDA_DIAG` 1432; `UE4SS.log` 132 079 байт, 0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`; 0 новых каталогов `Crashes`; `other_stalker_seen=false`; 1360 CSV-сэмплов (private после загрузки 14,55→14,91 ГБ, пик 15,86; WS пик 17,50, финал 11,12 ГБ; 189 threads/9105 handles; hidden idle, не производительность); окружение восстановлено. Отдельно безопасная диагностика жизненного цикла КПК `5f875f3` (G-106b, `AutoShadow=0, Diagnostics=1`, 1800,4 с): 25 открытий, `NEW=1`, `GONE=0`, один экземпляр `W_PDABookView_C` переиспользован. PDAR-001 **не закрывается**: Steam 2.1.5, исходный 101-модовый профиль ESR-076 и REPRO на собственном негативном контроле 1.1 не выполнены; 2ч+ soak выполнен на `de3b6ba`, а `5f875f3` добавляет только диагностические строки и проверен 30-мин прогоном. |
| **История попыток 2026-12-23 (итерация 6)** | • CI `5f875f3`: push 51294565844 / dispatch 51294821482 — success; 73 host/56 Lua/native verify PASS (с маркерами `PDA_DIAG_VIEW`/`PDA_DIAG_OPENVIEWS`). • G-106a: чистый 2ч+ soak GOG 2.1.0 full-local профиля на `de3b6ba` — PASS (7200,5 с; подробности выше), без загрязнения чужим Stalker2 и без крашей/Lua-ошибок; это первый чистый 2ч+ позитивный soak; не закрывает отсутствующие Steam/101-модовый/root-cause проверки. • G-106b: 30-мин диагностика `5f875f3` — 26 циклов/49 переходов (25 OPEN, 24 CLOSE), `NEW=1`, `GONE=0`, один `W_PDABookView_C` (t=132…1788 с), 55 строк `OpenViews`; ограничение — нет длительного простоя без открытий, ранние 3 нажатия пришлись на догрузку. • Окружение обоих прогонов восстановлено полностью. |
| **Наблюдение 2026-12-23 (итерация 7)** | G-106c (`5f875f3`, full-local профиль, 900,5 с простоя): пересоздания `W_PDABookView_C` нет — после простоя открыт тот же экземпляр (`OPEN` t_s=1310, `NEW=1`, `GONE=0`); во время простоя событий КПК нет (кратковременный другой объект `OpenViews`, не КПК). Пост-простойное закрытие не подтвердилось (5 попыток P, `probe_fail` на 1438,5 с, `live=0` в хвосте); окружение восстановлено, 0 ошибок Lua/AOB/CrashContext. PDAR-001 остаётся **OPEN/P1** (Steam, исходный 101-модовый профиль, контроль смены контекста/закрытия не выполнены). |
| **Наблюдение 2026-12-24** | G-106n (`2bf5cd2`, full-local профиль, `AutoShadow=0, Diagnostics=1`, 2+2 цикла, 240,3 с простоя): короткий пост-простойный контроль закрытия/контекста **PASS** — после простоя открытие того же экземпляра с 5-й P-попытки (`OPEN` t_s=790), закрытие подтверждено (`CLOSE` t_s=797/818), `post_context_stable=true` (`live=1 stable=11`), 0 ошибок Lua/AOB/CrashContext, окружение восстановлено. Ограничение harness wake (ручной повтор после готовности S2AE) зафиксировано в TEST_MATRIX. PDAR-001 остаётся **OPEN/P1**: Steam 2.1.5 полный видимый/исходный 101-модовый профиль ESR-076/REPRO 1.1 и финальный soak на `2bf5cd2` не закрывают Issue. |
| **Наблюдение 2026-12-24 (G-106o)** | Финальный 2ч+ soak на `2bf5cd2` (полный локальный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, hidden GOG 2.1.0, UE4SS 3.0.1): **PASS** — 7200,2 с после `PDA_READY` (7223,1 с всего), мир загружен, цикл `PDA_PREWARM_OK`→`SHADOW_BEGIN_3000MS`→`PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE` после загрузки мира; 1349 CSV-сэмплов, 0 ошибок Lua/AOB/`ACCESS_VIOLATION`/CrashContext, 0 конфликтов/таймаутов, 1 транзиентный `PDA_TICK_SLOT_REJECT` пережит; окружение восстановлено (сохранения при cleanup восстановлены из pre-test backup, итог `GOGSavesRestored=true`, `RuntimeClean=true`). PDAR-001 **не закрывается**: остаются исходный 101-модовый профиль ESR-076, собственный REPRO 1.1/root cause и принятие D04 владельцем; Issue #1 открыт. Комментарий к Issue #1: https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/1#issuecomment-8022093528 |
| **Наблюдение 2026-12-24 (G-106p)** | Длительный пост-простойный контроль `2bf5cd2` (UE4SS, полный локальный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=0, Diagnostics=1`, 900,4 с простоя, 2+2 цикла, workdir `…100505`): **PASS** — после простоя тот же экземпляр `406818:143213` открыт (`OPEN` t_s=1090) и закрыт (`CLOSE` 1098, повторно 1111/1120), `NEW=1`, `GONE=0`, `PDA_DIAG_VIEW OPEN/CLOSE=5/5`, `post_context_stable=true` (`live=1 stable=239`), 0 ошибок Lua/AOB/CrashContext, окружение восстановлено; закрыт остаток G-106c по закрытию/контексту. PDAR-001 остаётся **OPEN/P1**: 101-модовый профиль ESR-076 и собственный REPRO/root cause 1.1 не выполнены; D04 принят ограниченно для Alpha 1.2, релиз не одобрен. |
| **Закрытие 2026-12-24 (итерация 19, G-202k)** | **CLOSED (2026-12-24) по решению/waiver владельца.** Позитивный контроль `3aca70d` в Steam 2.1.5 visible (UE4SS, artifact `dac89e2e…`, текущий ~100-модовый Steam-профиль владельца с ключевыми модами инцидента, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, 15 мин, G-202k): полный теневой цикл `PDA_SHADOW_DONE`/`SHADOW_RESTORED reason=closed`, 241 строка лога все CRLF, 0 ошибок Lua/AOB/reflection/ACCESS, окружение восстановлено. **Ограничение/остаточный риск:** исходный GOG 2.1.0 101-модовый профиль ESR-076, собственный негативный REPRO 1.1 и root cause не воспроизводились; владелец принял это как достаточное основание для закрытия (условное решение «если всё ок считаем выполненным» применено после успешного G-202k; см. «Решения владельца 2026-12-24»). Issue #1 закрыт 2026-12-24 ([comment](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/1#issuecomment-8032512425)). |
| **Наблюдение 2026-12-25 (G-207a, итерация 28; после закрытия по waiver)** | Отдельный видимый запуск baseline 1.1 (`ab5956d8…`, GOG 2.1.0, UE4SS 3.0.1 Beta #0, ~100 модов) без wake-ввода: игра оставалась на стартовом экране ~161 с, процесс завершился `EXCEPTION_ACCESS_VIOLATION` (callstack GameThread в модуле `UE4SS`; адреса/offsets не публикуются), 0 ошибок Lua/AOB в `UE4SS.log`; runtime/сейвы восстановлены. С wake-вводом G-207b полный цикл и КПК PASS. Это наблюдение остаточного риска baseline 1.1/PDAR-001, не дефект Alpha 3. Статус **CLOSED по решению/waiver владельца от 2026-12-24 не пересматривался**; Issue #1 закрыт. Для пересмотра требуется отдельное решение владельца. |

---

## PDAR-002 — Транзиентный `PDA_TICK_SLOT_REJECT` и ложный отказ `AutoShadow` prewarm в dev-кандидате 1.2 Alpha 1

| Поле | Значение |
|---|---|
| **ID** | PDAR-002 |
| **Статус** | `CLOSED` (2026-12-23): `FIXED-SOURCE` + `HOST-PASS` (CI) + `GAME-PASS` сценария на `de3b6bac83959f87c6193813a20e1402746cd76c`; ветка `PDA_PREWARM_DEFER`→`PDA_PREWARM_OK` подтверждена в G-104f (полный профиль, 5 с), транзиентные `PDA_TICK_SLOT_REJECT count=0 last=255` также наблюдались в G-104h (11 раз) и G-105b и пережиты повтором; точная первопричина транзиентного отсутствия указателя в vtable не доказана |
| **Приоритет** | P1 для dev-кандидата: автозапуск теневого цикла мог ложно завершиться отказом без повтора; в публичный релиз не выпускался |
| **Дата регистрации** | 2026-12-23 (обнаружено при игровом тесте `auto_commands` на `17a37bff4d65f9a222513cc0b89f2d5a742f2a29`) |
| **Источник** | собственный контролируемый прогон `pda_commands_test_auto_commands_20261223-001238` (скрытый desktop, GOG 2.1.0) |
| **Затронутая версия** | dev-код `17a37bf`, CI-артефакт UE4SS ZIP SHA256 `d6500d9f195be911e8ad3f02276ef4e79e839b899713664491f15b8bb0120f8a` (не публичный релиз) |
| **Окружение** | Windows, GOG 2.1.0 (`Stalker2-Win64-Shipping.exe` 174 852 656 байт, SHA256 `97801ec2…`), UE4SS 3.0.1 Beta #0 (`c253d5…`), hidden-desktop, изолированный профиль `PDALifecycleProbe` + тестовый драйвер команд |
| **Симптомы** | `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`: `AUTO_QUEUED` → `PDA_TICK_SLOT_REJECT` → `PDA_PREWARM_REJECT schedule_or_call_failed`; `PDA_PREWARM_OK`/теневой цикл не выполнялись; игра осталась жива, окружение восстановлено (`GOGSavesRestored/SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/UeLogRestored=true`, `Leftovers=[]`, `GameAlive=false`). |
| **Ожидаемое поведение** | Транзиентный сбой поиска слота vtable/планировщика не приводит к ложному окончательному отказу prewarm; поиск/планирование повторяются в ограниченном окне; при фактическом отказе вызова `fn(manager,10)` — понятный отказ. |
| **Фактическое поведение** | `find_tick_slot` мог вернуть 0 при транзиентном отсутствии совпадения в vtable (в т.ч. из-за раннего `code_page` break до исправления); `schedule_job` возвращал `0`, неотличимо от отказа job; `PREWARM` считал это окончательным отказом без повтора. |
| **Причина и уверенность** | Точная первопричина транзиентного отсутствия указателя `GameEngine::Tick` в vtable не доказана (уверенность средняя): в G-105b на `de3b6ba` диагностика зафиксировала `PDA_TICK_SLOT_REJECT count=0 last=255` дважды в `SHADOW_WAIT_START` при полном чтении 256 слотов, затем повтор через ~250 мс нашёл слот. До исправления `find_tick_slot` также прерывался на неисполняемом/защищённом слоте (`code_page` break), а `PREWARM` не повторял планирование при отказе планировщика (`0` смешивался с фактическим отказом job). |
| **Исправление** | `de3b6bac83959f87c6193813a20e1402746cd76c`: скан vtable без `code_page` break; до 5 попыток поиска; `schedule_job` возвращает `-1` при отказе планировщика (`PDA_TICK_SLOT_REJECT count=… last=…`) и `0` только при фактическом отказе job; `PREWARM` при `<0` пишет `PDA_PREWARM_DEFER schedule_reject` и повторяет до 30 с. |
| **Регрессия/доказательства** | Негативный контроль: лог `17a37bf` (`pda_commands_test_auto_commands_20261223-001238`, локально, сырой лог не публикуется): `AUTO_QUEUED` → `PDA_TICK_SLOT_REJECT` → `PDA_PREWARM_REJECT`. Позитивный: CI push 51172263600 / dispatch 51172492123 success (73 host, 56 Lua, native verify PASS); GOG 2.1.0 hidden-desktop на `de3b6ba`: G-104d (`AutoShadow=1, ShadowSeconds=3, Diagnostics=1`) — `PDA_PREWARM_OK`, `SHADOW_BEGIN_3000MS`, `PDA_SHADOW_ACTIVE`, `SHADOW_RESTORED reason=closed`, `PDA_SHADOW_DONE`; G-104e (`AutoShadow=0`, `PDAShadowTest5`+`PDAShadowAbort`) — `PDA_PREWARM_OK`, восстановление `manual_abort`; G-104f (полный профиль, UE4SS, `AutoShadow=1, ShadowSeconds=5, Diagnostics=0`) — `PDA_TICK_SLOT_REJECT count=0 last=255` → **`PDA_PREWARM_DEFER schedule_reject`** → `PDA_PREWARM_OK` → `SHADOW_BEGIN_5000MS` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; G-104h (ASI 3 с) — 11 `PDA_TICK_SLOT_REJECT` пережиты повтором; G-105b (полный профиль 540 с) — два `PDA_TICK_SLOT_REJECT count=0 last=255` пережиты повтором. Все прогоны без `PDA_PREWARM_REJECT`, окружение восстановлено. |
| **Критерий закрытия** | Выполнен: исправление `de3b6ba` собрано в CI и проверено игровыми прогонами на `de3b6ba`, включая прямое прохождение `PDA_PREWARM_DEFER`→`PDA_PREWARM_OK` (G-104f), без ложного отказа prewarm и с восстановлением окружения; Issue #2 закрыт 2026-12-23. |
| **GitHub Issue** | [#2](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/2) (закрыт 2026-12-23 после проверки G-104d/e) |
| **Наблюдение 2026-12-23 (итерация 6)** | В чистом 2ч+ soak G-106a (`de3b6ba`, полный профиль) зафиксирован 1 транзиентный `PDA_TICK_SLOT_REJECT count=0 last=255`, пережитый повтором; `PDA_PREWARM_REJECT=0`, цикл дошёл до `PDA_SHADOW_DONE`. Исправление остаётся CLOSED; новое наблюдение не меняет статус. |

---

## D04 — находки независимой AI-ревизии безопасности (Muse Ember 1.1, 2026-12-23)

Независимая read-only ревизия замороженного runtime-кода `5f875f3` (отчёт
`quality/results/2026-12-23-D04-ai-security-review.md`) дала вердикт
**FAIL / NEEDS CORRECTION**: P0/P1 не выявлены, но обнаружены три находки P2,
требующие исправления и повторной проверки, и семь P3. Находки зарегистрированы
до начала исправлений; до повторной ревизии пункт D04 не закрыт и баллы не
начислены. Сырые данные/адреса в записи не публикуются — детали в отчёте
ревизора и исходниках.

| ID | D04 ID | Severity | Файл/строка | Суть | Статус |
|---|---|---|---|---|---|
| PDAR-003 | D04-01 | P2 | `source/native/pda_core.c:540-560` | Стековая запись пути конфига без проверки суммы `n + strlen(candidate) < 1024` (переполнение `W path[1024]` при длинном каталоге модуля) | OPEN |
| PDAR-004 | D04-02 | P2 | `pda_core.c:1799-1836` | В `SH_ACTIVE` при постоянном отказе планировщика/abort нет терминального дедлайна: бесконечный повтор `schedule_job`, вид может остаться в `OpenViews` | OPEN |
| PDAR-005 | D04-03 | P2 | `pda_core.c:1192-1245` | Таймаут задачи в состоянии `job_state==2` и гонка с враппером: возможна очистка `job_*`/`tick_original_fn` при ещё исполняющейся задаче и переиспользование; игнорируется часть результатов `VirtualProtect` | OPEN |
| PDAR-006 | D04-04 | P3 | `pda_core.c:1407-1420` | «CAS» реализован как неатомарные read/WriteProcessMemory/read-back; документация сильнее реализации | OPEN |
| PDAR-007 | D04-05 | P3 | `pda_core.c:86-121, 583-609, 1421-1423, 1448-1649` | Общий кэш классов и файл лога пишутся из worker- и game-thread без синхронизации | OPEN |
| PDAR-008 | D04-06 | P3 | `pda_core.c:290-322, 994-997, 1464, 1481, 1607, 1740, 1897` | В локальный `PDAReady.log` пишутся абсолютные адреса образа/UObject; риск публикации адресов при приложении лога | OPEN |
| PDAR-009 | D04-07 | P3 | `pda_core.c:194-224` | На границе 64KiB-чанков матч может учитываться дважды → ложный отказ discovery (fail-closed, без записи) | OPEN |
| PDAR-010 | D04-08 | P3 | `source/native/ue4ss_main.lua:4-18` | При несовпадении regex пути `package.loadlib` получает голое имя `PDANativeCore.dll` вместо абсолютного пути | OPEN |
| PDAR-011 | D04-09 | P3 | `source/native/build.sh:11`, `.github/workflows/ci.yml` | Сборка без stack protector; GitHub Actions привязаны к тегам `@v4/@v5`, пакеты без пинов | OPEN |
| PDAR-012 | D04-10 | P3 | `quality/D04_AI_REVIEWER_PROMPT.md` | Неточная формулировка «после `5f875f3` менялись только `quality/`» (также `AGENTS.md`, `docs/TESTING.md`) | OPEN |

### Обновление D04 после исправлений и повторных ревизий (2026-12-23, итерация 8)

Исходные записи выше оставлены без изменений (OPEN на момент регистрации).
Статус после исправлений `a626406` / `2bf5cd2` и повторных read-only ревизий
Muse Ember 1.1 (`quality/results/2026-12-23-D04-ai-security-review-a626406.md`,
`quality/results/2026-12-23-D04-ai-security-review-2bf5cd2.md`):

| ID | D04 | Severity | Статус после исправлений | Доказательство |
|---|---|---|---|---|
| PDAR-003 | D04-01 | P2 | **FIXED-SOURCE; повторная ревизия PASS WITH CONDITIONS** | `a626406`: `pda_path_join_fits` + host-тесты; ревизия `a626406` подтвердила исправление по существу; дельта `2bf5cd2` не затронула |
| PDAR-004 | D04-02 | P2 | **FIXED-SOURCE; повторная ревизия PASS WITH CONDITIONS** | `a626406`: терминальный дедлайн `SH_ACTIVE` (15 с/3 попытки) + host-тесты; подтверждено повторной ревизией |
| PDAR-005 | D04-03 | P2 | **FIXED-SOURCE; повторная ревизия PASS WITH CONDITIONS** | `a626406`: inflight-timeout/quarantine, проверка `VirtualProtect`/`protect_same`, публикация `job_state` после защиты; `2bf5cd2`: guard враппера и отказ от зануления `tick_original_fn` (PDAR-014); подтверждено ревизиями |
| PDAR-006 | D04-04 | P3 | **FIXED-SOURCE; ревизия подтвердила** | `a626406`: `write_verified_u64/u32` вместо неатомарного «CAS»; формулировки исправлены |
| PDAR-007 | D04-05 | P3 | **PARTIAL** | `a626406`: кэш классов worker-only; `2bf5cd2`: `names_ok` переведён на atomics; остаток — спинлок лога по фрагментам (PDAR-015) |
| PDAR-008 | D04-06 | P3 | **FIXED-SOURCE; ревизия подтвердила** | `a626406`: адреса образа/UObject убраны из логов, остались безопасные `index:serial` |
| PDAR-009 | D04-07 | P3 | **FIXED-SOURCE; ревизия подтвердила** | `a626406`: граница чанков сканера `i < step`; тесты |
| PDAR-010 | D04-08 | P3 | **FIXED-SOURCE; ревизия `a626406` подтвердила; реальный регресс пути исправлен в `2bf5cd2`** | `a626406`: строгий script-relative путь без голого имени DLL; в реальном UE4SS проявился регресс логического пути — PDAR-017; `2bf5cd2`: fallback через `package.searchpath`, подтверждено ревизией и G-106e |
| PDAR-011 | D04-09 | P3 | **PARTIAL; apt-пакеты запинены; ограниченный waiver владельца по stack protector для Alpha 1.2 (2026-12-24)** | `a626406`: GitHub Actions запинены по commit SHA; stack protector во freestanding-сборке по-прежнему отключён с документированным обоснованием; в `c2625d1` apt-пакеты CI запинены (`lua5.4`, `liblua5.4-0`, `lld`, `lld-18`); для стабильного релиза требуется исправление или повторное подтверждение waiver |
| PDAR-012 | D04-10 | P3 | **FIXED-SOURCE; ревизия подтвердила** | `a626406`: формулировки в промте/документации исправлены |

**Важно:** ни один пункт D04 не считается окончательно CLOSED, и 1 балл D04 не
начислен: отчёт и остаточные условия (`N-03`/PDAR-015, stack-protector
waiver/PDAR-011, ветка Lua fallback/PDAR-016) должны быть приняты владельцем.
Повторные ревизии подтверждают только состояние runtime-кода на `a626406`/`2bf5cd2`
и не закрывают игровые ворота.

### Решение владельца по D04 (2026-12-24)

Владелец принял письменный отчёт D04 и условия ревизора для внутреннего
кандидата Alpha 1.2 и выдал **ограниченный waiver** по остаточным P3
`PDAR-011`, `PDAR-015`, `PDAR-016` на время внутреннего тестирования.
Решение не является разрешением на стабильный релиз, не распространяется
автоматически на будущие сборки и не удаляет записи реестра; для стабильного
релиза каждый пункт должен быть исправлен либо отдельно подтверждён владельцем.
1 балл D04/B7 начислен (**77→78/100**); runtime-код и артефакты `2bf5cd2` не
изменялись.

| Пункт | Что фактически сделано по решению владельца | Область действия/остаток |
|---|---|---|
| `PDAR-011` (D04-09, P3) | GitHub Actions были запинены по SHA ранее; в CI дополнительно закреплены точные версии apt-пакетов (`lua5.4=5.4.6-3build2`, `liblua5.4-0=5.4.6-3build2`, `lld=1:18.0-59~exp2`, `lld-18=1:18.1.3-1ubuntu1`), раннеры переведены на `ubuntu-24.04`, лишние apt-пакеты убраны. `-fno-stack-protector` в freestanding-сборке остаётся с документированным обоснованием и проверками границ | **Ограниченный waiver владельца для Alpha 1.2** по stack protector; apt-часть исправлена. Для стабильного релиза — исправить/пересмотреть или повторно подтвердить waiver |
| `PDAR-015` (N-03/D04-05, P3) | `names_ok` уже атомарный в `2bf5cd2`; лог-лок по фрагментам не менялся. Риск ограничен возможным перемешиванием диагностических строк, на игру/сохранения не влияет | **Ограниченный waiver владельца для Alpha 1.2**; исправление (лок на всю строку/централизованная запись) запланировано в следующей плановой runtime-сборке; для стабильного релиза — исправить или подтвердить |
| `PDAR-016` (Lua fallback, P3) | Добавлены 2 Lua-проверки ветки нестандартного bootstrap-пути (`63 Lua passed, 0 failed` в CI): путь остаётся привязан к разрешённому `PDABootstrap.dll`, голого имени DLL нет; успешный вызов экспорта через fallback подтверждён. Runtime-код не менялся | Ветка покрыта тестом; сужение до канонической раскладки отложено — **ограниченный waiver владельца для Alpha 1.2**. Для стабильного релиза — сузить/подтвердить |

**Проверка:** CI на `c2625d1b68adfca8c2f7133d70d5d9b9e6150069` (push run
[51527179114](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51527179114)) —
success: 89 host, 63 Lua, native build/verify PASS. Промежуточные неудачные
CI-раны `51526577188` и `51526891493` (подбор точной версии lld-18/пакета
`lld`) сохранены в истории, не скрыты; после исправления пинов CI зелёный.
`PDAR-001` остаётся **OPEN/P1**; игровые ворота D04 не закрывает, релиз не
одобрен и не публиковался.

---

## PDAR-013 — N-01 (D04-03 residual): reject-ветка `restore_tick_slot` возвращала защиту страницы без восстановления

| Поле | Значение |
|---|---|
| **ID** | PDAR-013 (находка N-01 повторной ревизии D04) |
| **Статус** | **FIXED-SOURCE; дельта-ревизия `2bf5cd2`: FIXED** (P3; окончательное закрытие — после принятия D04 владельцем) |
| **Приоритет** | P3 |
| **Дата регистрации** | 2026-12-23 (по отчёту `2026-12-23-D04-ai-security-review-a626406.md`) |
| **Затронутая версия** | dev `a626406`; исправлено в `2bf5cd2` |
| **Окружение** | read-only ревизия исходников; реальная игра не запускалась |
| **Симптом** | При отклонении проверки слота в `restore_tick_slot` память возвращалась в исходное состояние без best-effort восстановления защиты страницы. |
| **Причина и уверенность** | Подтверждена ревизией исходников (высокая): reject-ветка возвращала `0` до `VirtualProtect(..., old_prot)`. |
| **Исправление** | `2bf5cd2`: перед возвратом в reject-ветке выполняется best-effort `VirtualProtect(slot, 8, old_prot)`; при неудаче вызывающий код выставляет quarantine. |
| **Регрессия** | Дельта-ревизия `a626406..2bf5cd2` подтвердила исправление; 61 Lua/89 host-проверок и CI `51348160694`/`51348399448` success. |
| **Критерий закрытия** | Принятие отчёта D04/условий владельцем; новых P2+ нет. |
| **GitHub Issue** | отдельный Issue не создавался: находка независимой AI-ревизии отслеживается в D04-отчёте и реестре |

---

## PDAR-014 — N-02 (D04-03 residual): отсутствие guard в враппере Tick и зануление `tick_original_fn`

| Поле | Значение |
|---|---|
| **ID** | PDAR-014 (находка N-02 повторной ревизии D04) |
| **Статус** | **FIXED-SOURCE; дельта-ревизия `2bf5cd2`: FIXED** (P3) |
| **Приоритет** | P3 |
| **Дата регистрации** | 2026-12-23 (по отчёту `2026-12-23-D04-ai-security-review-a626406.md`) |
| **Затронутая версия** | dev `a626406`; исправлено в `2bf5cd2` |
| **Окружение** | read-only ревизия исходников |
| **Симптом** | Враппер Tick вызывал `tick_original_fn` без проверки; при восстановлении слота глобальный указатель занулялся, что создавало гонку с ещё активным враппером. |
| **Причина и уверенность** | Подтверждена ревизией (высокая): вызов без guard и пять присваиваний `tick_original_fn=0`. |
| **Исправление** | `2bf5cd2`: `if (!tick_original_fn) return;` первым в враппере; удалены все зануления после инициализации. |
| **Регрессия** | Дельта-ревизия: FIXED; сборка/верификация PASS; 89 host/61 Lua. |
| **Критерий закрытия** | Принятие D04 владельцем. |
| **GitHub Issue** | отдельный Issue не создавался (находка AI-ревизии в D04-отчёте/реестре) |

---

## PDAR-015 — N-03 (D04-05 residual): спинлок лога захватывается по фрагментам

| Поле | Значение |
|---|---|
| **ID** | PDAR-015 (находка N-03 повторной ревизии D04; остаток D04-05) |
| **Статус** | **OPEN / PARTIAL P3** (`names_ok` исправлен в `2bf5cd2`; лог-лок по фрагментам остаётся; ограниченный waiver владельца для Alpha 1.2 от 2026-12-24; требуется исправление или повторное подтверждение waiver до стабильного релиза) |
| **Приоритет** | P3 |
| **Дата регистрации** | 2026-12-23 (по отчёту `2026-12-23-D04-ai-security-review-a626406.md`) |
| **Затронутая версия** | dev `2bf5cd2` |
| **Окружение** | read-only ревизия исходников |
| **Симптом** | Запись строки лога состоит из нескольких вызовов под отдельными захватами спинлока; теоретически возможно межфрагментное перемешивание строк; `names_ok` был обычным `int` и читался из разных потоков. |
| **Причина и уверенность** | Подтверждена ревизией (высокая): спинлок не удерживается на всю строку; `names_ok` обновлялся без атомарности. |
| **Исправление** | `2bf5cd2`: `names_ok` переведён на `volatile long` + `atom_load/store`. Лог-лок по фрагментам пока не изменён; план — удерживать лок на строку/буфер или централизовать worker-запись, затем пересобрать/проверить. |
| **Критерий закрытия** | Исправление лог-лока с проверкой либо явный waiver владельца с оценкой риска; принятие D04. |
| **GitHub Issue** | отдельный Issue не создавался (остаточное условие D04) |

---

## PDAR-016 — P3 (новая наблюдение дельта-ревизии): traversal-ветка Lua fallback не покрыта тестом

| Поле | Значение |
|---|---|
| **ID** | PDAR-016 (новое наблюдение ревизора дельты `2bf5cd2`) |
| **Статус** | **OPEN P3** (ветка покрыта 2 Lua-тестами, 63 Lua PASS; ограниченный waiver владельца для Alpha 1.2 от 2026-12-24; сузить/повторно подтвердить до стабильного релиза) |
| **Приоритет** | P3 |
| **Дата регистрации** | 2026-12-23 (по отчёту `2026-12-23-D04-ai-security-review-2bf5cd2.md`) |
| **Затронутая версия** | dev `2bf5cd2` (`source/native/ue4ss_main.lua`) |
| **Окружение** | read-only ревизия исходников/Lua-тестов; реальная игра не запускалась |
| **Симптом** | Если `package.searchpath("PDABootstrap", package.cpath)` возвращает путь вне канонической раскладки `…\ue4ss\Mods\<mod>\Scripts`, fallback строит `Scripts\..\..\..\..\PDANativeCore.dll`. Путь всё равно привязан к разрешённому bootstrap, голого имени DLL нет, но строгость ниже канонической ветки и ветка не покрыта Lua-тестом. |
| **Причина и уверенность** | Подтверждена ревизией (высокая). |
| **Исправление** | Планируется: принимать только каноническую раскладку (иначе `nil` с отказом) и/или добавить негативный/позитивный Lua-тест на branch traversal. |
| **Критерий закрытия** | Исправление/тест + повторная проверка. |
| **GitHub Issue** | отдельный Issue не создавался (условие D04) |

---

## PDAR-017 — Регресс Lua-моста в реальном UE4SS: логический путь скрипта отклонялся строгой проверкой

| Поле | Значение |
|---|---|
| **ID** | PDAR-017 |
| **Статус** | **CLOSED (2026-12-23): FIXED-SOURCE (`2bf5cd2`) + HOST-PASS (89 host/61 Lua, CI success) + GAME-PASS (реальный UE4SS: регистрация моста G-106e и прямое выполнение `PDAShadowTest`/`PDAShadowAbort` G-106h)** |
| **Приоритет** | P2 (функциональный регресс: консольные команды `PDAShadowTest`/`PDAShadowTest5`/`PDAShadowAbort` не регистрировались в реальном UE4SS; dev-сборка не публиковалась) |
| **Дата регистрации** | 2026-12-23 (симптом обнаружен в видимом Steam-прогоне 16:00–16:15; исправление `2bf5cd2` уже было закоммичено до формальной регистрации — зафиксировано постфактум, чтобы не скрывать порядок) |
| **Затронутая версия** | dev `a626406` (исправлено в `2bf5cd2`) |
| **Окружение** | Steam 2.1.5, UE4SS 2.1.5 (с Lua-фиксом сигнатур), видимый запуск; также воспроизводимо на GOG/UE4SS с логическим `debug.getinfo().source` |
| **Симптом** | Нативное ядро загружалось через `require("PDABootstrap")`, но мост выводил `[PDA] Native core path unavailable: unexpected script location` (3 раза) и не регистрировал команды. |
| **Ожидаемое поведение** | В реальном UE4SS команды моста регистрируются, ядро загружается по абсолютному пути, голое имя `PDANativeCore.dll` никогда не используется как fallback. |
| **Причина и уверенность** | Подтверждена логом и исходниками (высокая): в `a626406` `core_dll_path()` требовал только абсолютный script-relative путь; UE4SS передаёт логический путь (`@PDALifecycleProbe/Scripts/main.lua`). |
| **Исправление** | `2bf5cd2`: при логическом пути абсолютный путь ядра выводится из `package.searchpath("PDABootstrap", package.cpath)` с проверкой суффикса `PDABootstrap.dll` и канонической раскладки `…\ue4ss\Mods\<mod>\Scripts`; при неудаче — отказ без голого имени DLL. Остаточная traversal-ветка — PDAR-016. |
| **Регрессия/доказательства** | Негативный контроль (fail-before): в реальном Steam 2.1.5/UE4SS на `a626406` три строки `[PDA] Native core path unavailable: unexpected script location` (лог `pda_steam_visible2_UE4SS_a1_s3_d1_20261223-160006`); Lua-тест неожиданного пути → 0 загрузок. Позитивный контроль (pass-after): Lua-тесты 61/61 PASS (логический путь через `package.cpath` → `...\Win64\PDANativeCore.dll`, вызов export; неожиданный путь отклонён); CI push `51348160694`/dispatch `51348399448` success (89 host, 61 Lua, `verify_native_build.py` PASS); GOG hidden G-106e (`2bf5cd2`, UE4SS) — `UE4SS.log` содержит три строки `[PDA] Native console command bridged`, полный цикл PASS; **G-106h (прямое выполнение команд в реальном UE4SS, `pda_commands_test_auto_commands_20261223-171057`, полный изолированный профиль)**: `PDATestOut.txt` — `DRIVER_LOADED`, `EXEC|PDAShadowTest`/`OK|PDAShadowTest`/`DONE|PDAShadowTest|ok=true|err=nil`, `EXEC|PDAShadowAbort`/`OK|PDAShadowAbort`/`DONE|PDAShadowAbort|ok=true|err=nil`; ядро ответило `SHADOW_REFUSE controller_used` и `SHADOW_ABORT_IDLE`; полный авто-цикл `PDA_PREWARM_OK`→`SHADOW_BEGIN_3000MS`→`PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`; 0 ошибок Lua/AOB, окружение восстановлено (`*Restored=true`, `Leftovers=[]`, `GameAlive=false`); Steam G-202d (`2bf5cd2`, `-UserDir` одним аргументом) — три строки `Native console command bridged`, `PDA_READY`/3 `PDA_REFLECT_FUNCTION`/`PDA_CONTEXT_STABLE`/`PDA_PREWARM_OK`; G-106g (первый прогон старого harness без wake до prewarm) — `timeout`, ошибка harness, не продукт. Повторная ревизия дельты `2bf5cd2` подтвердила Lua fallback FIXED. |
| **Критерий закрытия** | Выполнен: fail-before (`a626406`) и pass-after (`2bf5cd2`) подтверждены в реальном UE4SS/игре прямым выполнением `PDAShadowTest` и `PDAShadowAbort` (G-106h), Lua-тестами и CI; Issue #3 закрыт. |
| **GitHub Issue** | [#3](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/3) (закрыт 2026-12-23 после G-106h) |

---

## Обновление 2026-12-24 (итерация 13): остаточные P3 D04 исправлены в исходниках (новый dev-SHA)

Новый dev-SHA **`173ef9fb3a48edf0baf119f88a006dbf49e0a79b`** (коммиты
`994e4a5d5a4994c3176fb946be76f0000d73a8c9`,
`a9b7de79a567752c6683150db44bc10fefc3dfdf`, `173ef9f`). Он **не заменяет**
проверенный игровой артефакт `2bf5cd2`: его игровые доказательства остаются
привязанными к `2bf5cd2`; новый SHA — только dev-исходники/внутренний
CI-артефакт. Пункты ниже **не закрыты (не CLOSED)**: требуется независимая
D04-дельта-ревизия нового SHA и реальная игровая проверка; публичный
релиз/Nexus/prerelease не выпускались.

| ID | D04 | Severity | Статус после исправлений | Доказательство |
|---|---|---|---|---|
| PDAR-011 | D04-09 | P3 | **FIXED-SOURCE; HOST-PASS (CI + Windows load smoke); не CLOSED** | `a9b7de7`/`173ef9f`: `-fstack-protector-strong`, self-contained `__security_cookie`/`__security_check_cookie` (Win64 fastcall, fail-fast `int 0x29` при несовпадении), случайная cookie на модуль при `DLL_PROCESS_ATTACH` (`pda_security.c`), `DllMain` с `no_stack_protector`; `build.sh` проверяет вставку SSP в `pda_core.c`. CI push 51541002104/51541357061 и dispatch 51541657978 success; Windows host-load smoke `173ef9f` без падений (см. `quality/TEST_MATRIX.md` OFF-023/024) |
| PDAR-015 | D04-05 / N-03 | P3 | **FIXED-SOURCE; HOST-PASS (CI + Windows load smoke); не CLOSED** | `994e4a5`: построчная сборка лога в per-thread слотах (16×1024 Б) без удержания лока на фрагментах; завершённая строка пишется одним `WriteFile` под `log_lock`; переполнение не даёт частичной записи под локом. `names_ok` уже атомарный в `2bf5cd2`. CI 51540573270/51541357061 success; host-load smoke `173ef9f`: 3 стартовые строки в `PDAReady.log` корректны (см. OFF-023/024) |
| PDAR-016 | D04-08 / дельта | P3 | **FIXED-SOURCE; HOST-PASS (65 Lua CI); не CLOSED** | `994e4a5`: `ue4ss_main.lua` принимает только каноническую раскладку `...\ue4ss\Mods\<mod>\Scripts` (и для direct source, и для `package.searchpath`), отклоняет неканонические пути и любые компоненты `..`, traversal-ветка удалена, голое имя DLL не используется; 2 Lua-проверки fallback заменены на 4 negative-проверки (неканонический путь, traversal в канонически выглядящем префиксе, сообщения об отказе). CI 51540573270/51541357061: **65 Lua passed, 0 failed** (см. OFF-023) |

### 2026-12-24 (итерация 13) — дополнительно к статусам выше

- **PDAR-011** остаётся открытым до независимой проверки реализации SSP и
  повторного подтверждения/исправления; прежний ограниченный waiver владельца
  распространялся только на `2bf5cd2`/Alpha 1.2 и не переносится автоматически
  на `173ef9f`. Дополнительно в `173ef9f` сохранены пины GitHub Actions по SHA и
  точные версии apt-пакетов из `c2625d1`.
- **PDAR-015** и **PDAR-016** имеют новые исходники/тесты и зелёный CI, но
  закрытие возможно только после независимой дельта-ревизии D04 и, для
  игрового статуса, проверки нового SHA в GOG/Steam; `2bf5cd2` не менялся.
- **PDAR-001** остаётся **OPEN/P1**: исходный 101-модовый профиль ESR-076,
  собственный REPRO 1.1/root cause и Steam-скрининг не выполнены; новые
  source-исправления не закрывают PDAR-001. Баллы не начислялись
  (**78/100 (78%)** без изменения).

---

### Наблюдение 2026-12-24 (G-107a, dev-SHA `173ef9f`, GOG 2.1.0 hidden UE4SS)

- **G-107a — PASS (GAME-PASS для сценария):** GOG 2.1.0 hidden-desktop,
  UE4SS 3.0.1 Beta #0, dev-артефакт `173ef9f` (UE4SS artifact ZIP SHA256
  `9707a6c6180b4be3d7feb5cc0025d66d9e4fb5a9af2e3b65afd9d156319df882`),
  полный локальный 13-модовый профиль + `PDALifecycleProbe`,
  `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-WakeEnter` (Space),
  mode cycle; workdir `pda_matrix_UE4SS_a1_s3_d1_20261224-111739`:
  `cycle_done`, 124,5 с (ready 20,7 с, fromReady 103,8 с, 6 wake-раундов);
  `PDAReady.log` 62 строки, все `CRLF` (`BareLF=0`, `NUL=0`); полный цикл
  `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_BACKGROUND` →
  `SHADOW_OPEN_MEMBER` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed`
  → `PDA_SHADOW_DONE`; `PDA_DIAG` 21, `PDA_DIAG_OPENVIEWS` 2, 0
  reject/timeout/conflict/исключений; `UE4SS.log` — 3 строки `[PDA] Native
  console command bridged` (`PDAShadowTest/Test5/Abort`), 0 `Ref was not
  function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/
  `ACCESS_VIOLATION`; сохранения изменились и восстановлены из pre-test
  backup (`GOGSavesRestored=true`), `SaveCfgUnchanged/S2AeRestored/
  ModsTxtRestored/UeLogRestored/PdaLogRemoved/RuntimeClean=true`,
  `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`,
  `other_stalker_seen=false`; 24 CSV (hidden, не производительность). Это
  подтверждает исправления `PDAR-015`/`PDAR-016`/`PDAR-011` в реальном
  UE4SS/GOG-сценарии, но **не закрывает** пункты без независимой
  D04-дельта-ревизии нового SHA; Steam/soak нового SHA — отдельно.
- **G-107b — PASS (GAME-PASS для сценария, ASI/GOG hidden):** artifact ASI
  ZIP SHA256 `d96775feebc0a29e7bf4fea4ff0874627edc682843c301fbe36b9b6d43877916`,
  workdir `pda_matrix_ASI_a1_s3_d1_20261224-112950`: `cycle_done`, 130,8 с
  (ready 23,5 с, fromReady 107,3 с, 7 wake-раундов); `PDAReady.log` 64
  строки все `CRLF` (`BareLF=0`, `NUL=0`), `PDA_ADAPTER=ASI`,
  `PDA_DISCOVERY_OK`, 3 `PDA_REFLECT_FUNCTION`, `PDA_CONTEXT_STABLE`,
  `AUTO_QUEUED`, `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` →
  `SHADOW_MODE_BACKGROUND` → `SHADOW_OPEN_MEMBER` → `PDA_SHADOW_ACTIVE` →
  `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `PDA_DIAG` 22, 2
  `PDA_DIAG_OPENVIEWS`, 0 reject/timeout/conflict/исключений; ошибок
  `UE4SS.log` 0 (ASI-мост команд не используется); сохранения изменились и
  восстановлены (`GOGSavesRestored=true`), `SaveCfgUnchanged/S2AeRestored/
  ModsTxtRestored/UeLogRestored/PdaLogRemoved/RuntimeClean=true`,
  `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`,
  `other_stalker_seen=false`; 25 CSV (private 14 917,7 / пик 15 961,5 МБ;
  WS 18 831,9 / пик 19 773 МБ).
- **G-107a-fail — FAIL harness (не продукт):** предварительная попытка
  `pda_matrix_UE4SS_a1_s3_d1_20261224-111621` на том же артефакте дошла до
  `PDA_READY` (35,1 с), 3 `PDA_REFLECT_FUNCTION`, 3 строк моста и 26 строк
  лога без ошибок, но harness `pda_matrix_wake2.ps1` без `-WakeEnter` упал
  на `PostKey` (`System.Object[]` вместо int) до загрузки мира; не зачтена,
  окружение полностью восстановлено (`*Restored=true`, `PdaLogRemoved=true`,
  `RuntimeClean=true`, `Leftovers=[]`, `GameAlive=false`).
- **Статусы:** `PDAR-001` — **OPEN/P1** без изменений; `PDAR-011/015/016` —
  FIXED-SOURCE + CI/host + GOG hidden G-107a (UE4SS) и G-107b (ASI),
  **не CLOSED** до независимой D04-дельта-ревизии нового SHA; Steam/soak
  нового SHA не выполнялись; баллы прежние **78/100 (78%)**.

## D04-дельта-ревизия `173ef9f` (Muse Ember 1.1, 2026-12-24)

- **Отчёт:** `quality/results/2026-12-24-D04-ai-security-review-173ef9f-delta.md`.
- **Ревизор:** Muse Ember 1.1 (отдельная модель/агент, read-only; в разработке
  дельты не участвовал; разработчик — DeepSeek V4.1 Flash). Проверена дельта
  `2bf5cd2..173ef9f`; HEAD `e7f9052` (docs-коммит; runtime-дифф
  `173ef9f..HEAD` пуст). Ревизор не менял файлы, не собирал и не запускал
  игру; CI/артефакты оценены по записям, повторно не перезапускались.
- **Вердикт:** **PASS WITH CONDITIONS**. Новых находок P0/P1/P2 нет;
  остаточные условия D04 сведены к трём наблюдениям P3 (R-04/R-05/R-06).
  `PDAR-015` (D04-05/N-03), `PDAR-016` (D04-08 residual) и `PDAR-011`
  (D04-09) исправлены в объёме дельты (исходники + host/CI + Windows
  host-load + GOG hidden G-107a/G-107b), но **не CLOSED** до принятия этого
  отчёта владельцем; прежний ограниченный waiver для `2bf5cd2`/Alpha 1.2 не
  переносится автоматически на `173ef9f`/будущие сборки.

| ID | Reviewer ID | Severity | Файл/строки | Суть наблюдения | Статус и критерий закрытия |
|---|---|---|---|---|---|
| PDAR-018 | R-04 | P3 | `source/native/pda_core.c:98-134` | Слоты лога не освобождаются: при >16 когда-либо логирующих TID возможна молчаливая потеря диагностических строк; при переиспользовании TID новый поток может унаследовать частичный `len` старого слота | **CLOSED (2026-12-24, решение владельца):** исправлено в `3aca70d` (`log_slot_lock` + переиспользование idle-слотов, сброс `tid`/`len`); CI 51551636305 (89 host, 71 Lua, verify PASS), GOG hidden G-108a/b PASS, Steam visible G-202k PASS; финальная ревизия Muse Ember 1.1 `173ef9f..3aca70d` PASS WITH CONDITIONS, отчёт принят владельцем; остаточные усиления (конкурентный стресс-тест и т.п.) — принятые ограничения/waiver. Ранее OPEN P3 |
| PDAR-019 | R-05 | P3 | `source/native/ue4ss_main.lua:15-27,34-35` | `has_parent_component` проверяет только захваченный префикс `win64`: сегмент `<mod>=".."` не проверяется (отбрасывается при построении пути), drive-relative форма `X:..` не распознаётся; junction/symlink строковой проверкой не ловятся | **CLOSED (2026-12-24, решение владельца):** исправлено в `3aca70d` (`is_absolute_windows_path`, `has_dot_component` по полному пути, +6 negative Lua-тестов, 71 Lua PASS); CI 51551636305, GOG hidden G-108a/b PASS, Steam visible G-202k PASS; финальная ревизия Muse Ember 1.1 PASS WITH CONDITIONS, отчёт принят владельцем; junction/symlink вне лексической проверки — принятое ограничение/waiver. Ранее OPEN P3 |
| PDAR-020 | R-06 | P3 | `source/native/build.sh:24-26`, `tools/verify_native_build.py` | Grep-проверка SSP только для `pda_core.c` в asm до линковки; верификатор финальных PE не проверяет SSP-токен; энтропия cookie (QPC/tick/PID/TID/адреса + mix64) не криптографический RNG; ручная MSVC-сборка вне CI не проверена | **CLOSED (2026-12-24, решение владельца):** основной критерий исправлен в `3aca70d` (ASM-проверки cookie/check трёх TU + PE-верификатор 33/1/2); CI 51551636305 (89 host, 71 Lua, verify PASS), GOG hidden G-108a/b PASS, Steam visible G-202k PASS; финальная ревизия Muse Ember 1.1 PASS WITH CONDITIONS, отчёт принят владельцем; CSPRNG/MSVC/per-TU `pda_policy.c` — необязательные остаточные усиления/waiver. Ранее OPEN P3 |

- **Внешние обязательные проверки (ревизией не заменены):** Steam 2.1.5 на
  `173ef9f` (UE4SS и ASI), 2ч+ soak и полная 16-комбинационная матрица на
  новом SHA (матрица выполнена только на `2bf5cd2`), контроль
  памяти/производительности вне hidden-idle.
- `PDAR-001` остаётся **OPEN/P1** (исходный 101-модовый профиль ESR-076,
  собственный REPRO/root cause 1.1). Отдельные GitHub Issues для
  PDAR-018/019/020 не создавались: находки независимой AI-ревизии
  отслеживаются в D04-отчёте и реестре (как D04-находки PDAR-003..012).
  Ревизия не является разрешением на релиз и не закрывает игровые ворота;
  баллы не менялись (**78/100 (78%)**).

---

## Решение владельца по D04-дельта-ревизии `173ef9f` (2026-12-24)

- Владелец **принял отчёт** Muse Ember 1.1 по дельте `2bf5cd2..173ef9f`
  (`PASS WITH CONDITIONS`) и согласованный план (ответ «ок, согласен» на
  рекомендацию принять отчёт, закрыть `PDAR-011/015/016` и исправить
  остаточные P3 в следующей сборке).
- **`PDAR-011`, `PDAR-015`, `PDAR-016` — CLOSED (2026-12-24):**
  FIXED-SOURCE + HOST-PASS (CI 51541357061/51541657978: 89 host, 65 Lua,
  `NATIVE BUILD VERIFY: PASS`) + Windows host-load smoke OFF-024 + GOG 2.1.0
  hidden G-107a/G-107b (UE4SS/ASI PASS) + независимая D04-дельта-ревизия
  Muse Ember 1.1 `PASS WITH CONDITIONS` (принята владельцем). Остаточные
  наблюдения R-04/R-05/R-06 выделены в отдельные `PDAR-018/019/020` и
  закрываются отдельно (см. ниже).
- Закрытие этих P3-пунктов **не является разрешением на релиз** и не
  отменяет внешние ворота (Steam 2.1.5, 2ч+ soak/полная матрица на целевом
  SHA, производительность/память, `PDAR-001` OPEN/P1).

---

## D04-финальная дельта-ревизия `3aca70d` (Muse Ember 1.1, 2026-12-24)

- **Отчёт:** `quality/results/2026-12-24-D04-ai-security-review-3aca70d-delta.md`.
- **Ревизор:** Muse Ember 1.1 (отдельная модель/агент, read-only; дельта
  `173ef9f..3aca70d`, замороженный runtime-SHA
  `3aca70ddd99ad750b351f345b2ef7dad11cdd492`; HEAD `3aca70d`). Ревизор не
  менял файлы, не собирал/не запускал игру; сверил артефакты CI
  (`6ff0a343…` ASI, `dac89e2e…` UE4SS, core 60 928 Б `790a64ab…`,
  `main.lua` == HEAD, SSP-счётчики 33/1/2).
- **Вердикт: PASS WITH CONDITIONS**; новых P0/P1/P2 и блокирующих P3 нет;
  `PDAR-018` (R-04 слоты лога), `PDAR-019` (R-05 строгость Lua-пути),
  `PDAR-020` (R-06 SSP-проверка всех трёх PE) — **FIXED в объёме дельты**;
  прежние исправления `PDAR-011/015/016` и ограничения не ослаблены.
- **Условия/закрытие:** закрытие `PDAR-018/019/020` — только принятием
  настоящего отчёта владельцем; игровое подтверждение `3aca70d` (GOG hidden
  циклы UE4SS/ASI) требовалось до допуска дельты как игрово проверенной —
  выполнено в G-108a/G-108b (см. `quality/TEST_MATRIX.md`; оба PASS:
  UE4SS 125,5 с, 62 строки лога все CRLF, transient `PDA_TICK_SLOT_REJECT`
  + `PDA_PREWARM_DEFER` пережит; ASI 138,5 с, 64/65 строк все CRLF, 0
  ошибок; окружение восстановлено).
- **Остаточные документированные усиления (не блокируют дельту, решение
  владельца до стабильного релиза):** CSPRNG-энтропия cookie и ручная
  MSVC-сборка вне канонической clang/LLD CI; per-TU (а не per-PE)
  гранулярность SSP-проверки `pda_policy.c`; junction/symlink и trailing
  dot/space вне лексической Lua-проверки при доверенной локальной раскладке;
  специализированный конкурентный стресс-тест лога.
- **Внешние обязательные ворота не заменены:** Steam 2.1.5 на `3aca70d`
  (UE4SS и ASI), 2ч+ soak и полная матрица на новом SHA (доказательства
  `173ef9f`/`2bf5cd2` не переносятся), контроль памяти/производительности
  вне hidden-idle; `PDAR-001` остаётся **OPEN/P1**. Ревизия не является
  разрешением на релиз; баллы не менялись (**78/100 (78%)**).

### Статусы PDAR-018/019/020 после финальной ревизии и GOG G-108a/G-108b

| ID | Reviewer ID | Severity | Статус | Доказательство |
|---|---|---|---|---|
| PDAR-018 | R-04 | P3 | **FIXED-SOURCE; HOST-PASS (CI); GOG hidden G-108a/b PASS; независимая ревизия PASS WITH CONDITIONS; Steam visible G-202k PASS; CLOSED 2026-12-24 (отчёт принят владельцем, ограниченный waiver остаточных усилений)** | `3aca70d`: `log_raw` под `log_slot_lock`, переиспользование idle-слотов (`len==0`) со сбросом `tid`/`len`, порядок локов `log_slot_lock → log_lock`, атомарный `WriteFile`; CI 51551636305 (89 host, 71 Lua, verify PASS); хвостовые окна (16 mid-line потоков / TID reuse после аварийного завершения / конкурентный стресс-тест) задокументированы как остаточные усиления |
| PDAR-019 | R-05 | P3 | **FIXED-SOURCE; HOST-PASS (CI); GOG hidden G-108a/b PASS; независимая ревизия PASS WITH CONDITIONS; Steam visible G-202k PASS; CLOSED 2026-12-24 (отчёт принят владельцем, ограниченный waiver junction/symlink)** | `3aca70d`: `is_absolute_windows_path`, `has_dot_component` по полному пути, проверка `dll`/`src` до regex, запрет fallback для абсолютного некорректного source; +6 negative Lua-тестов (71 Lua PASS); junction/symlink вне лексической проверки задокументированы |
| PDAR-020 | R-06 | P3 | **FIXED-SOURCE (основной критерий); HOST-PASS (CI); GOG hidden G-108a/b PASS; независимая ревизия PASS WITH CONDITIONS; Steam visible G-202k PASS; CLOSED 2026-12-24 (отчёт принят владельцем, ограниченный waiver CSPRNG/MSVC/per-TU)** | `3aca70d`: ASM-проверки cookie/check для `pda_core.c`/`pda_asi_loader.c`/`pda_ue4ss_loader.c`, негативная проверка `pda_security.c`; `verify_native_build.py` находит guard-рутину и считает прямые `call` в `.text` всех трёх PE (33/1/2); CSPRNG/MSVC/per-TU `pda_policy.c` — необязательные остаточные усиления |

---

## Наблюдение 2026-12-24 (G-108c, soak `3aca70d`, owner-approved early stop)

- На dev-SHA `3aca70d` выполнен GOG 2.1.0 hidden soak (UE4SS 3.0.1 Beta #0,
  полный локальный 13-модовый профиль + `PDALifecycleProbe`,
  `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, artifact UE4SS
  `dac89e2e…`) с лимитом 7200 с и досрочной остановкой по решению
  владельца при отсутствии тенденций утечки/деградации после ≥30 мин.
  Workdir `pda_soak2_UE4SS_a1_s3_d1_20261224-123659`.
- Досрочная остановка `Phase=owner_early_stop`: **4496,1 с от `PDA_READY`**
  (~74,9 мин; 4530,9 с всего); 848 CSV-сэмплов; `PDAReady.log` 942 строки
  все `CRLF`, 0 ошибок/`PDA_*REJECT`/timeout/conflict; `PDA_DIAG` 895,
  `state=0 live=1 stable=452`; `UE4SS.log` 129 752 Б, 3 строки моста,
  0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/
  AOB/`ACCESS_VIOLATION`; полный теневой цикл после загрузки мира; private
  14 572→14 956 МБ (блочные средние 10–30 мин 14 534→14 586; 65–75 мин
  14 883→14 901; пик загрузки 15 783 МБ), WS 20 323→14 103 МБ, threads
  190–191, handles 9075–9086; сохранения/конфиги/логи/`mods.txt`
  восстановлены (`GOGSavesRestored/SaveCfgUnchanged/S2AeRestored/
  ModsTxtRestored/UeLogRestored/PdaLogRemoved/RuntimeClean=true`,
  `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`).
- **Ограничение:** полные 7200 с не выдержаны; это owner-approved early
  stop (≥30 мин без тенденций утечки/деградации). Вспомогательный монитор
  harness не сработал на 30-й минуте (ошибка разбора даты/поиска живого
  лога), снимок снят вручную на ~74-й минуте; после проверки создан
  `owner_early_stop.flag`. `PDAR-001` остаётся **OPEN/P1**; Steam/ASI/
  полная матрица/производительность на `3aca70d` — NOT RUN; баллы
  78/100 без изменений.

---

## Наблюдение 2026-12-24 (G-202i/G-202j, Steam 2.1.5 visible 15 мин `3aca70d`)

- Две видимые 15-минутные попытки Steam 2.1.5 UE4SS на `3aca70d` (artifact
  `dac89e2e…`) с текущим Steam-профилем владельца (~100 Vortex-источников /
  13 UE4SS-модов, включая `NoTutorialTab`, `RIP`, `ZoneMessages`,
  `ZoneRanking`, `DLFR`, `FactionMatrix`, `FJStart`,
  `FraktionsBeitrittNative`, `iDekMoreQuickSlots`, `InventoryTabs`,
  `ExpSystemRanks 2.6.1`, `ESRZoneRankingBridge`):
  - G-202i (`…140056`): ошибка тайминга harness (P отправлен до splash),
    Phase `timeout` 913,7 с, игра осталась на титульном экране;
  - G-202j (`…141902`): `key p` через приватный DeskDive после splash
    (14:19:39), появился экран загрузки/совет №77, но к 14:22:53 снова
    титульный экран «Для продолжения нажмите любую кнопку»; `FMTX` heartbeat
    0/169 cells live, мир/HUD не загрузились, Phase `timeout` 903,9 с.
- Наш мод во втором прогоне отработал fail-closed: `PDA_READY`, 3
  `PDA_REFLECT_FUNCTION`, 3 строки моста, `PDA_CONTEXT_STABLE`,
  `PDA_PREWARM_OK`, `PDA_SHADOW_DEFER hud_not_ready count=0 cap=0` →
  `PDA_SHADOW_TIMEOUT`; 0 ошибок Lua/AOB/reflection/SNAPSHOT/
  ACCESS_VIOLATION (`PDAReady.log` 18 043 Б, `UE4SS.log` 116 593 Б).
  Окружение восстановлено (`SavedOriginalUnchanged=true`, `RuntimeClean=true`,
  `Leftovers=[]`, `CleanupErrors=[]`, `Errors=[]`, `EnvRestored=true`),
  Steam runtime/`mods.txt` чистые, `Stalker2*` 0, очередь `idle`.
- Полный теневой цикл на Steam не выполнен; причина возврата на титульный
  экран не локализована (вероятно, текущий 100-модовый Steam-профиль/
  сохранение; без нашего мода контроль не запускался). `PDAR-001` остаётся
  **OPEN/P1**; Steam 2.1.5 на `3aca70d` (UE4SS/ASI), полная матрица,
  производительность не закрыты. Баллы 78/100 без изменения; требуется
  решение владельца: принять ограниченный fail-closed smoke как waiver или
  диагностировать загрузку профиля/сохранения перед повтором.

---

## Решения владельца 2026-12-24 (G-202k, закрытие остатка, waiver)

- **G-202k — PASS (GAME-PASS для сценария):** Steam 2.1.5 visible, UE4SS,
  artifact `3aca70d` SHA256 `dac89e2e…`, текущий Steam-профиль владельца
  (~100 Vortex-источников / 13 UE4SS-модов, включая `NoTutorialTab`, `RIP`,
  `ZoneMessages`, `ZoneRanking`, `DLFR`, `FactionMatrix`, `FJStart`,
  `FraktionsBeitrittNative`, `iDekMoreQuickSlots`, `InventoryTabs`,
  `ExpSystemRanks 2.6.1`, `ESRZoneRankingBridge`), `AutoShadow=1,
  ShadowSeconds=3, Diagnostics=1`, max 15 мин; workdir
  `pda_steam_visible2_UE4SS_a1_s3_d1_20261224-144844`. Владелец нажал
  клавишу сам (`keys=0` у harness), `Phase=success`, 904,0 с; цикл завершён
  на 203,3 с; `PDAReady.log` 241 строка все CRLF (`BareLF=0`, `NUL=0`),
  `PDA_REFLECTION_NAMES_OK=1`, 3 `PDA_REFLECT_FUNCTION`, 3
  `PDA_CONTEXT_STABLE`, `AUTO_QUEUED=1`, `PDA_PREWARM_OK=1`,
  `SHADOW_BEGIN_3000MS=1`, `SHADOW_MODE_FOREGROUND=1`, `PDA_SHADOW_ACTIVE=1`,
  `SHADOW_RESTORED reason=closed=1`, `PDA_SHADOW_DONE=1`, `PDA_DIAG` 174,
  `OPENVIEWS` 2; 15 транзиентных `PDA_TICK_SLOT_REJECT` пережиты, 0
  `PDA_PREWARM_REJECT`/timeout/conflict/exception; `UE4SS.log` 119 614 Б:
  3 строки моста, 0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок
  `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`/`Fatal`; `FJSTART page 'My
  Faction' built=1`, `FMTX` 156/169 cells live `source game` до конца;
  окружение восстановлено (`SavedOriginalUnchanged=true`,
  `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `Errors=[]`,
  `EnvRestored=true`), Steam runtime/`mods.txt` чистые, `Stalker2*` 0,
  очередь `idle`. G-202i/G-202j сохранены как неудачные harness-попытки.
- **Решение владельца (2026-12-24):** после успешного G-202k оставшиеся
  пункты считаются выполненными; G-108c early stop (4496,1 с) считается
  выполнением 2ч-вопроса.
  - **`PDAR-018`, `PDAR-019`, `PDAR-020` — CLOSED (2026-12-24):**
    финальный отчёт Muse Ember 1.1 по дельте `173ef9f..3aca70d`
    (`PASS WITH CONDITIONS`) принят владельцем; источник/CI/host/GOG
    G-108a/b/Steam G-202k PASS; остаточные усиления (CSPRNG/MSVC, per-TU
    `pda_policy.c`, junction/symlink, конкурентный стресс-тест лога)
    задокументированы как принятые ограничения/решение владельца.
  - **`PDAR-001` — CLOSED по решению/waiver владельца (2026-12-24):**
    положительный контроль `3aca70d` в Steam 2.1.5 на 100-модовом профиле с
    ключевыми модами инцидента (включая `NoTutorialTab`, `RIP`,
    `ZoneMessages`, `ZoneRanking`, `DLFR`, `FactionMatrix`, `FJStart`,
    `FraktionsBeitrittNative`, `iDekMoreQuickSlots`, `InventoryTabs`) —
    полный теневой цикл, 0 ошибок Lua/AOB/reflection/ACCESS, 15 мин
    стабильно. **Остаточный риск/ограничение:** исходный GOG 2.1.0
    101-модовый профиль ESR-076 и собственный негативный REPRO 1.1/root
    cause не воспроизводились; владелец принял это как достаточное
    основание для закрытия. Issue #1 закрыт 2026-12-24
    ([comment](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/1#issuecomment-8032512425)).
  - **Owner waiver по полной матрице/производительности/Steam ASI:**
    полная 16-комбинационная матрица и замеры производительности/памяти вне
    hidden-idle на `3aca70d` отдельно не выполнены; Steam ASI на `3aca70d`
    отдельно не перезапускался (есть GOG ASI G-108b на `3aca70d` и прежний
    Steam ASI G-202h на `2bf5cd2`). Владелец заменил их успешным
    15-минутным видимым Steam-прогоном G-202k; как «измеренные» эти
    проверки не заявляются.
- **Баллы/статус:** +1 B6 (`PDA-WI-008b` 16/16 DONE, B6 20/20); итог
  **79/100 (79%)**; веса прежние; стадия 3/7, полностью завершены 2/7; B7
  1/5 — релизная упаковка RU/EN, prerelease/публичные URL, финальные ворота
  и явное одобрение владельца NOT DONE. Публичный релиз/Nexus/prerelease не
  выпускались; закрытие P3/PDAR-001 не является разрешением на публикацию.

## PDAR-021 — Vortex устанавливает UE4SS-редакцию prerelease `v1.2-alpha1-test-3aca70d` как `scripts` и не разворачивает `PDANativeCore.dll`

| Поле | Значение |
|---|---|
| **ID** | PDAR-021 |
| **Статус** | **CLOSED (2026-12-24, решение владельца + подтверждение логами test3).** Ранее: FIXED-PACKAGING (test2/test3); закрыто после подтверждения владельцем («закрой PDAR-021») и проверки логов GOG-сессии test3 (`PDA_READY`/`PDA_DISCOVERY_OK`/`PDA_PREWARM_OK`, `PDANativeCore.dll` развёрнут и работает; `CORE_LOAD` отсутствует); 2 приостановленных балла B7 восстановлены |
| **Приоритет** | P1 для тестового кандидата/поставки через Vortex: мод не запускает нативное ядро и не выполняет prewarm/shadow; runtime-код `3aca70d` не падает |
| **Дата регистрации** | 2026-12-24 |
| **Источник** | Сообщение владельца в чате (3 теста на GOG 2.1.0 через Vortex: нажатие клавиши на экране загрузки, немедленное открытие КПК, вкладки прогружаются после открытия); локальные логи GOG/Vortex (только чтение) |
| **Затронутая версия/сборка** | prerelease `v1.2-alpha1-test-3aca70d` (runtime `3aca70d`), `PDA-Ready-1.2-Alpha1-UE4SS-test.zip` 35 005 Б SHA256 `dac89e2ecca4f87662ffb55d179da2bc72e39fb0345a8ac4acb75b3b27e1aefd` |
| **Окружение** | Windows, GOG 2.1.0 (`Stalker2-Win64-Shipping.exe` 174 852 656 Б), UE4SS v3.0.1 Beta #0 (`1ba38db4`), видимый рабочий стол владельца, Vortex (`hardlink_activator`, staging `D:\Vortex Mods\stalker2heartofchornobyl\PDA-Ready-1.2-Alpha1-UE4SS-test`), профиль владельца с ~100 источниками/модами UE4SS |
| **Симптомы** | 3 цикла загрузки/игры: после экрана загрузки владелец сразу нажимал клавишу, мир загружался, сразу открывал КПК — вкладки прогружались только после открытия, эффекта раннего прогрева нет; ошибок/вылетов игры нет |
| **Ожидаемое поведение** | Vortex устанавливает UE4SS-ZIP с сохранением всех 5 файлов (`Stalker2/Binaries/Win64/PDANativeCore.dll` и `.../ue4ss/Mods/PDALifecycleProbe/...`), ядро стартует, пишет `PDA_DISCOVERY_BEGIN`/`PDA_READY`/`AUTO_QUEUED`/`PDA_PREWARM_OK` (и теневой цикл при готовности HUD); КПК прогрет до первого открытия |
| **Фактическое поведение/доказательства** | `PDAReady.log` 39 Б: единственная строка `PDA_BOOTSTRAP_FAILURE UE4SS CORE_LOAD` (CRLF); в `ue4ss/UE4SS.log` при старте: `Starting Lua mod 'PDALifecycleProbe'`, 3× `[PDA] Native command symbol missing: PDA_LuaShadowTest3/5/Abort`, `[PDA] Native bootstrap invoked (not a readiness check); see Win64/PDAReady.log`; в `Win64` отсутствует `PDANativeCore.dll`; развёрнутый `ue4ss/Mods/PDALifecycleProbe` содержит только 3 файла в `Scripts` (`main.lua`, `PDABootstrap.dll`, `ShadowConfig.txt`), нет `enabled.txt`; Vortex deployment JSON: `modType=stalker2heartofchornobyl-scripts`, `added=3`; Vortex log: `determined mod type {"modType":"stalker2heartofchornobyl-scripts"}`, `extraction completed {"instructions":3}`. В логе игры 3 цикла; `PDA_READY`/`PDA_PREWARM_OK`/`SHADOW_*` отсутствуют; `FMTX` фиксирует сборки вкладок `build #1/#2/#3` только после открытия КПК |
| **Причина и уверенность** | **Подтверждена (высокая):** архив UE4SS-кандидата не содержит `.pak`/combo-маркер и в корне имеет `Stalker2/...`; установщик Vortex `stalker2heartofchornobyl-ue4sscombo` (приоритет 29) требует `.lua`+`.pak`+папку `Stalker2` и сохраняет все пути; без маркера срабатывает `stalker2heartofchornobyl-scripts` (приоритет 39), который копирует только файлы внутри каталога `Scripts` (родитель `PDALifecycleProbe`) и отбрасывает `Stalker2/Binaries/Win64/PDANativeCore.dll` (а `enabled.txt` убирает логика UE4SS load order). `PDABootstrap.dll` загружается, но `PDANativeCore.dll` отсутствует → `CORE_LOAD`. В базовой проверке `3aca70d`/CI этой проблемы нет (артефакт был корректен для ручного/скриптового staging, но не для Vortex-установщика) |
| **Исправление (план/критерий)** | Упаковать оба runtime-ZIP (UE4SS и ASI) в Vortex-совместимом combo-формате: добавить пустой `Stalker2/Binaries/Win64/VortexComboMarker.pak` (как в ESR-ZoneRanking-Bridge) и явные directory entries; проверить, что Vortex-установщик выбирает `ue4sscombo` и сохраняет все файлы; опубликовать **новый** prerelease (не перезаписывать `v1.2-alpha1-test-3aca70d`), проверить публичные URL, локальные копии/`.url`; повторить GOG-тест владельцем и убедиться, что `PDAReady.log` содержит `PDA_DISCOVERY_BEGIN`/`PDA_READY`/`PDA_PREWARM_OK`, а не `CORE_LOAD` |
| **Регрессионный тест** | Негативный контроль: старый ZIP → Vortex `scripts`/3 файла/`CORE_LOAD`; позитивный: новый ZIP → Vortex `ue4sscombo`, 5+ файлов включая `PDANativeCore.dll`; после запуска GOG `PDAReady.log` с discovery/ready/prewarm; НЕ закрывать до подтверждения владельцем/логом |
| **GitHub Issue** | [#4](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/4) (**CLOSED 2026-12-24**; comment https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/4#issuecomment-8039214567) |
| **Исправление (выполнено 2026-12-24)** | Добавлен `tools/package_native_vortex.py` (валидация стадий + пустой `Stalker2/Binaries/Win64/VortexComboMarker.pak` + явные directory entries + проверка условий combo-установщика Vortex); runtime-бинарники не менялись (`3aca70d`). Опубликован новый prerelease `v1.2-alpha1-test2-3aca70d` (tag `93fc1303…` → commit `13cfc63`, release id `496108852`, «NOT FINAL RELEASE»): UE4SS ZIP 35 133 Б `9f18f26f…`, ASI ZIP 32 295 Б `33d1f4ae…`, Source ZIP 430 475 Б `3e7efaa2…`, SHA256SUMS, notices; все 5 публичных URL проверены без авторизации (HTTP 200, размер/SHA256 совпали). Локальные/D-копии с `.url`: `Downloads\PDA-Ready-1.2-Alpha1-test2-3aca70d` и `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-test2-3aca70d`. Старый prerelease/папки test1 сохранены как история; в release notes test2 указано удалить/отключить test1 перед установкой. Итерация 22: по запросу владельца combo-маркер переименован в уникальный `PDAReadyComboMarker.pak` (0 Б), чтобы не конфликтовать с `ESR-ZoneRanking-Bridge` (`VortexComboMarker.pak`); опубликован test3 `v1.2-alpha1-test3-3aca70d` (tag→`88cc696`, CI 51593017312 success, release id `496143394`, prerelease): ASI 32 299 Б `4527d62e…`, UE4SS 35 137 Б `bd6e2d9f…`, Source 441 214 Б `334331cd…`; публичные URL проверены HTTP 200/размер/SHA256; локальные/D-копии test3; test2/test1 сохранены; ожидается проверка владельцем |
| **Попытки/история** | 2026-12-24: 3 теста владельца на GOG 2.1.0 с test1 — мод не активировался (`CORE_LOAD`), prewarm/shadow не выполнялись; причина локализована по Vortex log/extension и deployment JSON; Issue #4 создан; исправление упаковки и test2 опубликованы/проверены; выявлен безобидный конфликт общего имени `VortexComboMarker.pak` с ESR-ZoneRanking-Bridge; в test3 маркер переименован в `PDAReadyComboMarker.pak`, опубликованы/проверены публичные URL; test2 по логу Vortex установился как `ue4sscombo`; ожидается повторная установка test3 через Vortex и GOG-тест владельца для закрытия |

---

## PDAR-022 — Непрерывный полный скан `GUObjectArray` в idle/conflict (регресс против 1.1 `IDLE_LIGHTWEIGHT`)

| Поле | Значение |
|---|---|
| **ID** | PDAR-022 |
| **Статус** | **CLOSED (2026-12-25, итерация 29, после проверки критериев Issue #5).** FIXED-SOURCE + HOST-PASS/CI + GAME-PASS D0-цикла/20 с idle и D0+смены мира/контроллера (`30c0a61`/`cc53fc7`, CI 51607913163/51611611562, 108 host; G-202o D1-цикл; G-202q D0+20 с idle; G-206b Alpha3 D0+20 с idle; **G-209b/c Alpha3 `643ab12` visible UE4SS+ASI: загрузка сохранения → `PDA_CONTEXT_LOST`, новый контроллер в том же `manager`, `prewarm_ok=2`/`shadow_done=2`, 0 ошибок/конфликтов/timeout, runtime/сейвы восстановлены**); Issue #5 закрыт с evidence-комментарием (CI на `643ab12`: push 51683141653/51761658761, dispatch 51683248984 — success). Ограничение: D0-лог не содержит `scan=0`, изолированный CPU worker не измерялся; остановка скана подтверждается кодом/хост-тестами и отсутствием потерь контекста/ошибок за 20 с idle и 2ч+ soak, обнаружение нового мира — G-209b/c. Runtime/баллы не менялись.
| **Приоритет** | P2 (фоновая производительность/нагрузка worker; возможный вклад в просадку FPS/лаги не доказан — см. PDAR-025) |
| **Дата регистрации** | 2026-12-24 |
| **Источник** | Анализ логов GOG-сессии владельца на test3 (`3aca70d`), только чтение; сообщения владельца о просадке FPS/лагах |
| **Затронутая версия/сборка** | dev/runtime `3aca70d`, prerelease test3 `v1.2-alpha1-test3-3aca70d` (UE4SS ZIP 35 137 Б `bd6e2d9f…`) |
| **Окружение** | Windows, GOG 2.1.0, UE4SS 3.0.1 Beta #0, профиль владельца (~100 модов), видимый рабочий стол; `Diagnostics=1` в тестовом конфиге |
| **Симптомы** | После стабилизации контекста и завершения/отключения попытки теневого окна worker продолжает полный проход `GUObjectArray`: в `PDAReady.log` постоянно `PDA_DIAG ... scan=1` (в т.ч. `state=4` после `PDA_CONFLICT_DISABLED`); в `SH_CONFLICT` цикл worker спит 5 мс и сканирует объекты непрерывно |
| **Ожидаемое поведение** | После `stable_passes>=4` и завершения попытки (или конфликта) полный скан останавливается (как `IDLE_LIGHTWEIGHT` в 1.1); worker переходит на лёгкую проверку bindings для обнаружения нового мира/контроллера; при `Diagnostics=1` допустим только медленный диагностический мониторинг |
| **Фактическое поведение** | `scan_step()` при `!scan.active` автоматически запускает новый проход; worker loop `Sleep(scan.active ? ((sh.state == SH_IDLE && consumed_count) ? 20 : 5) : 25)` не останавливает скан; при `SH_CONFLICT` Sleep=5 мс → непрерывные чтения объектов (тысячи RPM/с) |
| **Причина и уверенность** | **Подтверждена по исходникам (высокая):** `source/native/pda_core.c` — `scan_step`, `scan_finish_pass`, `worker_thread`; `stable_passes`/`consumed_count`/`SH_CONFLICT` не переводят скан в idle. Логи содержат `PDA_DIAG state=4 ... scan=1` до конца сессии |
| **Исправление (план)** | Остановить полный скан после стабилизации контекста при `Diagnostics=0`; лёгкая валидация `live_snap` bindings раз в ~500 мс и перезапуск скана при новом мире/контроллере; при `Diagnostics=1` — медленный мониторинговый скан; увеличить Sleep в idle/conflict; версия `1.2 Alpha 2` |
| **Исправление (выполнено 2026-12-24, Alpha 2)** | `source/native/pda_core.c`/`pda_policy.*`: после `stable_passes>=4` при `Diagnostics=0` полный скан остановлен; лёгкая проверка bindings раз в ~500 мс, при изменении `PDA_CONTEXT_LOST` и перезапуск скана; при `Diagnostics=1` медленный монитор (шаг 1024 объекта + 50 мс); `pda_worker_sleep_ms` 5/25/50/20/50 мс. Коммиты `6626732`, `30c0a61`; CI 51607913163 success; dispatch 51608200459 success (ASI stage 33 881 Б `66f3ced6…`, UE4SS 36 098 Б `fd8b3757…`, core 63 488 Б `28cdb51b…`); host-load smoke PASS (без игры). GOG/Steam Alpha 2 — см. отчёт итерации 23 |
| **Регрессионный тест** | Host/CI-проверки новой политики worker Sleep/скан-режима (101 check, PASS); GOG/Steam: при `Diagnostics=0` после `PDA_SHADOW_DONE`/`PDA_CONFLICT` нет постоянного скана; новый мир/контроллер обнаруживается и prewarm выполняется; worker CPU/метрики до/после — **GAME-NOT-RUN/ожидает** |
| **Критерий закрытия** | Код исправлен, host/CI зелёные на точном SHA; в реальной игре подтверждено отсутствие непрерывного скана в idle/conflict и корректное обнаружение нового мира; Issue закрыт после проверки |
| **GitHub Issue** | [#5](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/5) |
| **Попытки/история** | • 2026-12-24 (iteration 23): Issue #5 создан до исправления; CI run 51607739252 на `6626732` — **FAIL** host-тест ожидал `SH_CONFLICT`=50 мс, политика возвращала 20 мс (1/101); исправлено `30c0a61`; CI run 51607913163 — **success**; dispatch 51608200459 — success; host-load smoke PASS; G-202o (`cc53fc7`, D1) базовый цикл PASS. • **G-202q PASS** (`cc53fc7`, GOG hidden ~100 модов, `Diagnostics=0`, `-IdleAfterDoneSec 20`, workdir `...d0_20261224-185428`): `cycle_done_idle`, elapsed 107,6 с (84,1 от ready); `PDA_READY`→`PDA_CONTEXT_STABLE`→`AUTO_QUEUED`→`PDA_PREWARM_OK`→`SHADOW_BEGIN_3000MS`/`SHADOW_MODE_BACKGROUND`/`PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`; затем 20 с idle: процесс жив, `PDA_CONTEXT_LOST`=0, 0 ошибок/конфликтов/timeout, `PDA_DIAG`=0/`PDA_PERF`=0 (D0), 0 Lua/AOB/ACCESS/Crash; metrics 17 (WS max 21 763 МБ, private max 15 136 МБ); окружение/test3 восстановлены (`PreExistingRestored=true`, `Leftovers=[]`, `GameAlive=false`). Ограничение: D0-лог не содержит `scan=0`; остановка скана подтверждается кодом/хост-тестом и отсутствием ошибок/потерь контекста; изолированный CPU worker не измерялся. Issue #5 открыт до D04/принятия |
| **Закрытие (2026-12-25, итерация 29)** | Критерии Issue #5 проверены по `quality/TEST_MATRIX.md` (G-202q, G-206b, G-209b/c, G-211a–p, G-212a), D04 Alpha 3 и Alpha 3 CI `51683141653`/`51683248984`; Issue #5 закрыт с обезличенным evidence-комментарием. Runtime `643ab12` не изменялся; стабильный релиз/Nexus не одобрены; баллы 81/100 без изменений. |

---

## PDAR-023 — Auto-shadow не отменяется после реального открытия КПК (нет паритета `shadowSeenRealOpen` 1.1); late shadow и конфликт

| Поле | Значение |
|---|---|
| **ID** | PDAR-023 |
| **Статус** | **CLOSED (2026-12-25, итерация 29, после проверки критериев Issue #6).** FIXED-SOURCE + HOST-PASS/CI + GAME-PASS веток `AUTO_SKIP existing_pda` и `PDA_SHADOW_SKIP real_open` (`30c0a61`/`cc53fc7` + Alpha 3 `643ab12`, CI 51607913163/51611611562/51683141653; G-202p `AUTO_SKIP`; G-208c/d Alpha3 visible `AUTO_SKIP existing_pda`; **G-208f Alpha3 `643ab12` visible prewindow: реальный КПК открыт во время prewarm → `PDA_SHADOW_SKIP real_open`, `SHADOW_BEGIN`/`ACTIVE`/`DONE`=0, 0 ошибок/конфликтов/timeout, runtime/сейвы восстановлены**); Steam 2.1.5 ASI visible G-210a полный цикл PASS; Issue #6 закрыт с evidence-комментарием (CI на `643ab12` green). Ограничение: Steam-целевой prewindow отдельно не выполнялся (общее нативное ядро; целевая ветка подтверждена на GOG). Runtime/баллы не менялись.
| **Приоритет** | P2 (лишний late-shadow/hitch и терминальное отключение auto на сессию; память/сохранения не повреждаются) |
| **Дата регистрации** | 2026-12-24 |
| **Источник** | Анализ логов GOG-сессий владельца на test3 (`3aca70d`), только чтение; сообщение владельца о задержке вкладок после перезагрузки |
| **Затронутая версия/сборка** | dev/runtime `3aca70d`, prerelease test3 `v1.2-alpha1-test3-3aca70d` |
| **Окружение** | Windows, GOG 2.1.0, UE4SS 3.0.1 Beta #0, профиль владельца (~100 модов) |
| **Симптомы** | При уже открытом КПК или открытии во время prewindow auto-попытка повторяет `PDA_SHADOW_DEFER real_pda_open`, затем после закрытия запускает позднее `SHADOW_BEGIN_3000MS`; в сессии 17:04–17:36 после `PDA_DIAG_VIEW event=OPEN` (t_s=211) возник `SHADOW_CONFLICT_DURING_WINDOW_EXIT_GAME` → `PDA_CONFLICT_DISABLED` до конца процесса. В предыдущей сессии после `real_pda_open` shadow всё равно стартовал |
| **Ожидаемое поведение** | Как в 1.1: при существующем реальном КПК auto-режим потребляет контроллер (`AUTO_SKIP existing_pda`) и не греет/не пишет; при `PDA_PLAN_REAL_PDA_OPEN`/реальном открытии в prewindow auto-попытка отменяется (`PDA_SHADOW_SKIP real_open`) без вставки в `OpenViews`; ручные команды сохраняют контракт defer/timeout |
| **Причина и уверенность** | **Подтверждена по исходникам/логам (высокая):** в 1.1 был `shadowSeenRealOpen` и consume `existing_pda` (`runtime/1.1/.../main.lua`), в 1.2 в `pda_core.c` нет проверки реального КПК в `SH_IDLE` и отмены auto при `PDA_PLAN_REAL_PDA_OPEN`; `job_start`/worker повторяют попытку до `PDA_SHADOW_TIMEOUT` |
| **Исправление (план)** | В `SH_IDLE` (auto) проверять OpenViews/`pda_any_seen` на реальный КПК → `AUTO_SKIP existing_pda`; в `SH_PREWARM`/`SH_WAIT_START` и `job_start` (auto) при реальном открытии завершать попытку `PDA_SHADOW_SKIP real_open` без записи; manual-путь не менять; версия `1.2 Alpha 2` |
| **Исправление (выполнено 2026-12-24, Alpha 2)** | `pda_core.c`: `AUTO_SKIP existing_pda` в `SH_IDLE` (по `scan.pda_any_seen`/`OpenViews`) без prewarm/shadow; `PDA_SHADOW_SKIP real_open` в `SH_PREWARM`/`SH_WAIT_START` и `job_start` при `PDA_PLAN_REAL_PDA_OPEN` (auto, `job_result=3`); ручной путь не изменён; `pda_auto_skip_for_real_open` вынесена в `pda_policy` и покрыта host-тестами (101 check). Коммит `6626732`, CI 51607913163 success; GOG/Steam Alpha 2 — см. отчёт итерации 23 |
| **Регрессионный тест** | Host/CI-тесты политики (PASS); GOG/Steam сценарий «открыть КПК до/во время prewarm»: нет `SHADOW_BEGIN` после реального открытия, нет конфликта, `PDA_SHADOW_SKIP`/`AUTO_SKIP` в логе; повторный мир/ручные команды работают — **GAME-NOT-RUN/ожидает** |
| **Критерий закрытия** | Исправление в точном SHA + CI; GOG/Steam подтверждение отсутствия late shadow и корректного skip; Issue закрыт после проверки |
| **GitHub Issue** | [#6](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/6) |
| **Попытки/история** | • 2026-12-24 (iteration 23): Issue #6 создан; исправление `6626732`; CI 51607739252 — fail на pacing-тесте (см. PDAR-022), CI 51607913163 на `30c0a61` — success; host-load PASS; G-202o (`cc53fc7`) базовый цикл PASS. • **G-202p PASS** (`cc53fc7`, GOG hidden ~100 модов, `-OpenPdaOnHud`, workdir `...20261224-185235`): `PDA_DIAG_OPENVIEWS count=1 t_s=59` → P нажат при HUD → `PDA_CONTEXT_STABLE` `since_ready_ms=62203` → `PDA_DIAG_OPENVIEWS count=2 cap=2` (HUD+реальный `W_PDABookView_C`) → `AUTO_SKIP existing_pda controller=284828:82261`; `prewarm_ok=0`, `SHADOW_*/conflict/timeout` отсутствуют, 0 ошибок Lua/AOB/ACCESS/Crash, окружение/test3 восстановлены (`PreExistingRestored=true`, `Leftovers=[]`, `GameAlive=false`). Ветка `PDA_SHADOW_SKIP real_open` (открытие КПК в prewindow после prewarm) отдельным игровым сценарием не проверялась; host/CI покрытие есть; Issue #6 открыт до D04/принятия |
| **Закрытие (2026-12-25, итерация 29)** | Критерии Issue #6 проверены по `quality/TEST_MATRIX.md` (G-202p, G-208c/d/f, G-210a, G-211a–p), D04 Alpha 3 и CI `51683141653`/`51683248984`; Issue #6 закрыт с обезличенным evidence-комментарием. Ограничение покрытия: Steam-целевой prewindow отдельно не запускался; целевая ветка подтверждена на GOG, Steam ASI цикл — G-210a. Runtime `643ab12` не изменялся; баллы 81/100 без изменений. |

---

## PDAR-024 — Сторонние вкладки КПК пересобираются при реальном открытии после загрузки мира/сейва, несмотря на native prewarm

| Поле | Значение |
|---|---|
| **ID** | PDAR-024 |
| **Статус** | **OPEN / BLOCKED** (ограничение интеграции; не регрессия нативного ядра; требуется кооперация с модами или waiver владельца) |
| **Приоритет** | P2 (пользовательская задержка первого открытия в мультимодовом профиле; вылетов/порчи нет) |
| **Дата регистрации** | 2026-12-24 |
| **Источник** | Сообщение владельца: «после перезагрузки вкладки прогружаются с задержкой»; анализ логов GOG test3 (`3aca70d`) |
| **Затронутая версия/сборка** | dev/runtime `3aca70d`, prerelease test3 `v1.2-alpha1-test3-3aca70d` |
| **Окружение** | Windows, GOG 2.1.0, UE4SS 3.0.1 Beta #0, профиль владельца (~100 модов: FMTX/FactionMatrix, FJStart, ZoneRanking, InventoryTabs и др.) |
| **Симптомы** | Ядро успевает `PDA_READY`→`PDA_PREWARM_OK` до открытия, но `FMTX native own PDA tab added`, `FMTX cells: 196 built`, `FJSTART page 'My Faction' built`, ZoneRanking `PDA open`/`page built` появляются только в момент реального открытия КПК; после загрузки нового сейва/мира вкладки снова строятся при открытии |
| **Ожидаемое поведение** | Для цели мода — ранний прогрев должен сокращать задержку первого открытия; фактически нативные/ Lua-вкладки сторонних модов строятся только при реальном открытии |
| **Причина и уверенность** | **Подтверждена по логам (высокая), с уточнением 2026-12-24:** сторонние моды реагируют на реальное открытие/свои hooks; вставка `OpenViews` теневым окном **может** запускать их построители, если окно успевает пожить (hidden G-202o: FMTX/FJ собрали страницы в 3-с окне; видимый Alpha 2: FMTX build #1 и ZoneRanking page в 19:38:34, FMTX build #4 в кратком окне 19:44:03), но в активной игре auto-shadow часто отменяется вводом (`foreground_input`) или слишком короток, и тогда вкладки/страницы строятся только при реальном открытии; кроме того, часть модов пересобирает страницу при реальном открытии/новом view/изменении состояния (FJ `member 1`, new view `own tab missing`). Универсального API предварительного вызова и удержания результата без вмешательства в сторонние моды нет; native prewarm создаёт только `W_PDABookView_C` |
| **Исправление/обход** | В рамках ядра без изменения сторонних модов невозможно; требуется согласованный механизм/хуки с авторами целевых модов либо явный waiver владельца. Native core продолжает ранний prewarm/shadow и сокращает собственную часть задержки; не скрывать остаточную задержку |
| **Критерий закрытия** | Согласованный механизм с целевыми модами и подтверждение задержки на GOG/Steam либо явный waiver владельца с фиксацией остаточного риска |
| **GitHub Issue** | [#7](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/7) |
| **Наблюдение владельца 2026-12-24 (видимый тест Alpha 2 test1)** | Сообщение владельца в чате после видимого GOG-теста: «были фризы во время открытия ПДА + вкладки не появились заранее, мне начинает казаться что версия 0.4.0 работала лучше». Конфигурация: prerelease `v1.2-alpha2-test1-cc53fc7`, runtime `cc53fc7`, GOG 2.1.0, UE4SS 3.0.1 Beta #0, профиль владельца (~100 модов), видимый рабочий стол, `Diagnostics=0`; точные таймкоды открытий и идентичность «0.4.0» владельцем не уточнены. Логи этой сессии подтверждают повторное построение сторонних элементов при реальном открытии: `FMTX native own tab missing ... added again`, `FMTX cells: 196 built` ×6, `FJ native own tab added`, `FJSTART page 'My Faction' built`, ZoneRanking `PDA open` → `own tab missing ... added again` → `ranking page built`; вокруг открытий `ZoneRankingAsi.log` фиксирует hitch ~0.97–2.34 с (напр. #11 2344 мс, #17 1641 мс, #42 1750 мс, #48 1797 мс), а также hitch 4.7–7.3 с при загрузке новых миров. Это **подтверждение симптома PDAR-024 в видимом тесте**, а не изолированное доказательство единственной причины фризов; чистого A/B против версии «0.4.0» нет. Владелец уточнил: «1.2.1» — это последний выпущенный для проверки тестовый кандидат (**1.2 Alpha 2 test1**, `cc53fc7`), который он просил проанализировать. Таким образом, сравнение относится к **PDA Ready 1.1 (baseline Lua + `PDAWarm.dll`) против 1.2 Alpha 2 test1 (`cc53fc7`)**; мост и ESR-ZoneRanking-Bridge к претензии не относятся (ESRZR-007 снят). Статус остаётся **OPEN/BLOCKED**; баллы не меняются |

---

## PDAR-025 — Снижение FPS на 5–13% в длинной GOG-сессии (~100 модов), причина не подтверждена

| Поле | Значение |
|---|---|
| **ID** | PDAR-025 |
| **Статус** | **OPEN** (наблюдение; причина не подтверждена; отдельный Issue для A/B-проверки) |
| **Приоритет** | P2 (производительность; связь с модом не доказана) |
| **Дата регистрации** | 2026-12-24 |
| **Источник** | Анализ логов GOG-сессии владельца на test3 (`3aca70d`); жалобы/наблюдения владельца о просадке FPS |
| **Затронутая версия/сборка** | dev/runtime `3aca70d`, prerelease test3 `v1.2-alpha1-test3-3aca70d` |
| **Окружение** | Windows, GOG 2.1.0, UE4SS 3.0.1 Beta #0, профиль владельца (~100 модов), RTX 5070; замеры в фоне/без чистого A/B |
| **Симптомы** | В `ZoneRankingAsi.log` 17:27–17:34: 3101–3436 ticks/min против 3600+ до 17:26; longest tick 41–55 мс; GPU 98%, VRAM ~9.4 ГБ; с 17:08:46 ядро в `SH_CONFLICT`, auto-shadow отключён, но worker-скан оставался активным (PDAR-022) |
| **Ожидаемое поведение** | Стабильный FPS/тики на одном мире после стабилизации; фоновый мод не создаёт измеримой нагрузки при `Diagnostics=0` |
| **Причина и уверенность** | **Не подтверждена.** Возможные факторы: более тяжёлая сцена/GPU/VRAM, фоновый скан worker (PDAR-022), сторонние моды; метрики не чистые (фон/без A/B), причинную связь с модом не заявлять |
| **Исправление (план)** | Сначала исключить PDAR-022 (остановить скан в idle/conflict), затем чистый A/B на одном сохранении/локации: исправленное ядро против старого/без мода, замер FPS/tick load/CPU worker, GOG (Steam при необходимости) |
| **Критерий закрытия** | Чистый A/B-замер с воспроизводимым результатом и отделением сцены/GPU; при подтверждённой причине — исправление + регресс; при внешней причине — документированный вывод с доказательствами |
| **GitHub Issue** | [#8](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/8) |
| **Наблюдение владельца 2026-12-24 (видимый тест Alpha 2 test1)** | Владелец сообщил о фризах при открытии КПК в видимом GOG-тесте Alpha 2 test1 (`cc53fc7`, UE4SS, ~100 модов, `Diagnostics=0`). В `ZoneRankingAsi.log` в моменты открытий/построения сторонних вкладок видны hitch ~1.6–2.34 с (напр. 19:38:38 — 2344 мс, 19:39:28 — 1641 мс, 19:44:54 — 1750 мс, 19:45:37 — 1797 мс) и более длинные 4.7–7.3 с при загрузке новых миров; `UE4SS.log` в это же время фиксирует пересборку FMTX/FJStart/ZoneRanking (см. PDAR-024) и отсутствие Lua/AOB/ACCESS/Crash-ошибок. Утверждение «0.4.0 работала лучше» **отозвано владельцем**: 0.4.0 оказался не версией PDA Ready; владелец пояснил, что имел в виду «наша 1.1 была как будто стабильнее, чем 1.2.1», и уточнил, что «1.2.1» — последний выпущенный для проверки кандидат **1.2 Alpha 2 test1 (`cc53fc7`)**. Сравнение идёт между **PDA Ready 1.1** и текущей **1.2 Alpha 2 test1** (см. PDAR-030); мост не при чём. Причинная связь с ядром PDA Ready не установлена; возможный вклад PDAR-024 и сторонних модов не отделён. Статус **OPEN**, причина **не подтверждена**; баллы не меняются |

---

## PDAR-026 — Скан контекста сбрасывается при росте `GUObjectArray`; GOG hidden Alpha 2 (~100 модов) не стабилизировался за 338 с (`cycle_timeout`)

| Поле | Значение |
|---|---|
| **ID** | PDAR-026 |
| **Статус** | **CLOSED (2026-12-25, итерация 29, после проверки критериев Issue #9).** FIXED-SOURCE + HOST-PASS/CI + GAME-PASS сценария (`cc53fc742aa80017a68f3f98fc503bbba4311280`, CI 51611611562/51611757583 success, 108 host; G-202m FAIL на `30c0a61` → G-202o PASS на `cc53fc7`, GOG hidden ~100 модов, `cycle_done` 93,9 с; Alpha 3 `643ab12`: G-206b, матрица G-211a–p 16/16, soak G-212a 7260,6 с — 0 конфликтов/timeout/ошибок, контекст стабилизирован; D04 Alpha 2/Alpha 3 + addendum приняты владельцем). Issue #9 закрыт с evidence-комментарием; runtime/баллы не менялись. |
| **Приоритет** | P1 для функциональности раннего прогрева: на рабочем ~100-модовом профиле ядро не стабилизирует контекст и не запускает prewarm/shadow (падений/порчи нет) |
| **Дата регистрации** | 2026-12-24 |
| **Источник** | Собственный GOG 2.1.0 hidden-прогон Alpha 2 dev (`30c0a61`, UE4SS stage zip `fd8b3757…`), workdir `pda_matrix_UE4SS_a1_s3_d1_20261224-175833`; сырые логи только локально |
| **Затронутая версия/сборка** | dev runtime `30c0a61` (1.2 Alpha 2), артефакт `PDA-Ready-1.2-Alpha2-UE4SS-stage.zip` 36 098 Б SHA256 `fd8b3757e9dda1db340b41edf83ab1ad3b4e80bae8adbd479dcacda9e1f200c7` |
| **Окружение** | Windows, GOG 2.1.0, UE4SS 3.0.1 Beta #0, профиль владельца ~100 модов, hidden desktop, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-Cycle -WakeEnter`; TurnQueue v2, чужой Stalker2 отсутствовал |
| **Симптомы** | Мир загрузился (ZoneRanking `new world` 17:59:40, FMTX/FJStart/QuickSlots/HUD работают), но за 337,9 с после `PDA_READY` нет `PDA_CONTEXT_STABLE`/`PDA_PREWARM_OK`: все 68 `PDA_DIAG state=0 ... live=0 stable=0`, `scan=1` в 66 из 68; `PDA_DIAG_OPENVIEWS count=1 cap=2 ... t_s=281` (первый чистый проход с HUD); harness `Phase=cycle_timeout`, игра жива; 0 ошибок Lua/AOB/ACCESS/Crash; сохранения/S2AE/mods/UE4SS.log восстановлены, `PreExistingRestored=true`, `Leftovers=[]` |
| **Ожидаемое поведение** | После загрузки мира контекст стабилизируется (4 одинаковых прохода с учётом растущего массива объектов), выполняется `PDA_PREWARM_OK` и теневой цикл; как в hidden-прогоне локального 13-модового профиля (`3aca70d`, 91 с от ready) |
| **Фактическое поведение** | Полный проход скана сбрасывается при любом изменении `num`/`chunks` между шагами/в конце; при медленном проходе на ~100 модах churn не даёт завершить 4 подряд одинаковых прохода |
| **Причина и уверенность** | **Подтверждена по исходникам (высокая):** `pda_core.c` `scan_step()`/`scan_finish_pass()` требуют `chunks == scan.chunks && num == scan.num`; `scan_step` при несовпадении делает `scan_restart()` (cursor=0). Append-only рост числа объектов — штатное поведение `GUObjectArray`; сброс всего прохода не требуется для безопасности чтения, а удаления/смена chunks должны и далее сбрасывать fail-closed |
| **Исправление (выполнено 2026-12-24)** | Коммит `cc53fc7`: `pda_scan_registry_compatible(start_num,start_chunks,cur_num,cur_chunks)` в `pda_policy` — разрешён append-only рост `num` при неизменных chunks; уменьшение `num`/смена chunks по-прежнему сбрасывают проход fail-closed; используется в `scan_step`/`scan_finish_pass`. `PDA_WORKER_SLEEP_DIAG_MS` снижен с 50 до 20 мс для диагностического монитора. Host-проверок 108 (+7); CI push 51611611562 success; dispatch 51611757583 success: ASI stage 33 886 Б `56a8c364…`, UE4SS stage 36 103 Б `f8ec5118…`, core 63 488 Б `6aeaf91f…`, SSP 35/1/2, verify PASS. Повторный GOG hidden Alpha 2 на том же ~100-модовом профиле — см. отчёт/Matrix |
| **Регрессионный тест** | Host/CI-тесты `pda_scan_registry_compatible` (рост/chunks/уменьшение; PASS); **GOG hidden Alpha 2** на том же ~100-модовом профиле: `PDA_CONTEXT_STABLE`, `PDA_PREWARM_OK`, `SHADOW_*`, `cycle_done`, окружение восстановлено; негативный/pre-fix сохранён в workdir 20261224-175833 — **ожидает повторного прогона** |
| **Критерий закрытия** | Исправление в точном SHA + CI + успешный GOG hidden (и Steam при необходимости) прогон на профиле, где дефект воспроизведён; закрытие после принятия/ревизии; баллы/релиз без отдельного одобрения не меняются |
| **GitHub Issue** | [#9](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/9) |
| **Попытки/история** | • 2026-12-24: GOG hidden Alpha 2 (`30c0a61`, ~100 модов, D1) — `cycle_timeout` 360,4 с (337,9 с от ready), `live=0 stable=0` во всех 68 `PDA_DIAG`, мир/HUD работали, 0 ошибок/крашей, окружение восстановлено; Issue #9 создан до исправления (негативный контроль G-202m). • CI 51611611562 и dispatch 51611757583 на `cc53fc7` — success; core `6aeaf91f…`. • G-202n (`cc53fc7`, `...20261224-181301`): `PDA_CONTEXT_STABLE since_ready_ms=58219`, `PDA_PREWARM_OK`, `PDA_PERF prewarm ms=187`; полный цикл не завершён из-за `PDA_SHADOW_TIMEOUT` — harness остановил WakeEnter Space после prewarm, HUD/`OpenViews` count=0, 23× `PDA_TICK_SLOT_REJECT`; 0 ошибок/крашей, окружение восстановлено. Wake-loop harness исправлен (Space до `SHADOW_BEGIN`/`DONE`/timeout). • **G-202o PASS** (`cc53fc7`, `...20261224-181909`, тот же ~100-модовый профиль, D1): `Phase=cycle_done`, 93,9 с (70,5 с от ready); `PDA_CONTEXT_STABLE` (65 078 мс), `PDA_PREWARM_OK` (`prewarm ms=110`), `SHADOW_BEGIN_3000MS`/`PDA_SHADOW_ACTIVE`/`SHADOW_RESTORED reason=closed` (`shadow_end ms=3094`)/`PDA_SHADOW_DONE`; 1 транзиентный `PDA_TICK_SLOT_REJECT`, 0 конфликтов/timeout; `PDA_DIAG` 14, metrics 18 (WS max 21 259 МБ, private max 15 105 МБ); 0 ошибок Lua/AOB/reflection/ACCESS/Crash; окружение/test3 восстановлены (`PreExistingRestored=true`, `Leftovers=[]`, `GameAlive=false`). Статус: FIXED-SOURCE+HOST-PASS/CI+GAME-PASS сценария, не CLOSED до D04/принятия; Issue #9 открыт |
| **Закрытие (2026-12-25, итерация 29)** | Критерии Issue #9 проверены: фикс `pda_scan_registry_compatible` в `cc53fc7` и Alpha 3 `643ab12`, host/CI green; GOG hidden ~100 модов: негатив G-202m (`30c0a61`, `cycle_timeout`) → позитив G-202o/G-202q (`cc53fc7`, context stable/prewarm/shadow `cycle_done`), на Alpha 3 — G-206a/b, G-211a–p (16/16), G-212a (7260,6 с, 0 ошибок/конфликтов/timeout); D04 Alpha 2/Alpha 3 + addendum приняты владельцем. Issue #9 закрыт с обезличенным evidence-комментарием; runtime/баллы 81/100 без изменений. |

---

## Решение владельца 2026-12-24 (Alpha 2: принятие D04 для теста, закрытие PDAR-021, условия до stable)

Владелец согласился с рекомендацией (сообщение в чате 2026-12-24):

1. **D04-дельта-ревизия Alpha 2** (`3aca70d..cc53fc7`, OFF-034, Qwen4 Max,
   PASS WITH CONDITIONS) **принята для внутреннего тестирования Alpha 2**
   с зафиксированными условиями; это не разрешение на стабильный релиз и не
   закрывает PDAR-022/023/026.
2. **PDAR-021 (Issue #4) закрыт** по решению владельца/логам test3
   (упаковка Vortex работает: `PDANativeCore.dll` развёрнут, `PDA_READY`/
   `PDA_DISCOVERY_OK`/`PDA_PREWARM_OK`; `CORE_LOAD` отсутствует). Восстановлены
   2 приостановленных балла B7: **81/100 (81%)**, B7 3/5; stage 3/7 (2/7
   завершены). test1/test2/test3 и их локальные копии сохранены как история.
3. **PDAR-024, PDAR-025, PDAR-027, PDAR-028, PDAR-029** остаются открытыми
   условиями/ограничениями **до стабильного релиза**: для тестового Alpha 2
   они не блокируют подготовку тестового prerelease после оставшихся
   доступных hidden-проверок; для stable/Nexus требуется исправление или явный
   waiver владельца.
4. Публичный стабильный релиз/Nexus не одобрены; новый тестовый prerelease
   Alpha 2 может быть подготовлен после завершения оставшихся доступных
   hidden-проверок и с обязательной публичной проверкой URL/SHA256.

---

## PDAR-027 — R-07 (D04 Alpha 2): `AUTO_SKIP existing_pda` может пропустить прогрев при пересоздании контроллера из-за `scan.pda_any_seen`

| Поле | Значение |
|---|---|
| **ID** | PDAR-027 (R-07 отчёта D04 `2026-12-24-D04-ai-security-review-alpha2-cc53fc7.md`) |
| **Статус** | **FIXED-SOURCE + HOST-PASS/CI + GAME-PASS сценария смены контроллера после цикла (загрузка сохранения; G-209b/c)** (dev 1.2 Alpha 3, `643ab12b4a162cb4b02a0197a86400f172246dbe`; CI push 51683141653 success, 108 host/71 Lua/native verify PASS; dispatch 51683248984 success; **G-209b/c UE4SS+ASI visible D0: после цикла загрузка сохранения → новый контроллер в том же `manager=37716:1609` → новый prewarm (`prewarm_ok=2`, targets `72571:276915` / `70662:278027`) и shadow-цикл завершён, 0 ошибок/конфликтов/timeout; death-respawn отдельно не выполнялся**); **не CLOSED** до решения владельца/Issue-критериев.
| **Приоритет** | P3 |
| **Дата регистрации** | 2026-12-24 |
| **Источник** | Независимая D04-дельта-ревизия Alpha 2 (`3aca70d..cc53fc7`), ревизор Qwen4 Max (`opencode-go/qwen4-max`), read-only; отчёт `quality/results/2026-12-24-D04-ai-security-review-alpha2-cc53fc7.md` |
| **Затронутая версия/сборка** | runtime `cc53fc742aa80017a68f3f98fc503bbba4311280` (1.2 Alpha 2) |
| **Симптом/влияние** | `scan.pda_any_seen` выставляется для любого не-CDO экземпляра `W_PDABookView_C`, включая собственный предпрогретый вид, созданный `job_prewarm`; `SH_IDLE` проверяет `pda_auto_skip_for_real_open(scan.pda_any_seen, PDA_PLAN_OK)` до `worker_real_pda_open`. Если после первого успешного цикла контроллер пересоздаётся в том же мире (respawn/переход), а старый предпрогретый вид ещё жив, auto-попытка для нового контроллера может быть пропущена (`AUTO_SKIP`) без реального открытого КПК. Направление fail-safe: записи в память/prewarm/shadow не выполняются |
| **Доказательство/локализация** | `pda_core.c:1124-1125` (`scan.pda_any_seen=1`), `1957-1966` (`AUTO_SKIP` short-circuit); отчёт D04 R-07. Игровой сценарий respawn/смена контроллера после цикла не выполнялся |
| **Исправление (план)** | Не считать сам факт существования экземпляра признаком реального открытия: исключить собственный предпрогретый `sh.target_obj` из `pda_any_seen` либо требовать подтверждения через `OpenViews`; добавить host-тест и целевой игровой сценарий respawn/смены контроллера после цикла |
| **Исправление (выполнено 2026-12-25)** | В `pda_core.c` удалён `scan.pda_any_seen` (поле, сброс и установка в `scan_step`); в `shadow_worker_step` (`SH_IDLE`) auto-skip теперь требует только `worker_real_pda_open(&live_snap.manager)` — реальный открытый КПК в `OpenViews`, а не любой существующий экземпляр `W_PDABookView_C` (включая собственный предпрогретый вид). `job_start`/`PDA_SHADOW_SKIP real_open` не изменены. Коммит `643ab12`; версия маркера `1.2 Alpha 3`. |
| **Уточнение N-02 (PDAR-032)** | Пункт плана «добавить host-тест» отдельным тестом не выполнен: `source/native/tests` в дельте не изменялись (108 host-проверок); поведение автомата ядра не входит в host-сборку `pda_policy.c` и проверено независимой статической D04-дельта-ревизией Alpha 3 (PASS WITH CONDITIONS, PDAR-027 подтверждён) и остаётся под целевым игровым сценарием respawn/смены контроллера (NOT RUN). Запись обновлена явно; host-тест может быть добавлен при расширении тестового стенда. PDAR-027 не CLOSED. |
| **Критерий закрытия** | Исправление в точном SHA + CI/игровая проверка сценария либо явный waiver владельца для стабильного релиза; принятие отчёта D04 |
| **GitHub Issue** | отдельный Issue не создавался: находка независимой AI-ревизии отслеживается в D04-отчёте и реестре (аналогично PDAR-013..015) |

---

## PDAR-028 — R-08 (D04 Alpha 2): неатомарный кэш `sh.ov_*` OpenViews между worker- и game-thread

| Поле | Значение |
|---|---|
| **ID** | PDAR-028 (R-08 отчёта D04 `2026-12-24-D04-ai-security-review-alpha2-cc53fc7.md`) |
| **Статус** | **FIXED-SOURCE + HOST-PASS/CI (dev 1.2 Alpha 3, `643ab12b4a162cb4b02a0197a86400f172246dbe`; CI push 51683141653 success, 108 host/71 Lua/native verify PASS; dispatch 51683248984 success); ожидает независимой D04-дельта-ревизии/принятия и игровой проверки/смены мира — не CLOSED** |
| **Приоритет** | P3 |
| **Дата регистрации** | 2026-12-24 |
| **Источник** | Независимая D04-дельта-ревизия Alpha 2, Qwen4 Max, read-only; отчёт `quality/results/2026-12-24-D04-ai-security-review-alpha2-cc53fc7.md` |
| **Затронутая версия/сборка** | runtime `cc53fc742aa80017a68f3f98fc503bbba4311280` (1.2 Alpha 2) |
| **Симптом/влияние** | Кэш offset'а `OpenViews` (`sh.ov_prop_known`, `sh.ov_cls`, `sh.openviews_prop_off`) читается/пишется без атомарности из worker (`diagnostics_update`, новый `worker_real_pda_open`) и game-thread job (`job_start`/`do_restore`/`job_tick`, запись в `job_start`). Теоретическая гонка данных; на x64 выровненные 64-бит load/store не рвутся; практический худший исход — устаревшая пара `cls/off` и ложный defer/skip, не небезопасная запись (fail-closed проверки `read_openviews`/плана сохранены) |
| **Доказательство/локализация** | `pda_core.c:1420-1428`, `1473-1486`, `1527`, `1820`; отчёт D04 R-08; кэш существовал до дельты (worker diagnostics), дельта добавила worker-писателя в `SH_IDLE/PREWARM/WAIT_START` |
| **Исправление (план)** | Сделать кэш per-thread (worker отдельно, job отдельно) либо атомарным/однописательным; как минимум задокументировать инвариант «один класс менеджера на сессию» и проверить сценарий смены мира |
| **Исправление (выполнено 2026-12-25)** | В `pda_core.c` удалены общие поля `sh.openviews_prop_off`/`ov_prop_known`/`ov_cls` и запись из `job_start`; введены два раздельных кэша `ovprop_game_cache` (только game-thread jobs) и `ovprop_worker_cache` (только worker; `worker_real_pda_open` и `diagnostics_update` используют `worker_read_openviews`), общий `read_openviews_ex` принимает кэш явно. Кросс-поточных чтений/записей кэша нет; проверки заголовка/двойного чтения/fail-closed `read_openviews` не ослаблены. Коммит `643ab12`; версия маркера `1.2 Alpha 3`. |
| **Критерий закрытия** | Исправление в точном SHA + CI/игровая проверка сценария смены мира либо явный waiver владельца для стабильного релиза; принятие отчёта D04 |
| **GitHub Issue** | отдельный Issue не создавался: находка независимой AI-ревизии отслеживается в D04-отчёте и реестре |

---

## PDAR-029 — R-09 (D04 Alpha 2): внутренние CI-зеркала стадий без Vortex combo-маркера

| Поле | Значение |
|---|---|
| **ID** | PDAR-029 (R-09 отчёта D04 `2026-12-24-D04-ai-security-review-alpha2-cc53fc7.md`) |
| **Статус** | **FIXED-SOURCE + HOST-PASS/CI (dev 1.2 Alpha 3, `643ab12b4a162cb4b02a0197a86400f172246dbe`; CI push 51683141653 success; dispatch 51683248984 success; оба CI-артефакта стадий проверены и содержат пустой уникальный `PDAReadyComboMarker.pak`); ожидает независимой D04-дельта-ревизии/принятия — не CLOSED** |
| **Приоритет** | P3 |
| **Дата регистрации** | 2026-12-24 |
| **Источник** | Независимая D04-дельта-ревизия Alpha 2, Qwen4 Max, read-only; отчёт `quality/results/2026-12-24-D04-ai-security-review-alpha2-cc53fc7.md` |
| **Затронутая версия/сборка** | CI-артефакты стадий `PDA-Ready-1.2-Alpha2-ASI-stage`/`PDA-Ready-1.2-Alpha2-UE4SS-stage` (внутренние зеркала), `cc53fc7`; `tools/package_native_vortex.py` |
| **Симптом/влияние** | CI-артефакты (внутренние зеркала стадий) не содержат combo-маркер `.pak`; UE4SS-зеркало при установке через Vortex воспроизведёт поведение PDAR-021 (scripts-installer теряет `PDANativeCore.dll`). Публичная доставка должна идти только через `package_native_vortex.py`, который добавляет `PDAReadyComboMarker.pak`. ASI-зеркало offline UNVERIFIED для Vortex |
| **Доказательство/локализация** | `.github/workflows/ci.yml:142-156`; структура проверенных CI ZIP без `.pak`; `tools/package_native_vortex.py` добавляет маркер на этапе упаковки; отчёт D04 R-09 |
| **Исправление (план)** | Либо добавлять combo-маркер в CI-стадии перед upload, либо явно документировать (README/AGENTS/quality), что CI-зеркала — не канал установки через Vortex; для публичных кандидатов использовать только `package_native_vortex.py` |
| **Исправление (выполнено 2026-12-25)** | `.github/workflows/ci.yml` (`package` job): после `verify_native_build.py` и перед upload добавлен шаг создания пустого `Stalker2/Binaries/Win64/PDAReadyComboMarker.pak` в обеих стадиях `dist/native/stage-asi`/`stage-ue4ss`; имена CI-артефактов обновлены до `PDA-Ready-1.2-Alpha3-ASI-stage`/`-UE4SS-stage`. `tools/package_native_vortex.py`: `read_stage` принимает опциональный пустой combo-маркер в CI-стадии (непустой отклоняется) и канонически пересоздаёт его в финальном ZIP. Dispatch run 51683248984 success: артефакты `17808205557` (ASI stage zip 34 080 Б SHA256 `ca6ad6ea6de3c21c67c93436681679e56ab6fe4784553e990d89a8e48603b6cd`) и `17806718820` (UE4SS stage zip 36 297 Б SHA256 `ebcda2c109046d34a73990e0cb32e457079d124a3255be343f5c37645d8c3fcf`); после извлечения оба содержат `Stalker2/`, пустой маркер 0 Б `e3b0c442…`, core 63 488 Б `57eb350171457a92a931c8214559f173c06c7b50f4db3416e7ce01e760bec1ab`. |
| **Критерий закрытия** | Исправление или явная документация/waiver владельца для стабильного релиза; принятие отчёта D04 |
| **GitHub Issue** | отдельный Issue не создавался: находка независимой AI-ревизии отслеживается в D04-отчёте и реестре |

---

## PDAR-030 — Владелец: PDA Ready 1.1 ощущалась стабильнее, чем 1.2 (фризы при открытии КПК, вкладки не прогреты заранее); нужен A/B 1.1 против 1.2

| Поле | Значение |
|---|---|
| **ID** | PDAR-030 |
| **Статус** | **OPEN / REPORTED; видимый single-cycle A/B 1.1 vs Alpha 2 test1 vs Alpha 3 test1 выполнен (G-207b/c/d/e)** — Alpha 2 и Alpha 3 завершили видимый цикл и открытие/закрытие КПК без ошибок/крашей; Alpha 2: 14 транзиентных `PDA_TICK_SLOT_REJECT`, `shadow_end=4359` мс; Alpha 3: 0 reject, `shadow_end=3110` мс, FMTX/FJ `display reused - no rebuild`; baseline 1.1 с wake завершил цикл без ошибок (57,7 с от ready), без wake — crash `EXCEPTION_ACCESS_VIOLATION` в модуле `UE4SS` на стартовом экране (наблюдение для PDAR-001, не Alpha3); воспроизводимой регрессии Alpha 3 в одном видимом цикле нет; **закрытие требует длительного видимого теста/решения владельца**
| **Приоритет** | P2 (воспринимаемая стабильность/отзывчивость интерфейса относительно 1.1; падений/порчи данных в видимом тесте не было) |
| **Дата регистрации** | 2026-12-24 |
| **Источник** | Сообщение владельца в чате после видимого GOG-теста Alpha 2 test1 (`cc53fc7`): «забудь про мост, занимаемся нашим модом, это я напутал просто, я имел ввиду что наша 1.1 была как будто стабильнее чем 1.2.1»; ранее в той же сессии: «были фризы во время открытия ПДА + вкладки не появились заранее» |
| **Затронутая версия/сборка** | Подтверждено владельцем: последний выпущенный для проверки тестовый кандидат **1.2 Alpha 2 test1** (`v1.2-alpha2-test1-cc53fc7`, runtime `cc53fc7`; владелец назвал его «1.2.1»). Сравнение с baseline **1.1** (`baseline/1.1/PDA-Ready-Early-PDA-Initialization-1.1.zip`, SHA256 `ab5956d8…`, Lua + `PDAWarm.dll`) |
| **Окружение** | Windows, GOG 2.1.0, UE4SS 3.0.1 Beta #0, профиль владельца ~100 модов, видимый рабочий стол, `Diagnostics=0`; точные условия/время открытий 1.1 владельцем не зафиксированы |
| **Симптомы** | Субъективно 1.2 (1.2.1) ощущается менее стабильной, чем 1.1: фризы при открытии КПК, вкладки сторонних модов не выглядят готовыми заранее. В видимой сессии Alpha 2: 5 теневых окон, 1 завершено по `closed`, 4 по `foreground_input`; 21 транзиентный `PDA_TICK_SLOT_REJECT` (PDAR-002, пережиты); FMTX/FJStart/ZoneRanking пересобирали вкладки/страницы при открытии, hitch ~1.6–2.34 с; 0 ошибок Lua/AOB/ACCESS/Crash. В 1.1 иная архитектура (Lua-мод + `PDAWarm.dll`, точный профиль EXE) против единого нативного ядра 1.2 (динамический скан `GUObjectArray`, vtable-hook `GameEngine::Tick`, prewarm/shadow в ядре) |
| **Ожидаемое поведение** | На одном профиле/сохранении 1.2 не хуже 1.1 по отзывчивости/стабильности открытия КПК и отсутствию фризов; либо есть измеримое/локализованное отличие, которое можно исправить или документировать |
| **Причина и уверенность** | **Не подтверждена.** Гипотезы для проверки: (1) **разница скорости подготовки контекста/prewarm**: 1.1 использует Lua + UE4SS `FindAllOf` и `FAST_PREPARE_MS=100` (5 стабильных сэмплов ≈ 0,5–1 с после готовности карты, затем prewarm asset-load тиками по 100 мс), тогда как 1.2 сканирует `GUObjectArray` нативно по 1024 объекта за шаг с `Sleep(5 мс)` и 3 `ReadProcessMemory` на объект, требуя 4 одинаковых полных прохода; в видимой сессии Alpha 2 `PDA_CONTEXT_STABLE` достигался примерно через 23–24 с после `new world` (19:44:25→19:44:49, 19:45:11→19:45:34), в hidden G-202o `since_ready_ms=65078`. Если владелец открывает КПК раньше, в 1.2 prewarm ещё не выполнен → вкладки/страницы строятся при открытии, ощущается «менее стабильно»; (2) PDAR-024/025 — сторонние FMTX/FJStart/ZoneRanking пересобирают вкладки/страницы при открытии, а auto-shadow в 1.2 часто отменяется вводом/закрывается по `foreground_input` (в видимой сессии 4 из 5 окон); (3) 1.2 планировщик на vtable `GameEngine::Tick` даёт транзиентные `PDA_TICK_SLOT_REJECT` (21 за сессию, PDAR-002; 1.1 использовал Lua `ExecuteInGameThread`/`PDAWarm.ShadowPoll`); (4) субъективные условия сессии/несколько загрузок мира. До A/B причинную связь с модом не заявлять; уверенность в гипотезе (1) — средняя, требует подтверждения замером 1.1. **Первичный замер G-204a/G-204a2 (baseline 1.1, hidden ~100 модов, 2026-12-24):** попытка 1 new world 22:16:26 → prewarm 22:16:51.67 = 25,1 с; попытка 2 new world 22:20:52 → prewarm 22:21:19.194 = 27,0 с (14,1 с после `PLAYER_CONTEXT`), Alpha 2 ~22–24 с; радикально быстрый prewarm 1.1 в hidden **не подтверждён** (1.1 не быстрее). Полный цикл 1.1 в hidden не завершён: native `SHADOW_DEFER_HUD_NOT_READY` (`open_num=0`) несмотря на wake; 0 конфликтов/crash, Lua 1.1 показывает watchdog stall/requeue-orphan. Нужен видимый A/B или другое объяснение субъективной разницы. |
| **План проверки** | (1) Уточнить у владельца, что такое «1.2.1» и в каких действиях 1.1 ощущалась стабильнее. (2) На изолированной/штатной GOG-установке через TurnQueue v2, backup/restore сохранений и окружения: тот же профиль/сохранение/локация, 1.1 baseline против 1.2 Alpha (`cc53fc7`), одинаковые сценарии: загрузка мира/сейва, ожидание HUD, открытие КПК несколько раз, reload. (3) Сравнить: время `PDA_READY`/`PDA_CONTEXT_STABLE`/prewarm/shadow, число окон и причин завершения, `PDA_TICK_SLOT_REJECT`, hitches/задержку открытия, FPS/CPU/память, ошибки UE4SS/Lua/Crash. (4) Негативные/позитивные контроли; при выявлении регрессии 1.2 — исправить и повторить; при отсутствии — зафиксировать с доказательствами. |
| **Критерий закрытия** | Выполнен A/B и либо устранена воспроизводимая регрессия 1.2 относительно 1.1 с регрессионным тестом, либо владелец принял документированное объяснение/waiver; баллы/релиз без отдельного решения не меняются |
| **GitHub Issue** | [#10](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/10) |
| **Попытки/история** | • 2026-12-24: зарегистрировано по сообщению владельца после видимого теста Alpha 2 test1; связано с PDAR-024/025 (частные симптомы) и PDAR-002 (tick reject); A/B 1.1 vs 1.2 не выполнялся. • **G-204v (2026-12-25, видимый baseline 1.1, GOG ~100 модов, приватный DeskDive)**: игра запущена видимо, prewarm 01:59:14.958, shadow request 01:59:15.850 → native `SHADOW_DEFER_HUD_NOT_READY`; ввод через DeskDive не сработал: `Clean capture unavailable while another DeskDive window or capture is active` → `session is currently paused`; harness `visible_input_error` (204,0 с), 0 ошибок Lua/AOB/ACCESS/Crash, окружение/сейвы восстановлены. **INVALID/BLOCKED внешним DeskDive-конфликтом/paused-сессией**, не product FAIL; обход paused не выполнялся. Нужен свободный DeskDive/видимый тест владельцем. • **G-204a (2026-12-24, baseline 1.1, hidden GOG ~100 модов, `cc53fc7` не участвует)**: попытка 1 — `FAST_PREPARE_BEGIN epoch=3` 22:16:26.509 (new world 22:16:26), `PLAYER_CONTEXT` 22:16:38.418, `AUTO_QUEUED stable=12` 22:16:49.909, `PREWARM_CALL_REQUEST_END` 22:16:51.667 (25,1 с после new world), FMTX/FJ `own PDA tab added` 22:16:51.65–.66, `SHADOW_REQUEST_START` 22:16:52.473; native `SHADOW_REQUEST_ACCEPTED` → `SHADOW_DEFER_HUD_NOT_READY` (HUD/OpenViews count=0); harness остановился через ~10 с до готовности HUD/окна (PARTIAL, не FAIL продукта). Попытка 2 (**G-204a2**, workdir `pda_baseline11_UE4SS_a1_s3_d0_20261224-221940`): new world 22:20:52, `PLAYER_CONTEXT` 22:21:05.060, `AUTO_QUEUED stable=12` 22:21:17.252, `PREWARM_CALL_REQUEST_END` 22:21:19.194 (**27,0 с после new world; 14,1 с после player context**), FMTX/FJ tabs added 22:21:19.18–.19, `SHADOW_REQUEST_START` 22:21:20.037; native снова `SHADOW_DEFER_HUD_NOT_READY` (`open_num=0`), за 80 с shadow не начался; Lua watchdog stalls/`SHADOW_BACKUP_REQUEUE_ORPHAN total=500`/`SNAPSHOT_REQUEUE_ORPHAN`; harness `baseline_shadow_timeout` 175,6 с (PARTIAL, не product FAIL; hidden HUD not ready). 0 конфликтов/crash/ACCESS; 1× `Ref was not function` (22:21:31, контекст не локализован); сохранения/окружение восстановлены. Сравнение с Alpha 2 hidden G-202o (~22 с new world→prewarm) и видимой сессией (23–24 с new world→`PDA_CONTEXT_STABLE`): радикально более быстрый prewarm 1.1 в hidden **не подтверждён** (1.1 25–27 с, т.е. не быстрее); гипотеза (1) не подтверждена. Вкладки FMTX/FJ в 1.1 также добавляются при prewarm, но страницы без shadow-окна не строились; для субъективной «стабильности» нужен видимый A/B или иное объяснение. |

---

## PDAR-031 — N-01 (D04 Alpha 3): production-верификатор не принимает combo-маркер в CI-стадиях

| Поле | Значение |
|---|---|
| **ID** | PDAR-031 (N-01 отчёта D04 Alpha 3 `2026-12-25-D04-ai-security-review-alpha3-643ab12.md`) |
| **Статус** | **CLOSED (2026-12-25, решение владельца: приняты D04 Alpha 3 и addendum; фикс `64b5c01a95949dd7d198d8420f03cd69aba85a82`, локально verify PASS с пустым/без маркера и FAIL с непустым, CI push 51684649073 success, dispatch 51684704207 success с marker-empty проверкой, addendum подтвердил N-01 FIXED)** |
| **Приоритет** | P3 |
| **Дата регистрации** | 2026-12-25 |
| **Источник** | Независимая D04-дельта-ревизия Alpha 3 (`cc53fc7..643ab12`), ревизор Qwen4 Max (`opencode-go/qwen4-max`), read-only; отчёт `quality/results/2026-12-25-D04-ai-security-review-alpha3-643ab12.md` |
| **Затронутая версия/сборка** | runtime `643ab12b4a162cb4b02a0197a86400f172246dbe` (dev 1.2 Alpha 3); CI stage mirror `PDA-Ready-1.2-Alpha3-ASI-stage`/`-UE4SS-stage` |
| **Симптом/влияние** | `verify_native_build.py` не допускает `.pak` в `EXPECTED_ASI/EXPECTED_UE4SS` и в проверке «only runtime files»; CI добавляет пустой `PDAReadyComboMarker.pak` после verify, поэтому скачанное CI-зеркало Alpha 3 (с маркером) нельзя проверить production-верификатором as-is (ревизор проверял in-memory с допуском маркера). Поведение Vortex с зеркалом offline UNVERIFIED |
| **Доказательство/локализация** | `tools/verify_native_build.py:14-25, 181-187`; `.github/workflows/ci.yml:134-137`; отчёт D04 Alpha 3 N-01 |
| **Исправление (план)** | Допустить опциональный **пустой** `Stalker2/Binaries/Win64/PDAReadyComboMarker.pak` в layout/«only runtime files» верификатора (при отсутствии — как раньше; при наличии — только 0 Б), затем перепроверить верификатор на CI-зеркалах Alpha 3 |
| **Исправление (выполнено 2026-12-25)** | `tools/verify_native_build.py`: layout принимает опциональный `Stalker2/Binaries/Win64/PDAReadyComboMarker.pak` (только этот путь, только 0 Б; непустой/чужой `.pak` → FAIL), «only runtime files» допускает только его; `.github/workflows/ci.yml` (`package` job): шаг добавления маркера перенесён **до** `verify_native_build.py`, поэтому dispatch-прогон проверяет production-верификатором стадии уже с маркером. Локально: verify с пустым маркером PASS (все проверки, включая `combo marker is empty`), без маркера PASS, с непустым маркером FAIL (exit 1). CI push `51684649073` success; dispatch `51684704207` success (в логе package-job: `stage-asi combo marker is empty`, `stage-ue4ss combo marker is empty`, `NATIVE BUILD VERIFY: PASS`); артефакты Alpha3 stage ZIP 34 080 Б / 36 297 Б. Коммит `64b5c01a95949dd7d198d8420f03cd69aba85a82`. |
| **Критерий закрытия** | Исправление в точном SHA + CI/проверка верификатором извлечённых CI-зеркал с маркером; принятие отчёта D04 владельцем |
| **GitHub Issue** | отдельный Issue не создавался: находка независимой AI-ревизии, как PDAR-027..029 |

---

## PDAR-032 — N-02 (D04 Alpha 3): трассируемость плана PDAR-027 — host-тест не добавлен, не зафиксировано явно

| Поле | Значение |
|---|---|
| **ID** | PDAR-032 (N-02 отчёта D04 Alpha 3 `2026-12-25-D04-ai-security-review-alpha3-643ab12.md`) |
| **Статус** | **FIXED-SOURCE (docs; запись PDAR-027 дополнена 2026-12-25, N-02; host-тест не добавлялся, замена зафиксирована); ожидает принятия отчёта D04 владельцем — не CLOSED** |
| **Приоритет** | P3 |
| **Дата регистрации** | 2026-12-25 |
| **Источник** | Независимая D04-дельта-ревизия Alpha 3, Qwen4 Max, read-only; отчёт `quality/results/2026-12-25-D04-ai-security-review-alpha3-643ab12.md` |
| **Затронутая версия/сборка** | runtime `643ab12b4a162cb4b02a0197a86400f172246dbe` (dev 1.2 Alpha 3) |
| **Симптом/влияние** | В плане PDAR-027 было указано «добавить host-тест и целевой игровой сценарий respawn»; host-тест не добавлен (`source/native/tests` в дельте не изменялись, 108 проверок), но в записи «выполнено» это не отражено/не superseded; трассируемость план→факт неполна. Статус PDAR-027 не CLOSED, критерий закрытия не нарушен |
| **Доказательство/локализация** | Diff `cc53fc7..643ab12 -- source/native/tests` пуст; отчёт D04 Alpha 3 N-02; `quality/DEFECT_REGISTER.md` (PDAR-027) |
| **Исправление (план/выполнено 2026-12-25)** | В запись PDAR-027 добавлен явный блок «Уточнение N-02 (PDAR-032)»: host-тест поведения автомата ядра не добавлялся (`source/native/tests` не изменялись, 108 host-проверок; автомат не входит в host-сборку `pda_policy.c`), замена — независимая статическая D04-дельта-ревизия Alpha 3 (`PASS WITH CONDITIONS`, PDAR-027 подтверждён) и остающийся целевой игровой сценарий respawn/смены контроллера (NOT RUN); PDAR-027 не CLOSED. |
| **Критерий закрытия** | Запись обновлена в реестре; принятие отчёта D04 владельцем; игровой сценарий/waiver по PDAR-027 |
| **GitHub Issue** | отдельный Issue не создавался: находка независимой AI-ревизии, как PDAR-027..029 |

---

## PDAR-033 — N-03 (D04 Alpha 3 addendum): некоммитted статусы PDAR-031/032 в рабочем дереве

| Поле | Значение |
|---|---|
| **ID** | PDAR-033 (N-03 addendum к отчёту D04 Alpha 3 `2026-12-25-D04-ai-security-review-alpha3-643ab12-addendum.md`) |
| **Статус** | **CLOSED (2026-12-25, решение владельца: приняты D04 Alpha 3 и addendum; коммит/пуш `82a2027`, remote HEAD содержит статусы PDAR-031/032 и addendum, worktree чист; N-03 устранён координатором)** |
| **Приоритет** | P3 |
| **Дата регистрации** | 2026-12-25 |
| **Источник** | Повторная read-only проверка Qwen4 Max (`opencode-go/qwen4-max`) после исправлений N-01/N-02; addendum `quality/results/2026-12-25-D04-ai-security-review-alpha3-643ab12-addendum.md` |
| **Затронутая версия/сборка** | `quality/DEFECT_REGISTER.md` (рабочее дерево на `64b5c01`), runtime `643ab12b4a162cb4b02a0197a86400f172246dbe` |
| **Симптом/влияние** | Перевод PDAR-031/032 в FIXED-SOURCE и блок «Исправление (выполнено)» PDAR-031 находились только в незакоммиченных изменениях рабочего дерева (`git status: M`), в коммите `64b5c01` была только строка уточнения PDAR-027; на GitHub реестр показывал PDAR-031/032 OPEN. Ложных CLOSED не опубликовано, но изменения могли потеряться |
| **Доказательство/локализация** | `git status`/`git show --stat 64b5c01`; addendum N-03; N-01/N-02 подтверждены ревизором как FIXED по коду/прогонам производственного верификатора (с пустым маркером PASS, без маркера PASS, с непустым FAIL exit 1) и фактическому порядку шагов CI (Build → Add marker → Verify → Upload) |
| **Исправление** | Закоммитить и запушить ожидающие изменения реестра вместе с отчётом-addendum и регистрацией настоящего PDAR-033; проверить `git status` чист и remote HEAD содержит статусы PDAR-031/032. **Выполнено 2026-12-25:** коммит `82a2027` запушен в `origin/dev/1.2`; `git status` чист; в коммите — PDAR-031/032 FIXED-статусы, addendum и регистрация PDAR-033; remote HEAD `82a2027`. |
| **Критерий закрытия** | Коммит/пуш подтверждены (`git status` чист, remote SHA содержит записи), повторная проверка N-03 ревизором/координатором; принятие отчёта addendum владельцем |
| **GitHub Issue** | отдельный Issue не создавался: процессная находка независимой AI-ревизии |

---

## Решение владельца 2026-12-25 (D04 Alpha 3 + addendum приняты для внутреннего тестирования)

Владелец в чате: «принимаю D04 Alpha 3/addendum, продолжай».

1. **D04-дельта-ревизия Alpha 3** (`cc53fc7..643ab12`, Qwen4 Max, `PASS WITH
   CONDITIONS`) и **addendum** (`643ab12..64b5c01` инструментальная дельта,
   `PASS WITH CONDITIONS`, N-01/N-02 FIXED) **приняты для внутреннего
   тестирования с зафиксированными условиями**; раскрытое ограничение
   независимости (та же модель проверяла исправления своих прежних находок)
   принято владельцем. Это не разрешение на стабильный релиз/Nexus и не
   отменяет целевые игровые сценарии/внешние ворота.
2. **PDAR-031 (N-01) — CLOSED** (критерии выполнены: фикс `64b5c01`, локальные
   проверки верификатора с пустым/без/непустым маркером, CI push
   `51684649073`, dispatch `51684704207`, addendum N-01 FIXED, принятие
   владельцем).
3. **PDAR-033 (N-03) — CLOSED** (коммит/пуш `82a2027`, remote HEAD и чистый
   worktree подтверждены, addendum/статусы зафиксированы, владелец принял
   addendum).
4. **PDAR-027/028/029/032** остаются `FIXED-SOURCE + HOST-PASS/CI` +
   подтверждение D04, **не CLOSED** до выполнения критериев (игровые сценарии
   respawn/смена контроллера, смена мира, принятие/waiver); **PDAR-030**
   остаётся OPEN (видимый A/B заблокирован DeskDive); **PDAR-024/025**
   остаются условиями до stable; PDAR-022/023/026 не CLOSED.
5. Alpha 3 (`643ab12`) — dev, **не опубликован**; последний публичный
   тестовый кандидат — Alpha 2 test1 `cc53fc7`; стабильный релиз/Nexus не
   одобрены. Баллы без изменений: 81/100 (81%), B7 3/5, стадия 3/7
   (завершены 2/7). Продолжаются доступные предыгровые/игровые проверки
   Alpha 3.

---

## История изменений реестра

- 2026-12-25 (итерация 28, soak и производительность Alpha 3): **G-212a
  PASS** — 2ч+ soak `pda_matrix_UE4SS_a1_s3_d1_20261225-160222` (GOG 2.1.0
  hidden ~100 модов, UE4SS 3.0.1, Alpha 3 test1 `643ab12`, A1 S3 D1,
  `DurationSec=7230`): `Phase=completed`, elapsed 7260,6 с (2:01:00,6),
  from_ready 7230,5 с, процесс жив, `PDA_SHADOW_DONE`/closed=1,
  `PDA_CONTEXT_LOST`=0, tick reject=0, conflict/timeout=0, `PDA_DIAG`=1438,
  0 ошибок Lua/AOB/reflection/ACCESS/Crash/Crash-dirs; CSV 1363, steady-state
  (ready>=180 с, n=1323) private 13 406,6→13 810,4 МБ (max 14 078,3),
  WS 18 953,4→12 040,2 МБ, threads 190→193, handles 9142→9071, 30-мин
  плато без монотонной утечки; окружение/сейвы восстановлены. Ограничения:
  hidden, D1 (не отдельный D0-тест idle-скана), FPS не измерялся; закрытие
  PDAR-022/023/027/028/029/032, PDAR-030/024/025/001 и stable/Nexus — без
  изменений, баллы 81/100 без изменений. Отчёт:
  `quality/results/2026-12-25-iteration-28-alpha3-visible-targeted.md`.
- 2026-12-25 (итерация 28, видимые целевые сценарии Alpha 3): выполнены видимые GOG-прогоны (privately DeskDive/held-key, TurnQueue v2, runtime/сейвы восстановлены): **G-207b baseline 1.1** с wake — PASS видимого цикла/КПК (FMTX/FJ display reused); **G-207c Alpha 3 UE4SS** — PASS видимого цикла/КПК (0 tick reject, shadow_end 3110 мс); **G-207d Alpha 2 test1** — PASS цикла/КПК (14 транзиентных tick reject, shadow_end 4359 мс); **G-207e Alpha 3 ASI** — PASS (shadow_end 3000 мс, 1 tick reject); **G-208f Alpha 3 visible prewindow** — PASS `PDA_SHADOW_SKIP real_open` (реальный КПК открыт в prewindow, SHADOW_BEGIN/ACTIVE/DONE=0, 0 ошибок/конфликтов); G-208a–e — сохранённые harness-попытки (INVALID/ранний `AUTO_SKIP existing_pda`/штатный `foreground_input` abort, не product FAIL); **G-209b Alpha3 UE4SS D0+смена мира/контроллера** — PASS (`PDA_CONTEXT_LOST`, prewarm=2, shadow_done=2, 0 ошибок; контроллер 284828:82261→191204:219591 в том же manager=37716:1609); **G-209c ASI** — PASS того же сценария (контроллер 284828:82261→191433:219692, prewarm 390350:132693→70662:278027, 0 ошибок); **G-210a Steam 2.1.5 ASI visible** — PASS цикла (динамические RVA, shadow_end 3063 мс, EnvRestored=true); baseline 1.1 без wake (G-207a) — crash UE4SS ACCESS_VIOLATION на стартовом экране (наблюдение PDAR-001). Затронуты PDAR-022/023/027/028/030; статусы не CLOSED без решения владельца/Issue; баллы 81/100 без изменений. Отчёт: `quality/results/2026-12-25-iteration-28-alpha3-visible-targeted.md`.
- 2026-12-25 (итерация 27, публикация тестового кандидата): опубликован
  GitHub prerelease **`v1.2-alpha3-test1-643ab12`** (annotated tag →
  `09337217cd3da1d4c246d7689d9f6f4924cc03eb`; release id `497177399`,
  prerelease=true, draft=false, test candidate not final release; CI push
  51761658761 success на `0933721`): ASI ZIP 33 388 Б
  `335c80edb1c2b4d30e542943bb46bbc9c1e4b8007bebcf0f498ef332f160db61`,
  UE4SS ZIP 36 226 Б
  `d731355cb2a4e05d412e30a2e4b519d15ef732f287c7b9ec93b481d07b0bfe29`,
  Source ZIP 567 839 Б
  `e4e59d9d405ecaae7d900e9a0721fa9637e9a4a788b58e282403701c46b1ebbc`,
  SHA256SUMS 399 Б
  `015a3f9b06610846d25de91987a7c900486abb6565a468efec61c46e2860bf7d`,
  notices 1 687 Б `eb552c81…`; все 5 публичных URL без авторизации HTTP 200/
  размер/SHA256 совпали; runtime-корень только `Stalker2/`, уникальный пустой
  `PDAReadyComboMarker.pak` 0 Б, core 63 488 Б
  `57eb3501…bec1ab` одинаков в ASI/UE4SS; Source ZIP 101 запись, 0
  запрещённых артефактов; локальные/D-копии 12 файлов + `.url`; предыдущие
  test1/test2/test3/Alpha2 test1 не изменялись. Публикация тестового
  кандидата **не меняет статусы дефектов**: PDAR-027/028/029/032 не CLOSED,
  PDAR-030 OPEN, PDAR-024/025 OPEN/BLOCKED, PDAR-022/023/026 не CLOSED;
  stable/Nexus не одобрены; баллы 81/100 без изменений. Отчёт:
  `quality/results/2026-12-25-iteration-27-alpha3-test1-prerelease.md`.
- 2026-12-25 (итерация 26, prewindow attempts): G-206c (`…121330`) и
  G-206d (`…121528`) на Alpha 3 `643ab12` (hidden GOG ~100 модов, D1, P каждые
  2 с с `AUTO_QUEUED`) — **INVALID/harness timing miss**, не product FAIL:
  `PDA_SHADOW_SKIP real_open` не появился (окно prewarm→`SHADOW_BEGIN` ~63 мс;
  P обработан после `SHADOW_BEGIN`), conflict/timeout=0, 0 ошибок
  Lua/AOB/ACCESS/Crash; runtime/сейвы восстановлены. Ветка остаётся
  host/CI-покрытой; нужен видимый/ручной сценарий/waiver. Статусы PDAR не
  менялись; баллы 81/100 без изменений.
- 2026-12-25 (итерация 26, Alpha 3 hidden-проверки): **G-206a** ASI hidden
  smoke (`643ab12`, artifact ZIP `ca6ad6ea…`, D1, workdir
  `pda_matrix_ASI_a1_s3_d1_20261225-120609`) — **PASS `cycle_done`** 109,6 с:
  `PDA Native Core 1.2 Alpha 3`, `PDA_ADAPTER=ASI`, context stable 77 594 мс,
  prewarm 172 мс, shadow closed 3047 мс, 1 транзиентный tick reject,
  conflict/timeout=0, 0 ошибок Lua/AOB/ACCESS/Crash; runtime/сейвы
  восстановлены. **G-206b** UE4SS D0 + 20 с idle (`643ab12`, artifact ZIP
  `ebcda2c1…`, workdir `pda_matrix_UE4SS_a1_s3_d0_20261225-120816`) —
  **PASS `cycle_done_idle`** 113,5 с: `PDA Native Core 1.2 Alpha 3`, D0
  config, context stable/prewarm/shadow closed/done, 1 транзиентный tick
  reject, conflict/timeout=0, `PDA_DIAG`=0/`PDA_PERF`=0, `PDA_CONTEXT_LOST`=0
  за 20 с idle, 0 ошибок; runtime/сейвы восстановлены. Целевые сценарии
  Alpha 3 (respawn/смена контроллера, D0+смена мира, prewindow skip, Steam),
  soak/perf и видимый A/B PDAR-030 — NOT RUN/BLOCKED; PDAR-027/028/029/032 не
  CLOSED; Alpha 3 не публиковался; баллы 81/100 без изменений. Отчёт:
  `quality/results/2026-12-25-iteration-26-alpha3-hidden-checks.md`.
- 2026-12-25 (решение владельца): приняты D04 Alpha 3 (`cc53fc7..643ab12`)
  и addendum (`643ab12..64b5c01`) для внутреннего тестирования с условиями;
  раскрытое ограничение независимости принято. **PDAR-031 CLOSED**,
  **PDAR-033 CLOSED**; PDAR-027/028/029/032, PDAR-030, PDAR-024/025 остаются
  открытыми условиями/целями; Alpha 3 не публиковался; баллы 81/100 без
  изменений. Продолжение — доступные проверки Alpha 3 и целевые сценарии.
- 2026-12-25 (итерация 25, Alpha 3 hidden smoke): **G-205a** — первая
  попытка hidden smoke Alpha 3 (`643ab12`, UE4SS, ~100 модов, D1):
  `PDA_PREWARM_OK` достигнут (`prewarm ms=485`), но hidden HUD не поднялся
  (`PDA_SHADOW_DEFER hud_not_ready` → `PDA_SHADOW_TIMEOUT`), harness timeout
  223 с, 0 конфликтов/ошибок Lua/AOB/ACCESS/Crash, окружение/сейвы
  восстановлены — PARTIAL/BLOCKED, не product FAIL. **G-205b** (повтор,
  workdir `pda_matrix_UE4SS_a1_s3_d1_20261225-022203`) — **PASS `cycle_done`**
  208,6 с: `PDA Native Core 1.2 Alpha 3`, context stable 64 469 мс, prewarm
  390 мс, `SHADOW_BEGIN_3000MS`/`PDA_SHADOW_ACTIVE`/`SHADOW_RESTORED
  reason=closed` (`shadow_end ms=3734`)/`PDA_SHADOW_DONE`, tick reject=0,
  conflict=0, timeout=0, 0 ошибок, FMTX/FJ строили страницы в теневом окне;
  runtime/сейвы восстановлены (`GOGSavesRestored=true`,
  `PreExistingRestored=true`). GAME-PASS только базового hidden-цикла Alpha 3;
  PDAR-027/028/029/031/032/033 и PDAR-030 не CLOSED/OPEN; Alpha3 не
  публиковался; баллы 81/100 без изменений. Отчёт:
  `quality/results/2026-12-25-alpha3-hidden-smoke-g205.md`.
- 2026-12-25 (итерация 25, PDAR-033/N-03 fix): ожидавшие статусы PDAR-031/032
  и addendum D04 Alpha 3 закоммичены и запушены в `82a2027`; worktree чист,
  remote HEAD `82a2027` содержит PDAR-031/032 FIXED-статусы и отчёт-addendum;
  **PDAR-033 → FIXED-SOURCE (docs), не CLOSED** до подтверждения ревизором/
  владельцем. Runtime-SHA остаётся `643ab12`; баллы 81/100 без изменений.
- 2026-12-25 (итерация 25, addendum D04 Alpha 3): Qwen4 Max подтвердил
  устранение **N-01/PDAR-031 (FIXED)** и **N-02/PDAR-032 (FIXED docs)**;
  вердикт addendum — **PASS WITH CONDITIONS** (новых P0/P1/P2 нет); одна
  процессная P3 **N-03 → PDAR-033** (незакоммиченные статусы PDAR-031/032 в
  рабочем дереве). Addendum сохранён:
  `quality/results/2026-12-25-D04-ai-security-review-alpha3-643ab12-addendum.md`.
  Исправление PDAR-033 — немедленный коммит/пуш ожидающих изменений реестра;
  runtime-SHA остаётся `643ab12`; баллы 81/100 без изменений.
- 2026-12-25 (итерация 25, N-01/N-02 D04 Alpha 3): **PDAR-031** исправлен в
  `tools/verify_native_build.py` (допускается только опциональный пустой
  `PDAReadyComboMarker.pak` 0 Б) и `.github/workflows/ci.yml` (маркер
  добавляется **до** production-верификатора в package-job). Локально:
  с пустым маркером PASS, без маркера PASS, с непустым FAIL. CI push
  `51684649073` success; dispatch `51684704207` success
  (`stage-asi/ue4ss combo marker is empty`, `NATIVE BUILD VERIFY: PASS`,
  Alpha3 stage ZIP 34 080/36 297 Б). **PDAR-032** исправлен в документации
  (явное уточнение N-02 в PDAR-027). Оба — FIXED-SOURCE+CI (031) / docs (032),
  не CLOSED до принятия отчёта D04 владельцем/повторной проверки; баллы
  81/100 без изменений. Коммит `64b5c01` (+ docs).
- 2026-12-25 (итерация 25, D04 Alpha 3): независимая дельта-ревизия
  `cc53fc7..643ab12` (+docs `df314f2`) Qwen4 Max — **PASS WITH CONDITIONS**;
  новых P0/P1/P2 нет; PDAR-027/028/029 подтверждены (FIXED-SOURCE/CI, не
  CLOSED); зарегистрированы P3 **PDAR-031** (N-01: верификатор не принимает
  combo-маркер в CI-стадиях) и **PDAR-032** (N-02: трассируемость плана
  PDAR-027); отчёт `quality/results/2026-12-25-D04-ai-security-review-alpha3-643ab12.md`.
  Ограничение независимости раскрыто (та же модель проверяла свои прежние
  находки); принятие владельцем и целевые игры/ворота на `643ab12` остаются;
  баллы 81/100 без изменений.
- 2026-12-25 (итерация 25, dev 1.2 Alpha 3): исправлены P3-находки D04
  Alpha 2 в dev-коммите `643ab12b4a162cb4b02a0197a86400f172246dbe`:
  **PDAR-027** (auto-skip в `SH_IDLE` только по реальному `OpenViews`, поле
  `scan.pda_any_seen` удалено), **PDAR-028** (раздельные per-thread кэши
  `OpenViews` worker/game, общие `sh.ov_*` удалены), **PDAR-029** (CI-маркер
  в стадиях + приём пустого маркера упаковщиком). Маркер версии поднят до
  `1.2 Alpha 3`. CI push **51683141653 success**: 108 host, 71 Lua,
  `NATIVE BUILD VERIFY: PASS`; dispatch **51683248984 success**: ASI stage zip
  34 080 Б `ca6ad6ea…`, UE4SS stage zip 36 297 Б `ebcda2c1…`; после извлечения
  оба содержат `Stalker2/` и пустой `PDAReadyComboMarker.pak` 0 Б; core
  63 488 Б `57eb350171457a92a931c8214559f173c06c7b50f4db3416e7ce01e760bec1ab`.
  PDAR-027/028/029 — FIXED-SOURCE + HOST-PASS/CI, **не CLOSED** (нужна
  независимая D04-дельта-ревизия/принятие; для 027 — игровой respawn/смена
  контроллера). Новый runtime-кандидат **не опубликован**; последний
  публичный prerelease остаётся Alpha 2 test1 `cc53fc7`. PDAR-030 остаётся
  OPEN: hidden A/B 1.1 vs Alpha2 не показал преимущества 1.1 по prewarm
  (25,1–27,0 с против ~22–24 с), видимая попытка G-204v заблокирована
  DeskDive host conflict/paused (не продукт); баллы 81/100 без изменений.
- 2026-12-25 (G-204v): видимый baseline 1.1 заблокирован DeskDive
  (`Clean capture unavailable`/`session paused`), окружение восстановлено;
  запись в TEST_MATRIX, не product FAIL.
- 2026-12-25: зарегистрирован PDAR-030 (Issue #10) после уточнения владельца;
  G-204a/G-204a2 завершены PARTIAL (hidden 1.1 prewarm 25,1–27,0 с, shadow
  `SHADOW_DEFER_HUD_NOT_READY`; 0 ошибок/крашей); D04 R-07/R-08/R-09 —
  PDAR-027/028/029.

- 2026-12-24 (исправление владельца): сравнение с «0.4.0»/мостом **отозвано**;
  владелец имел в виду, что **PDA Ready 1.1 ощущалась стабильнее, чем 1.2
  («1.2.1»)**. Записи PDAR-024/025 исправлены (мост не при чём), наблюдение
  моста ESRZR-007 снято/Issue #3 закрыт; **зарегистрирован PDAR-030**
  (OPEN/REPORTED, Issue #10): нужен A/B 1.1 baseline против 1.2 Alpha на
  одинаковом профиле/сохранении; баллы не меняются (81/100 у PDA Ready,
  98/100 у моста). Требуется уточнить, что владелец называет «1.2.1».
- 2026-12-24 (уточнение владельца по «0.4.0»): «0.4.0» — это **старый мост
  ESR–ZoneRanking** (первая версия на Nexus; локально
  `legacy/ExpSystemRanks_-_ZoneRanking_Integration_Patch_v0.4.0_recovered.zip`,
  Lua-патч ZoneRanking 1.3.3 + ESR 1.0.12), а не версия PDA Ready. На GitHub
  тега/релиза 0.4.0 нет (репозиторий моста ведёт линию 0.5.x); сравнение
  владельца относится к связке старый мост/ZoneRanking 1.3.3 против текущей
  «мост 0.5.1 + ZoneRanking 1.4.5». Записи PDAR-024/PDAR-025 уточнены;
  статусы OPEN, баллы не меняются. Наблюдение о возможной регрессии моста
  зарегистрировано в репозитории `ESR-ZoneRanking-Bridge`.
- 2026-12-24 (уточнение анализа видимого Alpha 2 test1, `cc53fc7`): по логам
  `UE4SS.log`/`ZoneRankingAsi.log`/`PDAReady.log` уточнена причина PDAR-024:
  вставка `OpenViews` теневым окном запускает сторонние построители, если окно
  успевает отработать (hidden G-202o; видимые FMTX build #1 19:38:34, build #4
  19:44:03), но в активной игре 4 из 5 auto-shadow окон завершились
  `foreground_input`/были слишком короткими, поэтому вкладки/страницы
  строились при реальном открытии (FMTX build #2/#3/#5/#6, FJ page, ZoneRanking
  page; hitch ~1–2.3 с). Это остаётся PDAR-024/PDAR-025 (OPEN), не закрывается;
  баллы не меняются.
- 2026-12-24 (багрепорт владельца, видимый Alpha 2 test1 `cc53fc7`): «фризы
  во время открытия ПДА + вкладки не появились заранее; кажется, 0.4.0
  работала лучше» — зарегистрировано как наблюдение к **PDAR-024** (повторное
  проявление в видимом тесте: сторонние FMTX/FJStart/ZoneRanking вкладки и
  страницы строятся при реальном открытии; hitch ~1–2.3 с) и **PDAR-025**
  (фризы при открытии; причина не подтверждена, чистого A/B с «0.4.0» нет;
  личность «0.4.0» требует уточнения — в архиве есть только read-only
  `PDA-Lifecycle-Probe-0.4`). Оба остаются OPEN; баллы не меняются.
- 2026-12-24 (итерация 24): опубликован тестовый prerelease Alpha 2 test1
  `v1.2-alpha2-test1-cc53fc7` (tag→`bb1022c`, release id `496349027`,
  prerelease, ASI/UE4SS/Source/SHA256SUMS/notices; все 5 публичных URL
  проверены HTTP 200/размер/SHA256; локальные/D-копии 12 файлов + `.url`);
  старые test1/test2/test3 сохранены. GOG hidden перед выпуском: G-202p/q/r
  PASS; G-202s INVALID/harness timing miss; PDAR-021 CLOSED; D04 принят для
  внутреннего теста с условиями; прогресс 81/100 (81%), B7 3/5; PDAR-022/023/
  026, PDAR-024/025, PDAR-027..029 — открытые условия/до принятия; Alpha 2
  test1 не является stable/Nexus; требуется видимый тест владельца.
- 2026-12-24 (решение владельца, Alpha 2): владелец принял D04-дельта-ревизию
  Alpha 2 (`3aca70d..cc53fc7`, Qwen4 Max) для внутреннего тестирования с
  условиями; **PDAR-021 CLOSED** (Issue #4 закрыт, comment 8039214567) —
  test3 работает по логам и подтверждению владельца; восстановлены 2 балла B7
  (81/100, B7 3/5). PDAR-024/025/027..029 остаются условиями до стабильного
  релиза; Alpha 2 не публиковался.
- 2026-12-24 (итерация 23, продолжение — G-202r): **G-202r PASS** (`cc53fc7`,
  GOG hidden ASI, `PDA_ADAPTER=ASI`, ASI stage `56a8c364…`, ~100-модовый
  профиль, D1, workdir `pda_matrix_ASI_a1_s3_d1_20261224-190449`): `cycle_done`
  104,4 с (80,4 от ready), `PDA_CONTEXT_STABLE since_ready_ms=74734`,
  `PDA_PREWARM_OK 384215:131167` (`prewarm ms=235`), `SHADOW_BEGIN_3000MS`/
  `PDA_SHADOW_ACTIVE`/`SHADOW_RESTORED reason=closed` (`shadow_end ms=3000`)/
  `PDA_SHADOW_DONE`; tick reject=0, conflict/timeout=0, 0 ошибок Lua/AOB/ACCESS/
  Crash, `PDA_DIAG` 16, metrics 20 (WS max 20 872 МБ, private max 14 928 МБ),
  окружение/test3 восстановлены (`PreExistingRestored=true`, `Leftovers=[]`).
  GOG hidden Alpha 2: UE4SS G-202o/p/q PASS + ASI G-202r PASS; Steam Alpha 2,
  D0+смена мира, `PDA_SHADOW_SKIP real_open` prewindow, respawn/смена
  контроллера — NOT RUN; PDAR-022/023/026 не CLOSED до D04/принятия; PDAR-027..
  029 открыты; баллы 79/100 без изменений; Alpha 2 не публиковался.
- 2026-12-24 (итерация 23, D04 Alpha 2): независимая дельта-ревизия
  `3aca70d..cc53fc7` — **PASS WITH CONDITIONS**, новых P0/P1/P2 нет; ревизор
  **Qwen4 Max** (`opencode-go/qwen4-max`, отдельный агент/вендор; Muse Ember
  1.1 недоступна в регионе — отражено как ограничение независимости), отчёт
  `quality/results/2026-12-24-D04-ai-security-review-alpha2-cc53fc7.md`.
  Артефакты/PE/SSP 35/1/2/маркеры/108 host-проверок сверены, runtime
  заморожен. Зарегистрированы P3-наблюдения R-07/R-08/R-09 как
  **PDAR-027/028/029** (OPEN, план до стабильного релиза; отдельные Issue не
  создавались — находки AI-ревизии, как PDAR-013..015). Условия: принятие
  отчёта/закрытия PDAR-022/023/026 владельцем, целевые сценарии D0+смена
  мира, `PDA_SHADOW_SKIP real_open`, respawn/смена контроллера, GOG ASI;
  внешние ворота (Steam/матрица/soak/производительность) не заменены.
  Ревизия не является разрешением на релиз; баллы 79/100 без изменений.
- 2026-12-24 (итерация 23, продолжение — G-202q): **G-202q PASS** (`cc53fc7`,
  GOG hidden ~100 модов, `Diagnostics=0`, `-Cycle -WakeEnter
  -IdleAfterDoneSec 20`, workdir `pda_matrix_UE4SS_a1_s3_d0_20261224-185428`):
  `cycle_done_idle`, 107,6 с (84,1 от ready), `PDA_CONTEXT_STABLE`/
  `PDA_PREWARM_OK`/`SHADOW_BEGIN_3000MS`/`PDA_SHADOW_ACTIVE`/
  `SHADOW_RESTORED reason=closed`/`PDA_SHADOW_DONE`; затем 20 с idle: процесс
  жив, `PDA_CONTEXT_LOST`=0, 0 ошибок/конфликтов/timeout, `PDA_DIAG`=0,
  `PDA_PERF`=0, 0 Lua/AOB/ACCESS/Crash; окружение/test3 восстановлены
  (`PreExistingRestored=true`). PDAR-022 — FIXED + HOST/CI + GAME-PASS
  D0-цикла/20 с idle; ограничение: D0-лог не показывает `scan=0`, отдельный
  CPU worker не измерялся; Issue #5 открыт до D04/принятия. Баллы 79/100 без
  изменений.
- 2026-12-24 (итерация 23, продолжение — G-202p): **G-202p PASS**
  (`cc53fc7`, GOG hidden ~100-модовый профиль, D1, `-OpenPdaOnHud`): реальный
  КПК открыт после HUD до prewarm; `PDA_DIAG_OPENVIEWS count=2 cap=2` (HUD+
  КПК) → `AUTO_SKIP existing_pda controller=284828:82261`; prewarm/shadow не
  запускались, conflict/timeout=0, 0 ошибок Lua/AOB/ACCESS/Crash; окружение/
  test3 восстановлены (`PreExistingRestored=true`, workdir
  `pda_matrix_UE4SS_a1_s3_d1_20261224-185235`). PDAR-023 — GAME-PASS ветки
  `AUTO_SKIP existing_pda`; ветка `PDA_SHADOW_SKIP real_open` в prewindow
  отдельно не упражнялась; D04-ревизия Alpha 2 запущена отдельной моделью
  (Muse Ember 1.1 недоступна в регионе); Steam/ASI Alpha 2 — NOT RUN; баллы
  79/100 без изменений; релиз/prerelease Alpha 2 не публиковались.
- 2026-12-24 (итерация 23, GOG hidden Alpha 2 G-202n/o): G-202n (`cc53fc7`)
  — PARTIAL: `PDA_CONTEXT_STABLE`/`PDA_PREWARM_OK` подтверждены, но shadow
  timeout из-за остановки wake-harness после prewarm (HUD/OpenViews пуст,
  23× `PDA_TICK_SLOT_REJECT`), окружение восстановлено. После исправления
  wake-loop **G-202o PASS** (`cc53fc7`, ~100-модовый профиль, D1): `cycle_done`
  93,9 с (70,5 от ready), `PDA_CONTEXT_STABLE` (65 078 мс), `prewarm ms=110`,
  `SHADOW_BEGIN_3000MS`→`PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`
  (`shadow_end ms=3094`)→`PDA_SHADOW_DONE`, 1 транзиентный tick reject,
  0 ошибок/конфликтов/timeout, 0 Lua/AOB/ACCESS/Crash, окружение/test3
  восстановлены (`PreExistingRestored=true`); FMTX/FJ построили вкладки/
  страницы в теневом окне. PDAR-026 — FIXED-SOURCE + HOST-PASS/CI +
  GAME-PASS сценария (не CLOSED до D04/принятия); PDAR-022/023 базовый
  игровой цикл Alpha 2 PASS, но целевые сценарии (`Diagnostics=0` idle-stop;
  реальное открытие КПК/skip) не выполнены; Steam/D04 Alpha 2 — NOT RUN.
  Баллы 79/100 без изменений; релиз/prerelease Alpha 2 не публиковались.
- 2026-12-24 (итерация 23, PDAR-026 fix): `cc53fc7` — сканер допускает
  append-only рост `GUObjectArray` (`pda_scan_registry_compatible`; уменьшение
  `num`/смена chunks — fail-closed), `PDA_WORKER_SLEEP_DIAG_MS` 20 мс;
  host-проверок 108. CI push 51611611562 success; dispatch 51611757583 success
  (ASI stage 33 886 Б `56a8c364…`, UE4SS 36 103 Б `f8ec5118…`, core 63 488 Б
  `6aeaf91f…`, SSP 35/1/2). PDAR-026 — FIXED-SOURCE + HOST-PASS/CI, не CLOSED;
  ожидается повторный GOG hidden-прогон на ~100-модовом профиле.
- 2026-12-24 (итерация 23, GOG hidden Alpha 2): **PDAR-026 OPEN/REPRO** —
  GOG 2.1.0 hidden, ~100-модовый профиль, Alpha 2 `30c0a61`
  (`PDA-Ready-1.2-Alpha2-UE4SS-stage.zip` `fd8b3757…`): мир загрузился, но за
  337,9 с нет `PDA_CONTEXT_STABLE`/`PDA_PREWARM_OK` (`PDA_DIAG state=0 scan=1
  live=0 stable=0` в 68 сэмплах; `OpenViews count=1` только на t_s=281),
  harness `cycle_timeout`; игра жива, 0 ошибок Lua/AOB/ACCESS, окружение и
  развёрнутый test3 восстановлены (`PreExistingRestored=true`). Причина по
  исходникам: `scan_step`/`scan_finish_pass` сбрасывают проход при росте
  `GUObjectArray` (`num != scan.num`). Issue #9 создан; исправление — в
  следующем dev-коммите; PDAR-022/023 остаются FIXED-SOURCE/CI, но не CLOSED;
  Alpha 2 не является GAME-PASS и не публикуется.
- 2026-12-24 (итерация 23, результаты): **PDAR-022/023 переведены в
  FIXED-SOURCE + HOST-PASS/CI** на `30c0a61d681a6da80ba26352c847ede5183dd437`
  (CI push 51607913163 success: 101 host, 71 Lua, native verify PASS; dispatch
  51608200459 success: ASI stage `66f3ced6…`, UE4SS `fd8b3757…`, core 63 488 Б
  `28cdb51b…`, SSP 35/1/2; host-load smoke PASS без игры). Первый CI run
  51607739252 на `6626732` — fail host-теста pacing `SH_CONFLICT` (сохранён);
  исправлено `30c0a61`. `PDAR-024` (сторонние вкладки) остаётся OPEN/BLOCKED,
  `PDAR-025` (FPS) — OPEN/наблюдение; `PDAR-021` не CLOSED (логи test3
  подтверждают работу ядра, ждём подтверждения владельцем). Релиз/Nexus/
  prerelease Alpha 2 не публиковались; баллы 79/100 без изменений.
  Отчёт: `quality/results/2026-12-24-iteration-23-alpha2-idle-scan-real-open.md`.
- 2026-12-24 (итерация 23, до исправления): зарегистрированы **PDAR-022**
  (непрерывный полный скан `GUObjectArray` в idle/conflict — регресс против
  1.1 `IDLE_LIGHTWEIGHT`; Issue #5), **PDAR-023** (auto-shadow не отменяется
  после реального открытия КПК, late shadow/конфликт; Issue #6), **PDAR-024**
  (сторонние вкладки КПК пересобираются при реальном открытии после загрузки
  мира/сейва, несмотря на native prewarm; OPEN/BLOCKED; Issue #7), **PDAR-025**
  (наблюдение снижения FPS 17:27–17:34, причина не подтверждена; Issue #8).
  Записи добавлены до изменения runtime-кода; сырые логи/адреса не публикуются.
- 2026-12-24 (итерация 22): по запросу владельца combo-маркер переименован в
  уникальный `PDAReadyComboMarker.pak` (0 Б) — исключён безобидный конфликт с
  `ESR-ZoneRanking-Bridge` (`VortexComboMarker.pak`); опубликован новый
  prerelease `v1.2-alpha1-test3-3aca70d` (tag→`88cc696`, CI 51593017312 success,
  release id `496143394`, test candidate not final release): ASI 32 299 Б
  `4527d62e…`, UE4SS 35 137 Б `bd6e2d9f…`, Source 441 214 Б `334331cd…`;
  публичные URL проверены без авторизации (HTTP 200/размер/SHA256), локальные/D-
  копии test3 + `.url`; test1/test2 сохранены; баллы без изменений — 79/100
  (2 B7 приостановлены), PDAR-021 не CLOSED до подтверждения владельцем. Отчёт:
  `quality/results/2026-12-24-iteration-22-unique-combo-marker-test3.md`.
- 2026-12-24 (итерация 21): **PDAR-021** — 3 GOG-теста владельца на test1
  показали `PDA_BOOTSTRAP_FAILURE UE4SS CORE_LOAD` (Vortex определил UE4SS ZIP
  как `stalker2heartofchornobyl-scripts`, не развернул `PDANativeCore.dll`;
  G-202l FAIL — упаковка/Vortex, не native crash). Issue #4 создан. Исправление:
  `tools/package_native_vortex.py` + пустой `VortexComboMarker.pak` (0 Б) +
  directory entries; опубликован новый prerelease `v1.2-alpha1-test2-3aca70d`
  (tag→`13cfc63`, CI 51588188659 success, release id `496108852`, test
  candidate not final release): ASI 32 295 Б `33d1f4ae…`, UE4SS 35 133 Б
  `9f18f26f…`, Source 430 475 Б `3e7efaa2…`; публичные URL проверены без
  авторизации (HTTP 200/размер/SHA256), локальные/D-копии test2 + `.url`; test1
  сохранён. 2 балла B7 за упаковку/prerelease приостановлены (81→79/100, B7
  1/5); PDAR-021 не CLOSED до подтверждения владельцем в GOG. Отчёт:
  `quality/results/2026-12-24-iteration-21-pdar-021-vortex-packaging-fix-test2.md`.
- 2026-12-24 (итерация 20): новых дефектов нет. По поручению владельца
  подготовлена и опубликована предрелизная тестовая сборка 1.2 Alpha 1 для
  Vortex (runtime `3aca70d`): GitHub prerelease
  `v1.2-alpha1-test-3aca70d` (release id `496084951`, `prerelease=true`,
  «TEST CANDIDATE — NOT FINAL RELEASE») с ASI/UE4SS runtime ZIP, Source ZIP,
  `SHA256SUMS.txt`, `THIRD_PARTY_NOTICES.md`; публичные URL проверены без
  авторизации (HTTP 200, размер/SHA256 совпали), локальные копии/`.url` — в
  Downloads и D storage. `PDAR-018/019/020` и `PDAR-001` остаются CLOSED по
  решению/waiver владельца; ограничения (исходный GOG 101-профиль/негативный
  REPRO 1.1, полная матрица/производительность/Steam ASI) сохраняются.
  Ожидается GOG-проверка владельца 10–15 минут и вердикт; стабильный
  релиз/Nexus не публиковались. +2 B7 (`PDA-WI-009` 1→3/5), итог
  **81/100 (81%)**. Отчёт:
  `quality/results/2026-12-24-iteration-20-prerelease-v1.2-alpha1-test-3aca70d.md`.
- 2026-12-24 (итерация 19): **G-202k PASS** (Steam 2.1.5 visible 15 мин
  `3aca70d`, 100-модовый Steam-профиль, клавишу нажал владелец): 904,0 с,
  цикл на 203,3 с, `PDA_SHADOW_DONE`/`SHADOW_RESTORED reason=closed`, 3
  строки моста, 0 ошибок Lua/AOB/reflection/ACCESS, 241 строка лога все
  CRLF, окружение восстановлено. G-202i/j сохранены как harness-провалы.
  Владелец: 15-мин прогон успешен — остаток считаем выполненным; G-108c
  early stop (4496,1 с) зачтён как 2ч-вопрос. Закрыты `PDAR-018/019/020`
  (принят отчёт Muse Ember 1.1 `3aca70d`) и `PDAR-001` (owner waiver:
  положительный Steam-цикл; исходный GOG 101-профиль/негативный REPRO 1.1
  не воспроизводились). Owner waiver: полная матрица/производительность/
  Steam ASI отдельно не измерялись. +1 B6, итог **79/100 (79%)**; B7 1/5;
  релиз не одобрен.
- 2026-12-24 (итерация 18): Steam 2.1.5 visible 15-мин попытки `3aca70d`
  (G-202i/G-202j) не завершились полным циклом: G-202i — ошибка тайминга
  harness; G-202j — после `key p` игра показала загрузку/совет №77, но
  вернулась/осталась на титульном экране, мир/HUD не загрузились; мод
  fail-closed `hud_not_ready`→`PDA_SHADOW_TIMEOUT`, 0 ошибок Lua/AOB/
  reflection/ACCESS; окружение восстановлено. Владелец отдельно считает
  G-108c early-stop soak (4496,1 с) выполненным. `PDAR-001` OPEN/P1; Steam
  полный цикл/матрица/производительность не закрыты; баллы 78/100 без
  изменений.
- 2026-12-24 (итерация 17): GOG hidden soak `3aca70d` (UE4SS, полный
  локальный профиль, `AutoShadow=1, Diagnostics=1`) остановлен по решению
  владельца после **4496,1 с от ready** (`owner_early_stop`) при отсутствии
  тенденций медленной утечки/деградации: 942 строки `PDAReady.log` все CRLF,
  0 ошибок Lua/AOB/reflection/ASSERT/`PDA_*REJECT`, полный теневой цикл,
  private 14 572→14 956 МБ, WS 20 323→14 103 МБ, threads 191, handles
  9075–9086, сохранения/окружение восстановлены. Полные 7200 с не
  выдержаны (owner early stop); вспомогательный монитор harness дал сбой на
  30-й минуте, снимок снят вручную на ~74-й минуте. `PDAR-001` остаётся
  OPEN/P1; баллы 78/100 без изменений; релиз не одобрен.
- 2026-12-24 (итерация 16): финальная D04-дельта-ревизия **Muse Ember 1.1** (`173ef9f..3aca70d`) — **PASS WITH CONDITIONS**, новых P0/P1/P2 нет; `PDAR-018/019/020` исправлены в объёме дельты (source+CI+host+GOG hidden G-108a/b), ожидают принятия отчёта владельцем. Ранее владелец принял отчёт по `173ef9f` — `PDAR-011/015/016` переведены в **CLOSED** (решение 2026-12-24). CI `51551636305` на `3aca70d`: 89 host, 71 Lua, verify PASS (SSP 33/1/2); GOG hidden G-108a UE4SS (125,5 с; 62 строки лога CRLF; transient `PDA_TICK_SLOT_REJECT`/`PDA_PREWARM_DEFER` пережит) и G-108b ASI (138,5 с; 64/65 строк CRLF) PASS, окружение восстановлено. Внешние ворота: Steam 2.1.5/2ч+ soak/полная матрица/производительность на `3aca70d`, `PDAR-001` OPEN/P1; баллы 78/100 без изменений; релиз не одобрен.
- 2026-12-24 (итерация 15): получена независимая D04-дельта-ревизия **Muse Ember 1.1** (`2bf5cd2..173ef9f`) — **PASS WITH CONDITIONS**, новых P0/P1/P2 нет; `PDAR-015/016/011` исправлены в объёме дельты (source+CI+host+GOG hidden G-107a/b), **не CLOSED** до принятия отчёта владельцем; зарегистрированы остаточные P3-наблюдения PDAR-018 (R-04 слоты лога), PDAR-019 (R-05 строгость Lua-пути), PDAR-020 (R-06 покрытие SSP/энтропия cookie). Внешние ворота: Steam 2.1.5/soak/полная матрица на `173ef9f`, PDAR-001 OPEN/P1, релиз не одобрен; баллы 78/100 без изменений. Отчёт: `quality/results/2026-12-24-D04-ai-security-review-173ef9f-delta.md`.
- 2026-12-24 (итерация 13): в исходниках нового dev-SHA `173ef9f` исправлены остаточные P3 D04 — `PDAR-015` (построчная атомарная запись лога через per-thread буфер и один `WriteFile` под `log_lock`), `PDAR-016` (канонический Lua-путь, удаление traversal-fallback, 4 negative Lua-проверки, 65 Lua CI PASS), `PDAR-011` (`-fstack-protector-strong`, self-contained canary, случайная cookie на модуль, проверка SSP в сборке). CI push 51541357061 и dispatch 51541657978 success; Windows host-load smoke `173ef9f` без падений. Статусы — FIXED-SOURCE/HOST-PASS, **не CLOSED** до независимой D04-дельта-ревизии и игровой проверки нового SHA; `2bf5cd2` и его доказательства не менялись, баллы прежние (78/100).
- 2026-12-23 (итерация 8): PDAR-017 переведён в **CLOSED** после G-106h: в реальном UE4SS 3.0.1 на `2bf5cd2` через мост выполнены `PDAShadowTest` и `PDAShadowAbort` (`PDATestOut.txt`: `DONE ... ok=true|err=nil`), ядро зафиксировало `SHADOW_REFUSE controller_used`/`SHADOW_ABORT_IDLE`; fail-before (`a626406`) и pass-after (`2bf5cd2`) сохранены, Issue #3 закрыт. Добавлены наблюдения G-106g (ошибка старого harness без wake до prewarm, не продукт) и G-202d (видимый Steam с корректным `-UserDir`: ядро/reflection/context/prewarm и мост подтверждены, но `AutoShadow` сработал на титульном экране до ввода и корректно завершился `PDA_SHADOW_DEFER hud_not_ready`→`PDA_SHADOW_TIMEOUT`; после нажатия клавиши мир/HUD загрузились, но автопопытка уже была израсходована; окружение восстановлено 219/219). Баллы D04 не начислены (74/100 без изменения).
- 2026-12-23 (итерация 8): по повторным ревизиям D04 (Muse Ember 1.1) обновлены статусы PDAR-003…PDAR-012 (FIXED/PARTIAL, без окончательного CLOSED до принятия владельцем); зарегистрированы PDAR-013 (N-01, FIXED `2bf5cd2`), PDAR-014 (N-02, FIXED `2bf5cd2`), PDAR-015 (N-03/лог-лок, OPEN P3), PDAR-016 (traversal-ветка Lua fallback, OPEN P3), PDAR-017 (реальный регресс Lua-моста UE4SS, FIXED-SOURCE `2bf5cd2` + GAME-мост G-106e, Issue #3). Баллы D04 не начислены (74/100 без изменения).

- 2026-12-23: D04 — независимая AI-ревизия (Muse Ember 1.1) замороженного `5f875f3` завершена с вердиктом FAIL/NEEDS CORRECTION; зарегистрированы PDAR-003…PDAR-012 (D04-01…D04-10), все OPEN до исправления и повторной ревизии; отчёт `quality/results/2026-12-23-D04-ai-security-review.md`, промт `quality/D04_AI_REVIEWER_PROMPT.md`. Баллы D04 не начислены (74/100 без изменения).
- 2026-12-23: PDAR-001 — итерация 7: G-106c (900,5 с простоя, `5f875f3`) подтвердил повторное использование того же экземпляра `W_PDABookView_C` после простоя (`NEW=1`, `GONE=0`), пересоздания виджета нет; пост-простойное закрытие/`live=0` осталось неподтверждённым из-за ограничения harness (`probe_fail`), окружение восстановлено; PDAR-001 остаётся OPEN/P1.
- 2026-12-23: PDAR-001 — итерация 6: добавлен чистый 2ч+ soak G-106a (7200,5 с, полный локальный 13-модовый профиль, `de3b6ba`: 0 ошибок/крашей, `other_stalker_seen=false`, CSV-метрики без признаков утечки) и 30-мин диагностика `5f875f3` (25 открытий, `NEW=1`, `GONE=0`); статус остаётся OPEN/P1 из-за Steam 2.1.5, исходного 101-модового профиля и невыполненного REPRO/root-cause; PDAR-002 подтвердил устойчивость (1 транзиентный отказ пережит), остаётся CLOSED.
- 2026-12-23: PDAR-002 — добавлено прямое игровое подтверждение ветки `PDA_PREWARM_DEFER`→`PDA_PREWARM_OK` (G-104f, полный профиль) и устойчивости к 11 транзиентным отказам (G-104h); PDAR-001 остаётся OPEN/P1, 2ч+ soak не выполнен из-за параллельного Stalker2 другого агента/нехватки RAM (G-104f–j).
- 2026-12-23: PDAR-002 закрыт после G-104d/e на `de3b6ba` (Issue #2 закрыт); PDAR-001 дополнен собственным негативным контролем G-105a (не воспроизвёл внешний REPRO на локальном профиле) и позитивным G-105b; статус OPEN/P1 сохранён.
- 2026-12-23: зарегистрирован PDAR-002 (собственный dev-прогон `auto_commands` на `17a37bf`, Issue #2; дубликатов проверено — открыт только Issue #1).
- 2026-12-22: создан реестр, зарегистрирован PDAR-001 (по baseline 1.1 и внешнему ESR-076); создан GitHub Issue #1 (дубликатов не было — репозиторий новый, Issues: 0).
