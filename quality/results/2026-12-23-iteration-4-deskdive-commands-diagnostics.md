# Отчёт итерации 4 — DeskDive, команды PDAShadowTest*/PDAShadowAbort, Diagnostics=1, устойчивость планировщика и PDAR-001

**Дата:** 2026-12-23 (работы начаты 2026-12-22 вечером)
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветка:** `dev/1.2`
**Проверенный код:** `de3b6bac83959f87c6193813a20e1402746cd76c` (финальный;
включает `17a37bff4d65f9a222513cc0b89f2d5a742f2a29` и docs/AGENTS `05e7f44`)
**Стадия:** 3/7 (единое нативное ядро + ASI/UE4SS), частично; 2/7 завершены.
**Взвешенный прогресс:** **67/100 (67%)** — было 55/100 (+12: B3 +1,
B4 +5, B5 +3, B6 +3). Инженерная оценка по `quality/WORK_PROGRESS.md`, не
разрешение на релиз.
**Рекомендуемый уровень размышлений:** high
**ID задач:** `PDA-WI-004b`, `PDA-WI-005b`, `PDA-WI-007b`, `PDA-WI-008b`.

## 1. Решение владельца: DeskDive для следующих игровых проверок

- В `AGENTS.md` (PDA Ready) добавлен раздел «Инструмент компьютерного
  тестирования: DeskDive MCP (решение владельца, 2026-12-22)»: видимые
  игровые/UI-проверки выполняются через DeskDive MCP (`desktop_observe`,
  `desktop_act`, `overlay_annotate`, `session_*`), без самописных
  `keybd_event`/`PrintWindow`/`PostMessage`; скрытые/фоновые прогоны
  сохраняются; пауза `physical_takeover`, локальный `Confirm` и Stop не
  обходятся; при недоступности MCP фиксируется ограничение и продолжаются
  доступные скрытые/офлайн проверки. Аналогичный раздел присутствует в
  workspace `AGENTS.md`.
- Коммит `05e7f44a825e64973f77127a440ec3ef7570cc85`; CI push
  [51165029590](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51165029590) — success.
- `docs/TESTING.md` дополнен правилами DeskDive.
- **Попытка видимого прогона через DeskDive (2026-12-22 23:46, GOG 2.1.0,
  CI-артефакт `e650438`, UE4SS, `AutoShadow=1, ShadowSeconds=5`):**
  staging/резервные копии выполнены, игра запущена видимо, ядро успело
  записать `PDA_READY`/`PDA_REFLECTION_NAMES_OK`; до теневого цикла DeskDive
  перешёл в `paused` с причиной `physical_takeover` (физический ввод
  владельца). Автоматизация не обходила паузу: игра остановлена, окружение
  восстановлено (`GOGSavesRestored/SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/UeLogRestored=true`,
  `Leftovers=[]`, `GameAlive=false`). Это **не PASS** игрового сценария, а
  зафиксированное ограничение видимого запуска; дальнейшие проверки итерации
  выполнены разрешёнными скрытыми/изолированными прогонами.

## 2. Изменения кода

### 2.1 `17a37bff4d65f9a222513cc0b89f2d5a742f2a29` — команды 1.2, Diagnostics=1

- `source/native/pda_policy.h/.c`: чистая политика ручных команд
  (`pda_plan_command_test`, `pda_plan_command_abort`, `pda_command_reason`):
  состояния `PDA_SH_*`, отказы `busy`, `conflict_disabled`, `config_invalid`,
  `not_ready`, `reflection_unavailable`, `controller_used`, `bad_seconds`;
  abort для `idle`/`prewindow`/`active`.
