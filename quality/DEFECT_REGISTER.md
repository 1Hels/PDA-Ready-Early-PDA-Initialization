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
| **Статус** | `REPRO` (внешнее воспроизведение по ESR-076; собственное воспроизведение ещё не выполнено), OPEN |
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

---

## История изменений реестра

- 2026-12-22: создан реестр, зарегистрирован PDAR-001 (по baseline 1.1 и внешнему ESR-076); создан GitHub Issue #1 (дубликатов не было — репозиторий новый, Issues: 0).