- `source/native/pda_core.c`:
  - атомарный слот команд `cmd_slot`, разбор в рабочем потоке;
  - `PDAShadowTest`/`PDAShadowTest5` ставят ручной запуск 3/5 с (в том числе при
    `AutoShadow=0`), лог `SHADOW_QUEUED seconds=3|5; close console and DO NOT
    open any UI until test ends`; попытка контроллера расходуется при постановке;
  - `PDAShadowAbort`: `SHADOW_ABORT_IDLE`, `SHADOW_ABORTED stage=prewindow
    reason=manual_abort`, либо `SHADOW_ABORT_REQUESTED` → game-thread
    `do_restore("manual_abort")` → `SHADOW_RESTORED reason=manual_abort` +
    `PDA_SHADOW_ABORTED`;
  - `Diagnostics=1`: `PDA_DIAG state=... scan=... live=... stable=...
    consumed=... refl=... auto=... seconds=... diagnostics=1` раз в 5 с (без
    адресов); `Diagnostics=0` — без `PDA_DIAG`;
  - при `AutoShadow=0` фоновый скан реестра сохранён для готовности контекста и
    ручных команд; автоматическое окно/`fn(manager,10)` не запускаются;
  - экспорты без Lua API: `PDA_LuaShadowTest3`, `PDA_LuaShadowTest5`,
    `PDA_LuaShadowAbort` (сигнатура Lua C-функции, возвращают 0 значений,
    только атомарно передают код команды).
- `source/native/ue4ss_main.lua`: тонкий мост — `require("PDABootstrap")`,
  `package.loadlib(".../PDANativeCore.dll", symbol)` и
  `RegisterConsoleCommandHandler` для трёх имён; логики автомата/UI/конфига в
  Lua нет; в `UE4SS.log` пишется `[PDA] Native console command bridged: ...`.
  В ASI-редакции API консольных команд UE4SS отсутствует (паритет с 1.1, где
  команды были только в Lua-модуле UE4SS).
- `source/native/PDANativeCore.def`: 6 экспортов (3 базовых + 3 моста).
- `source/native/tests/test_policy.c`: +26 host-проверок политики команд (итого
  **73 checks, 0 failures**). `tests/lua/run_tests.lua`: Test 6 расширен
  проверками моста/отсутствующих API/символов (**56 passed, 0 failed** в CI).
- `tools/verify_native_build.py`: точный список 6 экспортов, маркеры
  `SHADOW_QUEUED seconds=`, `SHADOW_REFUSE `, `PDA_SHADOW_ABORTED`,
  `PDA_DIAG state=`, `PDA_PREWARM_DEFER schedule_reject`,
  `PDA_TICK_SLOT_REJECT count=`, проверка отсутствия Lua-логики в `main.lua`.
- `source/native/README.md`, `docs/TESTING.md`, `README.md`, `CHANGELOG.md`
  обновлены.

### 2.2 `de3b6bac83959f87c6193813a20e1402746cd76c` — устойчивость планировщика Tick (PDAR-002)

- Найдено в игре на `17a37bf`: `PDA_TICK_SLOT_REJECT` →
  `PDA_PREWARM_REJECT schedule_or_call_failed` при `AutoShadow=1` (ложный
  отказ prewarm; зарегистрирован PDAR-002, Issue #2).
- `find_tick_slot`: скан vtable более не прерывается на слоте с временно
  неисполняемым/защищённым указателем (ранее `code_page` break мог не дойти до
  слота Tick и дать `count=0`); возвращает `count/last` для диагностики.
- `schedule_job`: до 5 попыток поиска слота, при отказе возвращает `-1` с
  `PDA_TICK_SLOT_REJECT count=... last=...`; фактический отказ вызова job — `0`.
- `PREWARM`: при `schedule_job < 0` пишет `PDA_PREWARM_DEFER schedule_reject` и
  повторяет до 30 с, не переходя к ложному отказу.
- CI push [51172263600](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51172263600) — success;
  dispatch [51172492123](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51172492123) — success.

## 3. CI и артефакты (внутренние, не релиз)

- `17a37bf`: push CI [51166987695](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51166987695) success
  (73 host, 56 Lua, native verify PASS); dispatch
  [51167222477](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51167222477) success:
  - `PDA-Ready-1.2-Alpha1-UE4SS-stage.zip` 32 429 байт SHA256
    `d6500d9f195be911e8ad3f02276ef4e79e839b899713664491f15b8bb0120f8a`
    (artifact 17594180965);
  - `PDA-Ready-1.2-Alpha1-ASI-stage.zip` 30 725 байт SHA256
    `f91719029f02a6015d868cda414c43dd2f5b3842030273a92484c50c7c33c3a4`
    (artifact 17591669506);
  - `PDANativeCore.dll` 59 392 байт; `main.lua` 2 320 байт.
- `de3b6ba`: push CI 51172263600 success; dispatch 51172492123 success:
  - `PDA-Ready-1.2-Alpha1-UE4SS-stage.zip` 32 625 байт SHA256
    `8bf2227b6f84c6a2d30c47111ea5bee3172ebcbb4df0614f2d9921d561b943be`
    (artifact 17593929503);
  - `PDA-Ready-1.2-Alpha1-ASI-stage.zip` 30 921 байт SHA256
    `f5ba6bb0a3fe7d82a8f965b84745cda18ad1bf814b954f55e79298f7f6dc0bd1`
    (artifact 17595628066);
  - `PDANativeCore.dll` 59 904 байт SHA256
    `74940dc69b3929742ff015b0b3765d3c384e39f9203ea3d2b0bbd24d727364e4`
    (идентичен в ASI/UE4SS); `PDAReadyASI.asi` 3 072
    `6c29573c824bca4e62250a210fbb43b98facfaf5a6ce2cd4f9d2e6638c5a86ff`;
    `PDABootstrap.dll` 3 584
    `a9b08dca4c02609d058744d71f26b20e78b89f13680643cc6f8e0a43c57790e6`;
    `main.lua` 2 320
    `6616c3559e92646b6f59dad671c3d93629da7df118ffaf121aa12d970ee3b745`;
    конфиг 162 `b64695126562b0cdd8e3ae62ad7bf5cc956fa36319744a58bc7c4b1630d66f61`.
  - ZIP-корень `Stalker2/`, layout стадий проверен; локальные проверенные копии:
    `Downloads/PDA-Ready-1.2-Alpha1-de3b6ba/` (и `...-17a37bf/`).

## 4. Игровые проверки (GOG 2.1.0, UE4SS 3.0.1 Beta #0, hidden-desktop, реальная игра)

Среда: GOG 2.1.0 (`Stalker2-Win64-Shipping.exe` 174 852 656 байт SHA256
`97801ec2215fcbc6b32490f8e4b7f775bba5d56e4867f7aba22831d61db5fd82`), UE4SS
3.0.1 Beta #0 (`UE4SS.dll` SHA256
`c253d52bda795bc9f76181045d9182c5b5851697ea5cf8ddde552bf65c124c72`). Все
прогоны — с резервными копиями/восстановлением GOG-сохранений, `S2AE.cfg`,
`mods.txt`, `UE4SS.log`; сырые логи/скриншоты/адреса в публичный репозиторий
не включены. Во всех перечисленных прогонах подтверждено восстановление:
`GOGSavesRestored=true`, `SaveCfgUnchanged=true`, `S2AeRestored=true`,
`ModsTxtRestored=true`, `UeLogRestored=true`, `PdaLogRemoved=true`,
`CoreRemoved=true`, `TestModsRemoved=true`, `DriverFilesRemoved=true`,
`Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`.

Команды в G-104a–e проверялись тестовым (не входящим в мод) драйвером
`PDATestDriver`, который через `ExecuteInGameThread` вызывает
`KismetSystemLibrary::ExecuteConsoleCommand`, т.е. production-путь
`UObject::ProcessConsoleExec` → `RegisterConsoleCommandHandler` → мост
`main.lua` → экспорт ядра. Изолированный профиль: только
`PDALifecycleProbe` и тестовый драйвер.

| ID/прогон | Код/артефакт | Конфигурация/сценарий | Результат |
|---|---|---|---|
| G-104a | `17a37bf` UE4SS ZIP `d6500d9f…` | `AutoShadow=0`, `Diagnostics=1`, `PDAShadowTest` (3 с) | **PASS (GAME-PASS для сценария)**: 6 `SHADOW_REFUSE not_ready` (транзиентный скан) → `SHADOW_QUEUED seconds=3` (1) → `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_BACKGROUND` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `PDA_DIAG` 21 строк; `PDA_AUTO_DISABLED`, `PDA_REFLECTION_NAMES_OK`, 3 `PDA_REFLECT_FUNCTION`; мост команд зарегистрирован (×3) |
| G-104b | `17a37bf` тот же ZIP | `AutoShadow=0`, `Diagnostics=1`, `PDAShadowTest5` → `PDAShadowAbort` в окне; повторный `PDAShadowTest5` и `PDAShadowAbort` | **PASS**: `SHADOW_QUEUED seconds=5` → `PDA_PREWARM_OK` → `SHADOW_BEGIN_5000MS` → `PDA_SHADOW_ACTIVE` → `SHADOW_ABORT_REQUESTED` → `SHADOW_RESTORED reason=manual_abort` → `PDA_SHADOW_ABORTED`; `PDA_SHADOW_DONE` отсутствует; повторный запуск отклонён `SHADOW_REFUSE controller_used`; затем `SHADOW_ABORT_IDLE`; `PDA_DIAG` 32 строки; 0 ошибок Lua/AOB |
| G-104c | `17a37bf` тот же ZIP | `AutoShadow=1, ShadowSeconds=3, Diagnostics=1` | **PASS**: `AUTO_QUEUED` → `PDA_PREWARM_OK` → `CALL_RETURN` non-null → `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_BACKGROUND` → `SHADOW_OPEN_MEMBER` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `PDA_DIAG` 26 строк |
| G-104c2 (репро PDAR-002) | `17a37bf` | `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, повтор изолированного прогона | **FAIL/REPRO (PDAR-002)**: `PDA_TICK_SLOT_REJECT` → `PDA_PREWARM_REJECT schedule_or_call_failed`; цикл не запущен; игра жива, окружение восстановлено |
| G-104d | `de3b6ba` UE4SS ZIP `8bf2227b…` | `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`; после цикла `PDAShadowTest` и `PDAShadowAbort` | **PASS**: `AUTO_QUEUED` → `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `PDA_DIAG` 29 строк; `PDAShadowTest` после цикла отклонён `SHADOW_REFUSE controller_used`; `PDAShadowAbort` → `SHADOW_ABORT_IDLE`; 0 ошибок Lua/AOB |
| G-104e | `de3b6ba` тот же ZIP | `AutoShadow=0, Diagnostics=1`, `PDAShadowTest5` → `PDAShadowAbort`; повторный `PDAShadowTest5`; `PDAShadowAbort` | **PASS**: `SHADOW_QUEUED seconds=5` (1) → `PDA_PREWARM_OK` → `SHADOW_BEGIN_5000MS` → `PDA_SHADOW_ACTIVE` → `SHADOW_ABORT_REQUESTED` → `SHADOW_RESTORED reason=manual_abort` → `PDA_SHADOW_ABORTED`; `PDA_SHADOW_DONE` отсутствует; `SHADOW_REFUSE controller_used`; `SHADOW_ABORT_IDLE`; `PDA_DIAG` 35 строк; 0 ошибок Lua/AOB |
| G-103f (DeskDive visible) | `e650438` | видимый запуск GOG с DeskDive, `AutoShadow=1, ShadowSeconds=5` | **ABORTED (не PASS)**: `PDA_READY`, `PDA_REFLECTION_NAMES_OK`; DeskDive `paused: physical_takeover`; игру остановили, окружение восстановили |
| G-105a (PDAR-001 negative) | baseline 1.1 (`main.lua` `12c8c2e3…`, `PDAWarm.dll` `2fee4e84…`) | полный локальный профиль (13 модов, включая `NoTutorialTab`, `RIP`, `ZoneMessages`, `ZoneRanking`, `ExpSystemRanks`; +`PDALifecycleProbe` 1.1), `AutoShadow=1, ShadowSeconds=3, Diagnostics=0`, 540 с | **SURVIVED/наблюдение (не PASS по PDAR-001)**: 540,5 с, 0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`, 0 новых CrashContext; 1 теневой цикл `SHADOW_BEGIN_3000MS`→`SHADOW_CLOSED_RESTORED`; окружение восстановлено. Внешнее падение/ошибки ESR-076 на локальном 13-модовом профиле за 9 мин **не воспроизведены** |
| G-105b (PDAR-001 positive) | `de3b6ba` UE4SS ZIP `8bf2227b…` | тот же полный локальный профиль, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, 540 с | **PASS (GAME-PASS для сценария/короткого soak 540 с)** / PDAR-001 OPEN: 540,1 с, процесс жив; `PDA_READY`→`PDA_PREWARM_OK`→`SHADOW_BEGIN_3000MS`→`PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`; `PDA_DIAG` 102; 0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`; 0 новых CrashContext; два `PDA_TICK_SLOT_REJECT count=0 last=255` в `SHADOW_WAIT_START` пережиты повтором; окружение восстановлено. 2ч+ soak/Steam не заменяет. |
| G-406 (метрики/soak) | 1.1/1.2 | 540-секундные скрытые прогоны с CSV процесса (интервал 5 с, 105 сэмплов): финал 1.1 (536,9 с) WS 9887 МБ / private 14519 МБ / CPU 2624 с; финал 1.2 (536,4 с) WS 11502 МБ / private 14592 МБ / CPU 2388 с; пики WS/private: 1.1 19272/15833 МБ, 1.2 17279/15968 МБ; CSV с ru-RU десятичной запятой требует парсинга с учётом локали | ЧАСТИЧНО: короткий soak/метрики; 2 ч soak, производительность/frametime без параллельного рендера — NOT RUN |

## 5. Находки и ограничения

- **PDAR-002 (найдено и исправлено в dev):** транзиентный `PDA_TICK_SLOT_REJECT`
  на `17a37bf` давал ложный отказ prewarm (`PDA_PREWARM_REJECT`). По коду до
  исправления: `code_page` break в скане vtable, отсутствие повтора и смешение
  кодов возврата планировщика и job. Исправление `de3b6ba`; в G-104d/e на
  `de3b6ba` отказов нет, а в G-105b (полный профиль, 540 с) сбой повторно
  наблюдался: `PDA_TICK_SLOT_REJECT count=0 last=255` ×2 в `SHADOW_WAIT_START`,
  после чего повтор через ~250 мс нашёл слот и цикл прошёл. Точная первопричина
  транзиентного отсутствия указателя в vtable не доказана; `PDA_PREWARM_DEFER`
  в `PREWARM` в игре не наблюдался, но тот же механизм повтора/defer покрывает
  PREWARM до 30 с. Issue #2 закрыт с этим остаточным ограничением.
- **`SHADOW_REFUSE not_ready`** при ручных командах: в скрытом рабочем столе
  контекст/reflection периодически нестабилен между проходами скана; ядро
  fail-closed отвечает понятным отказом, команда повторяется до принятия
  (`SHADOW_QUEUED` только один раз; повторный запуск после принятой попытки —
  `controller_used`). Описано в `source/native/README.md`.
- **DeskDive `physical_takeover`:** видимый прогон остановлен физическим вводом;
  правило закреплено в `AGENTS.md`. Для следующих видимых проверок требуется
  сеанс DeskDive без физического перехвата/подтверждение владельца; скрытые
  прогоны сохранены.
- **PDAR-001:** остаётся OPEN/P1. Внешние доказательства ESR-076 (101-модовый
  профиль и др.) и собственный локальный 13-модовый контроль разделены;
  собственный негативный контроль 540 с падение/ошибки не воспроизвёл, а
  позитивный 540 с прошёл без ошибок и с циклом closed. Поэтому закрытие
  дефекта по-прежнему требует 2ч+ soak на целевом профиле и GOG/Steam, а также
  отсутствия ошибок UE4SS; короткий 540-секундный прогон не заменяет 7200 с.
- **Инцидент локального harness (не продукт):** при первом (отклонённом
  precheck) запуске `pda_pdar001_run.ps1` блок `finally` удалил исходные
  `UE4SS.log` и `PDA-Shadow-1.1-RC1.log` GOG до их переименования. Обе копии
  сохранились в evidence этого запуска и восстановлены байт-в-байт после
  финальной проверки (`UE4SS.log` 112 663 байта SHA256 `8bf1e6e1…`;
  `PDA-Shadow-1.1-RC1.log` 102 046 байт SHA256 `ec6846b7…`); скрипт исправлен
  guard'ами на `launchedPid`/флаги переименования. Сохранения, `S2AE.cfg`,
  `mods.txt` и runtime не пострадали: `GOG\SaveGames` 45 файлов / 149 053 983
  байта, `mods.txt` без `PDALifecycleProbe`, тестовых файлов и бэкапов нет.
  Параллельный процесс `Stalker2-Win64-Shipping.exe` из другой установки
  (`...-vanila for codex`, другой `UserDir`, запущен 00:46:35, не наш тест)
  не затрагивался.
- **Независимая security-ревизия:** `SKIPPED до новых распоряжений владельца`.

## 6. Не засчитано / блокеры / следующая контрольная точка

- **2ч+ soak (7200 с) и полные метрики/производительность без параллельного рендера:** NOT RUN (сделаны только 540-секундные full-profile прогоны с CSV-метриками; для релиза нужен отдельный длительный прогон).
- **Steam 2.1.5:** BLOCKED — hidden-desktop/UE4SS не доходит до Lua-модов; нужен видимый Steam-прогон/решение владельца; DeskDive-сеанс после `physical_takeover` требует участия/подтверждения владельца.
- **Полная матрица конфигов:** `AutoShadow=0/1 × ShadowSeconds=3/5 × Diagnostics=0/1` для ASI и UE4SS на `de3b6ba`, включая `Diagnostics=0` на 1.2 — NOT RUN (проверены G-104a–e и G-105b на UE4SS; ASI на `de3b6ba` — только CI/verify).
- **PDAR-001:** остаётся OPEN/P1; собственный негативный контроль 540 с внешний REPRO не воспроизвёл; финальный 2ч+ soak с `NoTutorialTab` и Steam-матрица не выполнены.
- **Независимая security-ревизия:** SKIPPED до новых распоряжений владельца.
- **Релиз/Nexus/prerelease:** не публиковались; одобрение владельца не запрашивалось; артефакты `de3b6ba` — внутренние CI-артефакты и локальные копии.
- **DeskDive:** видимые проверки требуют сеанса без `physical_takeover` (первый видимый запуск был остановлен паузой).

**Следующая контрольная точка:** завершить 2ч+ soak на целевом профиле и полную матрицу конфигов/ASI на `de3b6ba`; при участии владельца — видимый Steam-прогон через DeskDive без `physical_takeover` и проверка Steam-матрицы; затем независимая security-ревизия/одобрение владельца и только после этого публичный prerelease/релиз. Открытые пункты: PDAR-001 (2ч+ soak/Steam), полная матрица и метрики.
