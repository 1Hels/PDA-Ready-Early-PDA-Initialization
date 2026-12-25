# Ворота приёмки / Acceptance gates — PDA Ready — Early PDA Initialization

Статусы: `REPORT`, `REPRO`, `FIXED-SOURCE`, `HOST-PASS`, `GAME-PASS`, `CLOSED`,
`BLOCKED`, `NOT RUN`. `BLOCKED` и `NOT RUN` не являются `PASS`. `HOST-PASS`
(офлайн/CI) не заменяет `GAME-PASS` (реальная игра).

## 1. Офлайн-/CI-ворота (на точном SHA)

- [ ] `tools/verify_baseline.py`: архив baseline, манифест, размеры/SHA256,
      корень `Stalker2/`, PE32+ x64, 29 экспортов `PDAWarm*`, маркеры версии и
      профиля, конфиг по умолчанию.
- [ ] `tools/package_runtime.py`: runtime-дерево содержит только разрешённые
      файлы мода; нет исходников, логов, старых бинарников, вложенных архивов;
      детерминированный Vortex-ZIP с корнем `Stalker2/`.
- [ ] Lua-тесты на моках UE4SS (`lua5.4 tests/lua/run_tests.lua`): конфиг,
      запуск с нативным модулем/без него, регистрация хуков/циклов/команд,
      безопасная обработка неожиданных типов API, пустой снимок состояния.
- [ ] После восстановления исходников: воспроизводимая сборка `PDAWarm.dll`
      MSVC x64, unit-тесты нативного автомата, проверка экспортов/маркеров.
- [ ] CI (`offline-verify`) зелёный на точном SHA; artifact `package`
      (workflow_dispatch) содержит содержимое стадии (`Stalker2/` в корне ZIP).
- [ ] Проверка гигиены: отсутствие сырых логов/сохранений/секретов/больших
      файлов в репозитории; исходники и Source-архив отдельно от runtime-ZIP.

## 2. Реальная игра (GOG и Steam в применимом объёме)

- [ ] Актуальный **UE4SS**, совместимый с версией игры (SHA256 зафиксирован);
      после патча 2.1.5 Steam ошибки AOB устранены владельцем/обновлением UE4SS.
- [ ] Установка Vortex-ZIP и Deploy; путь
      `Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/`; `enabled.txt`.
- [ ] Резервные копии сохранений/конфигов/`mods.txt`/runtime до теста;
      восстановление и проверка SHA/количества/процессов после теста.
- [ ] Без перехвата рабочего стола владельца (hidden desktop/изолированный
      запуск или явное разрешение).
- [ ] Функциональность: ранний прогрев после загрузки карты; теневое открытие
      3/5 с и восстановление состояния; `AutoShadow=0/1`, `ShadowSeconds=3/5`,
      `Diagnostics=0/1`; команды `PDAShadowTest`, `PDAShadowTest5`,
      `PDAShadowAbort`; отказ при открытом КПК/неподходящем контексте; отмена
      при смене карты; одна попытка на контроллер.
- [ ] PDAR-001: негативный контроль на 1.1 воспроизводит падение/ошибки;
      исправленный кандидат проходит тот же сценарий на GOG и Steam; в
      `UE4SS.log` нет `Ref was not function`, ошибок `main.lua`, `lua_pcall`,
      AOB; нет `ACCESS_VIOLATION` в `UE4SS.dll`.
- [ ] Длительный soak: не менее 2 часов (7200 с) на целевом профиле с другими
      UE4SS-модами (включая `NoTutorialTab`), без падений и утечек; метрики
      памяти/процесса и производительности без параллельного рендера игры.
- [ ] Совместимость сохранений: сохранения не повреждены, загрузка/выход
      корректны, восстановление после сбоя проверено.
- [ ] Документация RU/EN: README и патчноуты с явным требованием актуального
      UE4SS; лицензионные уведомления; Source-архив отдельно.

## 3. Релизные ворота

- [ ] Все офлайн- и игровые ворота зелёные на точном SHA; нет открытых P0/P1,
      влияющих на обычное использование.
- [ ] Независимая security-ревизия назначена владельцем и принята; если
      пропущена по решению владельца — явно указано
      `SKIPPED до новых распоряжений владельца` в каждом отчёте (саморевизия
      не считается независимой).
- [ ] Явное одобрение владельца на стабильный релиз и публикацию в Nexus.
- [ ] GitHub Release: тестовые кандидаты — только `prerelease`; существующие
      теги/релизы не перезаписываются; ассеты (Vortex-ZIP, Source ZIP)
      проверены по публичным URL без авторизации (HTTP 200, размер, SHA256).
- [ ] Локальные копии проверенных ZIP в
      `C:\Users\РусланПК\Downloads\PDA-Ready-<version>-<stage>\` + `.url`-ярлыки.
- [ ] Пользовательские патчноуты RU/EN без внутренних этапов тестирования.

## Текущий статус ворот (2026-12-22)

| Ворота | Статус | Основание |
|---|---|---|
| Baseline 1.1 зафиксирован (архив, хэши, runtime) | HOST-PASS | `quality/results/2026-12-22-baseline-1.1-audit.md` |
| Офлайн-проверки baseline/package/Lua mocks/CI | HOST-PASS | Локально PASS (2026-12-22, Lua 45/45, host 47/47) + CI run 51112413207, 51113050399, 51113349728/51113356302; CI run 51158200283/51158223745 (native build, host 47/47, verify_native_build PASS на `e650438`); artifact workflow_dispatch 51158223745 проверен (ASI/UE4SS ZIP, корень `Stalker2/`, SHA256) |
| Исходники `PDAWarm.dll` восстановлены | PARTIAL (clean-room) | Оригинал отсутствует на диске и GitHub; создано единое нативное ядро `source/native/` (B3a); GOG 2.1.0 hidden-desktop `AutoShadow=1`: 3 с ASI+UE4SS, 5 с UE4SS на CI-артефакте `e650438` PASS с восстановлением окружения (B3b частично); Steam/остальные negative — NOT RUN/BLOCKED |
| PDAR-001 исправлен и проверен | REPORT/REPRO (OPEN, P1) | `quality/DEFECT_REGISTER.md`; 1.2 Alpha 1 GOG shadow cycle PASS (G-103a/b/c) не закрывает PDAR-001: negative 1.1 / positive 1.2 сценарий с `NoTutorialTab` — NOT RUN |
| Реальная игровая матрица | PARTIAL | GOG 2.1.0 hidden-desktop discovery/layout/loader smoke PASS на `b569d62`; AutoShadow=1: 3 с ASI+UE4SS, 5 с UE4SS PASS на `e650438` (G-103a/b/c), negative conflict G-103d PASS, no-input hidden desktop — fail-closed timeout (G-103e); PDAR-001 regression, soak 2ч+, метрики, команды, Steam — NOT RUN/BLOCKED |
| Steam 2.1.5 + UE4SS | BLOCKED | hidden-desktop попытка не дошла до загрузки Lua-модов (ранняя инициализация UE4SS/Steam, аналог ESR-072); сигнатуры 2.1.5 проверены офлайн; нужен видимый Steam-прогон/решение владельца |
| Независимая security-ревизия | SKIPPED до новых распоряжений владельца | владелец не назначил ревизора |
| Стабильный релиз / Nexus | NOT APPROVED | одобрение владельца не запрашивалось/не получено |

## Текущий статус ворот (2026-12-23, итерация 4)

| Ворота | Статус | Основание |
|---|---|---|
| Baseline 1.1 зафиксирован (архив, хэши, runtime) | HOST-PASS | `quality/results/2026-12-22-baseline-1.1-audit.md`; SHA256 архива `ab5956d8…` |
| Офлайн-проверки baseline/package/Lua mocks/CI | HOST-PASS | Локально 73 host; CI 51172263600 (de3b6ba): 73 host, 56 Lua, `verify_native_build.py` PASS; CI 51172492123 dispatch — артефакты ASI/UE4SS (32 625 / 30 921 байт, SHA256 `8bf2227b…`/`f5ba6bb0…`, корень `Stalker2/`) |
| Исходники/ядро `PDANativeCore.dll` | PARTIAL | Clean-room единое ядро, динамическое discovery, reflection-prewarm, теневой цикл, команды через тонкий мост, `Diagnostics=1`, устойчивость планировщика (`de3b6ba`); GOG hidden-desktop G-104d/e PASS; Steam/полная матрица/2ч soak — NOT RUN/BLOCKED |
| PDAR-002 (транзиентный `PDA_TICK_SLOT_REJECT`, dev) | CLOSED (FIXED-SOURCE + HOST-PASS + GAME-PASS сценария; ветка `PDA_PREWARM_DEFER`→`PDA_PREWARM_OK` подтверждена G-104f; первопричина транзиентного отсутствия указателя не доказана) | `de3b6ba`, CI 51172263600/51172492123, G-104d/e/f/h и G-105b на `de3b6ba`; Issue #2 закрыт |
| PDAR-001 исправлен и проверен | REPORT/REPRO (OPEN, P1) | `quality/DEFECT_REGISTER.md`; G-105a (1.1, 540 с, 13-модовый локальный профиль) survived без ошибок и не воспроизвёл внешний REPRO ESR-076; G-105b `de3b6ba` 540 с — **PASS (короткий soak 540 с)**; G-104f–j подтверждают устойчивость/конфиги, но не закрывают PDAR-001; 2ч+ soak/Steam/исходный профиль не выполнены (2ч soak: блокер — параллельный Stalker2 другого агента и ~5 ГБ свободной RAM) |
| Реальная игровая матрица | PARTIAL | GOG hidden: `e650438` (ASI/UE4SS 3 с, UE4SS 5 с), `17a37bf`/`de3b6ba` команды+Diagnostics (G-104a–e), `de3b6ba` G-104f–j (UE4SS `AutoShadow=1 5/0` с `PDA_PREWARM_DEFER`→`PDA_PREWARM_OK`, ASI `5/1` и `3/0`, `AutoShadow=0` no-write smoke обоих загрузчиков), G-105a/b 540 с full-profile; DeskDive видимый запуск остановлен `physical_takeover` (не PASS), 2026-12-23 DeskDive не использовался по указанию владельца; метрики G-104f/g/h/j загрязнены параллельным Stalker2; Steam 2.1.5, 2ч+ soak, полная 16-комбинационная матрица, производительность — NOT RUN/BLOCKED |
| Steam 2.1.5 + UE4SS | BLOCKED | hidden-desktop/UE4SS не доходит до Lua-модов; нужен видимый Steam-прогон/решение владельца; после `physical_takeover` DeskDive-сеанс требует участия владельца |
| Независимая security-ревизия | SKIPPED до новых распоряжений владельца | владелец не назначил ревизора |
| Стабильный релиз / Nexus / prerelease | NOT APPROVED / NOT PUBLISHED | одобрение владельца не запрашивалось/не получено; только внутренние CI-артефакты и локальные проверенные копии |

## Текущий статус ворот (2026-12-23, итерация 6)

| Ворота | Статус | Основание |
|---|---|---|
| Baseline 1.1 зафиксирован (архив, хэши, runtime) | HOST-PASS | `quality/results/2026-12-22-baseline-1.1-audit.md`; SHA256 архива `ab5956d8…` |
| Офлайн-проверки baseline/package/Lua mocks/CI | HOST-PASS | 73 host / 56 Lua; CI 51294565844 (push) и 51294821482 (dispatch) на `5f875f3`: `verify_native_build.py` PASS с маркерами `PDA_DIAG_VIEW`/`PDA_DIAG_OPENVIEWS`; артефакты UE4SS ZIP 34 643 байта `cd455364…`, ASI ZIP 32 939 байт `b2719e35…`, `PDANativeCore.dll` 65 024 байта `92e9a312…`, корень `Stalker2/`; CI 51299062174 на `9e1d5ca` (протокол очереди) success |
| Исходники/ядро `PDANativeCore.dll` | PARTIAL | Clean-room единое ядро, dynamic discovery, reflection-prewarm, теневой цикл, команды, `Diagnostics=1`, устойчивость Tick, безопасная диагностика видов (`5f875f3`); GOG hidden 2ч+ soak G-106a на `de3b6ba` **PASS**; Steam, исходный 101-модовый профиль и полная 16-комбинационная матрица — NOT RUN/BLOCKED |
| PDAR-002 (транзиентный `PDA_TICK_SLOT_REJECT`, dev) | CLOSED (FIXED-SOURCE + HOST-PASS + GAME-PASS; первопричина транзиентного отсутствия указателя не доказана) | `de3b6ba`, CI 51172263600/51172492123; G-106a: 1 транзиентный `PDA_TICK_SLOT_REJECT` пережит, `PDA_PREWARM_REJECT=0`; Issue #2 закрыт |
| PDAR-001 исправлен и проверен | REPORT/REPRO (OPEN, P1) | Чистый 2ч+ soak G-106a (GOG 2.1.0 hidden-desktop, полный локальный 13-модовый профиль, `de3b6ba`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, 7200,5 с) — **PASS**: 0 ошибок Lua/AOB, 0 новых CrashContext, `other_stalker_seen=false`, 1360 CSV-сэмплов без признаков утечки, окружение восстановлено. G-106b (`5f875f3`, 30 мин, `AutoShadow=0, Diagnostics=1`): 25 открытий, `NEW=1`, `GONE=0`, один экземпляр КПК. PDAR-001 не закрыт: Steam 2.1.5, исходный 101-модовый профиль ESR-076 и REPRO на негативном контроле 1.1 не выполнены; `5f875f3` проверен 30-мин прогоном. |
| Реальная игровая матрица | PARTIAL | GOG hidden: `e650438` (ASI/UE4SS 3 с, UE4SS 5 с), `17a37bf`/`de3b6ba` команды+Diagnostics (G-104a–e), `de3b6ba` G-104f–j (ASI/UE4SS, `PDA_PREWARM_DEFER`→`PDA_PREWARM_OK`, no-write smoke), G-105a/b 540 с full-profile, **G-106a чистый 2ч+ soak PASS**, **G-106b диагностика жизненного цикла видов PASS**; протокол `turn.lock` (`9e1d5ca`) предотвращает загрязнение; Steam 2.1.5, исходный 101-модовый профиль, полная 16-комбинационная матрица, чистые метрики производительности и длительный простой без открытий КПК — NOT RUN/BLOCKED; DeskDive по указанию владельца не использовался |
| Steam 2.1.5 + UE4SS | BLOCKED | hidden-desktop/UE4SS не доходит до Lua-модов; нужен видимый Steam-прогон/решение владельца; после `physical_takeover` DeskDive-сеанс требует участия владельца |
| Независимая security-ревизия | SKIPPED до новых распоряжений владельца | владелец не назначил ревизора |
| Стабильный релиз / Nexus / prerelease | NOT APPROVED / NOT PUBLISHED | одобрение владельца не запрашивалось/не получено; только внутренние CI-артефакты и локальные проверенные копии (`Downloads/PDA-Ready-1.2-Alpha1-5f875f3/`) |

## Дополнительное наблюдение (2026-12-23, итерация 7)

- **G-106c — PARTIAL / наблюдение:** после 900,5 с простоя без ввода тот же
  экземпляр `W_PDABookView_C` был открыт повторно (`OPEN` t_s=1310,
  `NEW=1`/`GONE=0`), пересоздания виджета не зафиксировано; во время простоя
  событий КПК нет (один кратковременный другой объект `OpenViews` t_s=927→931).
  Пост-простойное закрытие не подтвердилось за 5 попыток P, в конце
  `live=0 stable=0`, harness `probe_fail` на 1438,5 с; окружение восстановлено,
  0 ошибок Lua/AOB; предварительный запуск harness `…-134254` — ошибка harness
  до готовности контроллера. Статусы ворот и **74/100** не изменяются; PDAR-001
  остаётся OPEN/P1, Steam 2.1.5 — BLOCKED, независимая security-ревизия —
  SKIPPED до новых распоряжений владельца, релиз/Nexus/prerelease не
  публиковались. Подробности —
  `quality/results/2026-12-23-iteration-7-long-idle-view-lifecycle.md`.

## Дополнительное обновление (2026-12-23, итерация 8)

| Ворота/пункт | Статус | Основание |
|---|---|---|
| Офлайн/CI `a626406`/`2bf5cd2` | **HOST-PASS** | 89 host, 59→61 Lua, `NATIVE BUILD VERIFY: PASS`; CI push 51330940695/dispatch 51331250305 (`a626406`) и push 51348160694/dispatch 51348399448 (`2bf5cd2`) — success; артефакты с корнем `Stalker2/` проверены по SHA256/PE/структуре |
| Независимая AI security-ревизия D04 (Muse Ember 1.1, read-only) | **ВЫПОЛНЕНА; PASS WITH CONDITIONS; НЕ ПРИНЯТА ВЛАДЕЛЬЦЕМ** | `5f875f3` — FAIL/NEEDS CORRECTION (P2 ×3, P3 ×7; P0/P1 нет); `a626406` — PASS WITH CONDITIONS (N-01…N-03); `2bf5cd2` — дельта PASS WITH CONDITIONS (N-01/02 fixed, N-03 частично, traversal-ветка P3). Отчёты: `quality/results/2026-12-23-D04-ai-security-review*.md`; PDAR-003…016; 1 балл B7 не начислен до принятия отчёта/условий |
| PDAR-001 (реальный инцидент 1.1 RC1, P1) | **OPEN / P1** | GOG 2ч+ soak (`de3b6ba`, G-106a) и чистые GOG-циклы `a626406`/`2bf5cd2` PASS, но Steam 2.1.5 полный видимый цикл, исходный 101-модовый профиль ESR-076, REPRO на негативном контроле 1.1 и soak на финальном `2bf5cd2` не выполнены; Issue #1 открыт |
| GOG hidden реальная матрица | **PARTIAL; G-106d/G-106e/G-106h PASS, G-106e-neg fail-closed PASS, G-106f/G-106g harness FAIL** | `a626406` G-106d PASS (170,2 с, 1 транзиентный reject пережит; bridge пуст — PDAR-017); `2bf5cd2` G-106e PASS (174,3 с, 3 строки `Native console command bridged`, 0 ошибок Lua/AOB); G-106e-neg — fail-closed conflict при внешнем выходе; G-106f — `cycle_timeout` из-за harness без wake (не продукт); G-106g — `timeout` старого harness команд без wake (не продукт); **G-106h (`2bf5cd2`) — PASS, прямое выполнение `PDAShadowTest`/`PDAShadowAbort` в реальном UE4SS (`DONE ok=true|err=nil`), `SHADOW_REFUSE controller_used`/`SHADOW_ABORT_IDLE`, PDAR-017 CLOSED, Issue #3 закрыт**; окружение восстановлено |
| Steam 2.1.5 + UE4SS (видимый) | **PASS для видимого цикла UE4SS (`G-202e`); Steam ASI/soak — NOT RUN** | G-202e (`2bf5cd2`, `pda_steam_visible2_UE4SS_a1_s3_d1_20261223-172538`): `-UserDir` одним аргументом; `PDA_READY`, 3 `PDA_REFLECT_FUNCTION`, 3 строки `Native console command bridged`, `PDA_CONTEXT_STABLE`, `AUTO_QUEUED`, `PDA_PREWARM_OK`, `PDA_SHADOW_DEFER hud_not_ready` во время загрузки → `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_FOREGROUND` → `SHADOW_OPEN_MEMBER` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; 0 ошибок Lua/AOB/`ACCESS_VIOLATION`; `ProcessLocalScriptFunction` найден (временный фикс сигнатур 2.1.5 применён и восстановлен); `EnvRestored=true`, `SavedOriginalUnchanged=true`, `RuntimeClean=true` на момент cleanup; `DeskDive session_stop` и остановка своего MCP до освобождения `turn.lock`. G-202c/G-202d остаются историческими PARTIAL/BLOCKED; Steam ASI, исходный 101-модовый профиль ESR-076, полная 16-комбинационная матрица и финальный soak — NOT RUN/BLOCKED. Примечание: после нашего cleanup другой агент запустил Steam `Stalker2.exe` без `-UserDir`; нужна сверка/восстановление оригиналов из backup после его слота |
| Полная 16-комбинационная матрица, Steam ASI/UE4SS, чистые метрики, финальный soak, пост-простойный контроль G-106c | **NOT RUN / BLOCKED** | Остаются до выполнения; не засчитаны |
| Стабильный релиз / Nexus / prerelease | **NOT APPROVED / NOT PUBLISHED** | Владелец не одобрял; опубликованы только внутренние CI-артефакты и локальная проверенная копия `Downloads/PDA-Ready-1.2-Alpha1-2bf5cd2/`; D04-отчёт и условия ждут решения владельца |

**Текущий взвешенный прогресс: 74/100 (74%) — без изменения**; стадия 3/7,
полностью завершены 2/7 этапов. Отчёт итерации 8:
`quality/results/2026-12-23-iteration-8-d04-review-fixes-and-steam-visible.md`.

## Дополнительное обновление (2026-12-24, итерация 9)

- **GOG hidden 16/16 PASS на `2bf5cd2`:** полная матрица ASI/UE4SS ×
  `AutoShadow=0/1` × `ShadowSeconds=3/5` × `Diagnostics=0/1`; все с
  восстановлением окружения, `other_stalker_seen=false`, 0 ошибок Lua/AOB.
- **Взвешенный прогресс: 75/100 (75%)** (+1 B6, `PDA-WI-008b` 13/16) —
  инженерная оценка; стадия 3/7, полностью завершены 2/7.
- **Остаются:** Steam ASI visible (G-202f/g PARTIAL/BLOCKED), D04 отчёт/условия
  (PASS WITH CONDITIONS, ожидает принятия владельцем), G-106c пост-простойный
  контроль/смена контекста, исходный 101-модовый профиль ESR-076, финальный
  2ч+ soak на `2bf5cd2`, закрытие PDAR-001 (OPEN/P1). Релиз/Nexus/prerelease не
  публиковались; артефакты — в `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-2bf5cd2\`.
- **Обновление 2026-12-24 (03:51, G-202h):** видимый Steam 2.1.5 ASI cycle
  `AutoShadow=1` — **PASS** (`Phase=success`, `EnvRestored=true`,
  `SavedOriginalUnchanged=true`, `RuntimeClean=true`, `SHADOW_MODE_FOREGROUND` →
  `PDA_SHADOW_DONE`; приватный DeskDive с изолированным HOME, `-AutoFocus`,
  `key p` после S2AE auto-load). Вместе с G-202e (UE4SS) оба загрузчика Steam
  подтверждены. **Взвешенный прогресс: 76/100 (76%)** (+1 B6, `PDA-WI-008b`
  14/16); остаются 101-профиль, финальный soak/метрики, G-106c, D04 и PDAR-001.

**Внешний блокер (17:30–17:40):** после освобождения нашего слота в Steam-установке
остался чужой `Stalker2.exe` PID 35500 / Shipping PID 11796 (запуск 17:30:25,
`OpenCode-ESR-Bridge`/`D:\ESR-ZBR-Test\zk_steam_ue4ss`) и чужой DeskDive MCP
PID 32552 при `status.json=idle`. По регламенту чужие процессы не убиваются,
игра при их наличии не запускается; наш backup оригиналов Steam сохранён в
`...172538\backup`. Steam ASI, сверка/восстановление Steam-оригиналов,
G-106c, полная матрица и финальный soak — BLOCKED до завершения чужого
процесса и получения `turn.lock`.

## Дополнительное обновление (2026-12-24, ~04:30, G-106n)

- **G-106n — PASS короткого пост-простойного контроля закрытия/контекста**
  (`2bf5cd2`, полный локальный 13-модовый профиль + `PDALifecycleProbe`,
  `AutoShadow=0, ShadowSeconds=3, Diagnostics=1`, workdir
  `pda_diagidle_UE4SS_a0_s3_d1_20261224-041553`): 2 цикла до + 240,3 с простоя
  + 2 цикла после; `Phase=completed` (840,1 с, от ready 818,3 с); после
  простоя `OPEN` t_s=790 (5-я P-попытка), `CLOSE` t_s=797 и 818,
  `post_context_stable=true` (последний `PDA_DIAG state=0 scan=1 live=1
  stable=11`); `PDA_DIAG` 163, 159 CSV-сэмплов, 0 ошибок Lua/AOB/CrashContext,
  `other_stalker_seen=false`; окружение восстановлено (`*Restored=true`,
  `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`).
  Ограничение harness: первый wake до готовности S2AE не загрузил мир,
  wake `P,P,Esc,Esc` повторён вручную; первый зонд закрыл оставшийся реальный
  КПК, затем чистые циклы. Предшествующий запуск 04:04:20 остановлен до
  готовности UI, не зачтён.
- **Взвешенный прогресс остаётся 76/100 (76%)** — новых баллов нет
  (G-106n — дополнительный контроль, не отдельный балл).
- **Остаются:** финальный 2ч+ soak/чистые метрики на `2bf5cd2`, принятие D04
  владельцем, исходный 101-модовый профиль ESR-076, полный Steam ASI/матрица
  (если потребуется), PDAR-001 OPEN/P1. Релиз/Nexus/prerelease не публиковались.

## Дополнительное обновление (2026-12-24, 08:25, G-106o — финальный soak)

- **G-106o — PASS финального 2ч+ soak на точном SHA `2bf5cd2`:** GOG 2.1.0
  hidden-desktop, UE4SS 3.0.1 Beta #0, полный локальный 13-модовый профиль +
  `PDALifecycleProbe`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`
  (workdir `pda_soak2_UE4SS_a1_s3_d1_20261224-062304`; UE4SS ZIP
  `99bdb7c0…`). `Phase=completed`, **7200,2 с после `PDA_READY`** (7223,1 с
  всего), процесс жив; мир реально загружен (`world_loaded=true`, FJSTART
  player found/page built), HUD разбужен одним `Space`, цикл в мире:
  `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` → `PDA_SHADOW_ACTIVE` →
  `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`
  (`shadow_done_after_world=true`); 1 транзиентный `PDA_TICK_SLOT_REJECT
  count=0 last=255` пережит, 0 `PDA_PREWARM_REJECT`/конфликтов/таймаутов;
  `PDA_DIAG` 1432; 0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок
  `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`; 0 новых каталогов `Crashes`;
  `other_stalker_seen=false`; 1349 CSV-сэмплов; после загрузки (fromReady
  ≥180 с, 1310 сэмплов) private 14 470,8→14 901,6 МБ (пик 15 142,8), WS
  20 116,3→18 286,2 МБ (пик 20 134,0), 190–193 threads/9077–9184 handles.
  Окружение восстановлено: при cleanup манифест сохранений отличался и
  восстановлен из pre-test backup; итог `GOGSavesRestored=true`,
  `SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/UeLogRestored/PdaLogRemoved/
  RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`.
  Неудачные harness-попытки (`…043537` timeout без HUD wake, `…044247` ошибка
  PowerShell чтения лога на 83 мин, `…061314` ready_timeout из-за
  read-sharing) сохранены, не зачтены, окружение восстановлено; `…044029` —
  короткий cycle-контроль PASS 109,4 с.
- **G-106n** (короткий пост-простойный контроль, 240,3 с простоя, 2+2 цикла) —
  PASS, см. раздел выше; без баллов.
- **Взвешенный прогресс: 77/100 (77%)** (+1 B6: `PDA-WI-008b` 14→15/16;
  B6 18→19/20). Веса не менялись; стадия 3/7, полностью завершены 2/7.
- **Остаются:** исходный 101-модовый профиль ESR-076 (внешний материал
  владельца/ESR, BLOCKED), принятие D04-отчёта/условий владельцем и остаточные
  P3 PDAR-011/015/016 (B7 не начислен), Steam hidden/101-профиль/полная
  матрица при необходимости, собственный REPRO негативного контроля 1.1 и
  закрытие PDAR-001 **OPEN/P1**. Релиз/Nexus/prerelease не публиковались.
  Подробности — `quality/results/2026-12-24-iteration-10-postidle-and-final-soak.md`,
  `quality/TEST_MATRIX.md` G-106n/G-106o.

## Дополнительное обновление (2026-12-24, D04 принят владельцем)

- **Решение владельца:** письменный отчёт D04 и условия ревизора приняты для
  внутреннего кандидата Alpha 1.2; выдан **ограниченный waiver** по остаточным
  P3 `PDAR-011` (stack protector), `PDAR-015` (лог-лок по фрагментам),
  `PDAR-016` (Lua fallback) на время внутреннего тестирования. Решение не
  является разрешением на стабильный релиз, не распространяется автоматически
  на будущие сборки; записи реестра сохранены, для стабильного релиза каждый
  пункт должен быть исправлен либо отдельно подтверждён.
- **Выполнено без изменения runtime:** CI переведён на `ubuntu-24.04`, удалены
  лишние apt-пакеты, закреплены точные версии `lua5.4=5.4.6-3build2`,
  `liblua5.4-0=5.4.6-3build2`, `lld=1:18.0-59~exp2`,
  `lld-18=1:18.1.3-1ubuntu1`; добавлены 2 Lua-проверки ветки нестандартного
  bootstrap fallback (**63 Lua passed, 0 failed**). CI
  [51527179114](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51527179114)
  на `c2625d1b68adfca8c2f7133d70d5d9b9e6150069` — success: **89 host,
  63 Lua, native build/verify PASS**. Промежуточные неудачные CI-раны
  `51526577188`/`51526891493` сохранены в истории, не скрыты. Runtime-код и
  артефакты `2bf5cd2` не менялись; игровые доказательства остаются на том же SHA.
- **Ворота D04:** **ПРИНЯТ ВЛАДЕЛЬЦЕМ (2026-12-24) для Alpha 1.2;
  ограниченный waiver оформлен.** +1 B7 (`PDA-WI-009` 0→1/5).
- **Взвешенный прогресс: 78/100 (78%)**; веса не менялись; стадия 3/7,
  полностью завершены 2/7 этапов.
- **Остаются:** `PDAR-001` **OPEN/P1** (исходный 101-модовый профиль ESR-076,
  собственный REPRO/root cause 1.1); релизная упаковка RU/EN, prerelease и
  явное одобрение владельца (4/5 баллов B7); Steam hidden/101-профиль/полная
  матрица/Steam soak — NOT RUN/BLOCKED; публичный релиз/Nexus/prerelease не
  одобрялись и не публиковались. Подробности —
  `quality/results/2026-12-24-iteration-11-d04-owner-acceptance-waivers-and-ci-hardening.md`.

## Дополнительное обновление (2026-12-24, G-106p и документация RU/EN)

- **G-106p — PASS длительного пост-простойного контроля (900,4 с):** GOG
  2.1.0 hidden-desktop, UE4SS 3.0.1, `2bf5cd2`, полный локальный 13-модовый
  профиль + `PDALifecycleProbe`, `AutoShadow=0, ShadowSeconds=3,
  Diagnostics=1`, 2 цикла до + 900,4 с простоя + 2 цикла после (workdir
  `pda_diagidle_UE4SS_a0_s3_d1_20261224-100505`): `Phase=completed`,
  1145,1 с (от ready 1120,0 с); после простоя тот же экземпляр
  `406818:143213` открыт (`OPEN` t_s=1090) и закрыт (`CLOSE` 1098, повторно
  `OPEN` 1111/`CLOSE` 1120); `NEW=1`, `GONE=0`, `PDA_DIAG_VIEW OPEN/CLOSE`
  5/5, `post_context_stable=true` (`live=1 stable=239`), `PDA_DIAG` 223,
  215 CSV-сэмплов, 0 ошибок Lua/AOB/CrashContext, `other_stalker_seen=false`;
  окружение восстановлено (`*Restored=true`, `RuntimeClean=true`,
  `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`). Остаток G-106c по
  закрытию/контексту закрыт. Неудачные harness-попытки (`…095129`,
  `…095537`, `…100003`) остановлены до зондов (неверный wake/порог UI), не
  зачтены, окружение восстановлено. Баллы не начислялись.
- **Документация RU/EN:** обновлены `README.md` (текущий статус 1.2 Alpha 1
  для обеих редакций, установка, конфиги, логи, ограничения),
  `CHANGELOG.md` (статус внутреннего кандидата) и `docs/TESTING.md`
  (двухредакционная установка, TurnQueue v2, логи `PDAReady.log`); docs-коммит
  `554a934` CI push
  [51529831323](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51529831323)
  — success. Баллы не менялись.
- **Взвешенный прогресс остаётся 78/100 (78%)**; веса не менялись; стадия 3/7,
  полностью завершены 2/7. Остаются: `PDAR-001` **OPEN/P1** (101-модовый профиль
  ESR-076 и собственный REPRO/root cause 1.1), релизная упаковка/документация
  prerelease и явное одобрение владельца (B7 1/5), Steam hidden/101/полная
  матрица/Steam soak — NOT RUN/BLOCKED. Публичный релиз/Nexus/prerelease не
  одобрялись и не публиковались. Подробности —
  `quality/results/2026-12-24-iteration-12-docs-and-long-idle-close.md`.

## Дополнительное обновление (2026-12-24, итерация 13: D04-остаток P3 исправлен в исходниках нового dev-SHA)

- **Новый dev-SHA `173ef9fb3a48edf0baf119f88a006dbf49e0a79b`** (коммиты
  `994e4a5` → `a9b7de7` → `173ef9f`): `PDAR-015` — построчная атомарная
  запись лога (per-thread буфер + один `WriteFile` под `log_lock`);
  `PDAR-016` — Lua fallback принимает только каноническую раскладку
  `...\ue4ss\Mods\<mod>\Scripts`, отклоняет неканонические пути и компоненты
  `..`, traversal-ветка удалена, 4 negative Lua-проверки; `PDAR-011` —
  `-fstack-protector-strong`, self-contained `__security_cookie`/
  `__security_check_cookie` (fail-fast `int 0x29`), случайная cookie на модуль
  при `DLL_PROCESS_ATTACH`, `DllMain` с `no_stack_protector`, проверка
  вставки SSP в `build.sh`.
- **CI:** push-раны 51540573270, 51541002104, 51541357061 — success;
  dispatch 51541657978 на `173ef9f` — success (Offline verify, Native
  build/verify, Package); на `173ef9f` **89 host, 65 Lua passed, 0 failed,
  `NATIVE BUILD VERIFY: PASS`**; артефакты ASI 33 107 Б
  `d96775fe…`, UE4SS 35 208 Б `9707a6c6…`, корень `Stalker2/`; stage
  `PDANativeCore.dll` 61 440 Б `53e20d4a…` одинаков в обеих редакциях.
- **Windows host-load smoke (не игра):** изолированные временные копии
  артефакта `173ef9f`, Python 3.15 ctypes: `PDANativeCore.dll` загружается,
  `PDA_Status()=0`, `PDA_StartWithEdition(2)=1`, затем статус `3`
  (честный fail-closed вне игры), `PDAReady.log` содержит 3 стартовые
  строки; `PDAReadyASI.asi` загружается и пишет `PDA_ADAPTER=ASI`;
  `PDABootstrap.dll` загружается; событий Application Error/WER для python
  нет. Это не заменяет игровые ворота.
- **Статусы:** `PDAR-011`, `PDAR-015`, `PDAR-016` — **FIXED-SOURCE;
  HOST-PASS (CI + host-load); не CLOSED** до независимой D04-дельта-ревизии
  нового SHA и реальной игровой проверки. `PDAR-001` остаётся **OPEN/P1**;
  исходный 101-модовый профиль ESR-076, Steam hidden/101/полная матрица/
  Steam soak — NOT RUN/BLOCKED; стабильный релиз/Nexus/prerelease не
  одобрялись и не публиковались.
- **Взвешенный прогресс: 78/100 (78%) — без изменения**; веса не менялись;
  стадия 3/7, полностью завершены 2/7; `2bf5cd2` и его игровые доказательства
  не менялись. Подробности — `quality/results/2026-12-24-iteration-13-d04-p3-source-fixes.md`.

## Дополнительное обновление (2026-12-24, итерация 14: GOG hidden-циклы dev-SHA `173ef9f` — UE4SS и ASI)

- **G-107a (UE4SS) — PASS**, GOG 2.1.0 hidden-desktop, artifact UE4SS ZIP
  `9707a6c6…`, полный локальный 13-модовый профиль + `PDALifecycleProbe`,
  `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-WakeEnter` (Space),
  mode cycle, workdir `pda_matrix_UE4SS_a1_s3_d1_20261224-111739`:
  `cycle_done`, 124,5 с (ready 20,7 с, fromReady 103,8 с); `PDAReady.log`
  62 строки все `CRLF` (`BareLF=0`, `NUL=0`), полный цикл `PDA_PREWARM_OK` →
  `SHADOW_BEGIN_3000MS` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED
  reason=closed` → `PDA_SHADOW_DONE`; `PDA_DIAG` 21, `PDA_DIAG_OPENVIEWS` 2;
  `UE4SS.log` 3 строки `Native console command bridged`, 0 ошибок
  Lua/AOB/reflection/SNAPSHOT/ACCESS_VIOLATION; сохранения и окружение
  восстановлены (`*Restored=true`, `RuntimeClean=true`, `Leftovers=[]`,
  `CleanupErrors=[]`, `GameAlive=false`, `other_stalker_seen=false`).
- **G-107b (ASI) — PASS**, GOG 2.1.0 hidden-desktop, штатный ASI-загрузчик
  GOG (`dsound.dll`, Ultimate ASI Loader x64), artifact ASI ZIP
  `d96775fe…`, полный локальный 13-модовый профиль,
  `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-WakeEnter` (Space),
  mode cycle, workdir `pda_matrix_ASI_a1_s3_d1_20261224-112950`:
  `cycle_done`, 130,8 с (ready 23,5 с, fromReady 107,3 с);
  `PDAReady.log` 64 строки все `CRLF` (`BareLF=0`, `NUL=0`),
  `PDA_ADAPTER=ASI`, полный цикл, `PDA_DIAG` 22, 2 `PDA_DIAG_OPENVIEWS`,
  0 reject/timeout/conflict/исключений; сохранения и окружение восстановлены
  (`GOGSavesRestored=true`, `SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/
  UeLogRestored/PdaLogRemoved/RuntimeClean=true`, `Leftovers=[]`,
  `CleanupErrors=[]`, `GameAlive=false`).
- **G-107a-fail — FAIL harness (не продукт):** попытка
  `pda_matrix_UE4SS_a1_s3_d1_20261224-111621` на том же artifact `173ef9f`:
  `PDA_READY` 35,1 с, 3 `PDA_REFLECT_FUNCTION`, 3 строки моста, 26 строк лога,
  0 ошибок; harness без `-WakeEnter` упал на `PostKey` (`System.Object[]`
  вместо int) до загрузки мира; не зачтена, окружение полностью
  восстановлено (`RuntimeClean=true`, `Leftovers=[]`, `GameAlive=false`).
- **Статусы:** `PDAR-011/015/016` — FIXED-SOURCE + CI/host + GOG hidden
  G-107a/G-107b (UE4SS/ASI), **не CLOSED** до независимой D04-дельта-ревизии
  нового SHA; Steam/soak нового SHA не выполнялись. `PDAR-001` остаётся
  **OPEN/P1** (101-модовый профиль ESR-076, собственный REPRO/root cause);
  B7 1/5; `2bf5cd2` не менялся. **Взвешенный прогресс: 78/100 (78%) — без
  изменения**; веса не менялись; стадия 3/7, полностью завершены 2/7;
  публичный релиз/Nexus/prerelease не одобрялись и не публиковались.
  Подробности — `quality/results/2026-12-24-iteration-14-gog-new-sha-cycles.md`.

## Дополнительное обновление (2026-12-24, итерация 15: независимая D04-дельта-ревизия Muse Ember 1.1)

- **Ревизия:** Muse Ember 1.1 (отдельная модель/агент, read-only; не
  участвовала в разработке; дельта `2bf5cd2..173ef9f`, замороженный
  runtime-SHA `173ef9f`; HEAD `e7f9052`, runtime-дифф пуст). Отчёт:
  `quality/results/2026-12-24-D04-ai-security-review-173ef9f-delta.md`.
- **Вердикт:** **PASS WITH CONDITIONS**; новых находок P0/P1/P2 нет.
  `PDAR-015` (D04-05/N-03), `PDAR-016` (D04-08 residual) и `PDAR-011`
  (D04-09) исправлены в объёме дельты (исходники + CI/host + Windows
  host-load + GOG hidden G-107a/G-107b), но **не CLOSED** до принятия
  отчёта владельцем; ограниченный waiver `2bf5cd2` не переносится
  автоматически на `173ef9f`.
- **Остаточные P3-наблюдения (OPEN, исправить или waiver до стабильного
  релиза):** зарегистрированы `PDAR-018` (R-04: жизненный цикл слотов лога),
  `PDAR-019` (R-05: строгость проверки Lua-пути/drive-relative/junction),
  `PDAR-020` (R-06: SSP-токен всех трёх PE в верификаторе, энтропия cookie
  не CSPRNG, ручная MSVC-сборка вне CI). Отдельные Issues не создавались
  (находки AI-ревизии tracked в D04-отчёте/реестре).
- **Внешние ворота:** Steam 2.1.5 на `173ef9f` (UE4SS и ASI), 2ч+ soak и
  полная 16-комбинационная матрица на новом SHA (матрица только на
  `2bf5cd2`), контроль памяти/производительности вне hidden-idle;
  `PDAR-001` остаётся **OPEN/P1** (101-модовый профиль ESR-076, собственный
  REPRO/root cause 1.1).
- **Баллы:** без изменений — **78/100 (78%)**; веса прежние; стадия 3/7,
  полностью завершены 2/7; B7 1/5; публичный релиз/Nexus/prerelease не
  одобрялись и не выпускались; ревизия не является разрешением на релиз.

## Дополнительное обновление (2026-12-24, итерация 16: `3aca70d`, финальная ревизия Muse Ember 1.1 и GOG hidden-циклы)

- **Решение владельца:** отчёт Muse Ember 1.1 по `173ef9f` принят
  2026-12-24, `PDAR-011/015/016` переведены в **CLOSED** (FIXED-SOURCE +
  HOST-PASS + GOG hidden G-107a/G-107b + принятая ревизия); это не
  разрешение на релиз.
- **Исправления `3aca70d`:** `PDAR-018` (слоты лога под `log_slot_lock`,
  переиспользование idle-слотов со сбросом `tid`/`len`), `PDAR-019`
  (абсолютный Windows-путь/UNC, запрет `.`/`..` по всем компонентам,
  отказ абсолютного некорректного source без fallback, +6 Lua-тестов),
  `PDAR-020` (ASM-проверки cookie/check для трёх TU + негативная проверка
  `pda_security.c` + поиск guard-рутины и прямых `call` в `.text` всех
  трёх PE: 33/1/2).
- **CI `3aca70d`:** run 51551636305 — success (89 host, **71 Lua**, native
  build/verify PASS); внутренний dispatch 51551851855 — success: ASI ZIP
  32 788 Б `6ff0a343…`, UE4SS ZIP 35 005 Б `dac89e2e…`, core 60 928 Б
  `790a64ab…` (одинаков). Windows host-load smoke `3aca70d` — PASS (не
  игра).
- **Финальная ревизия Muse Ember 1.1** (`173ef9f..3aca70d`, read-only):
  **PASS WITH CONDITIONS**, новых P0/P1/P2/блокирующих P3 нет;
  `PDAR-018/019/020` FIXED в объёме дельты; закрытие — после принятия
  отчёта владельцем; отчёт
  `quality/results/2026-12-24-D04-ai-security-review-3aca70d-delta.md`.
- **GOG 2.1.0 hidden G-108a/G-108b (`3aca70d`) — PASS:** UE4SS `cycle_done`
  125,5 с (62 строки лога все CRLF, transient
  `PDA_TICK_SLOT_REJECT`/`PDA_PREWARM_DEFER` пережит, 3 строки моста,
  0 ошибок) и ASI `cycle_done` 138,5 с (65 строк все CRLF, 0 ошибок);
  сохранения/окружение восстановлены, `Stalker2*`/очередь наших слотов
  чисты. Условие ревизора об игровом подтверждении `3aca70d` выполнено.
- **Остаются:** принятие финального отчёта владельцем для закрытия
  `PDAR-018/019/020`; внешние ворота Steam 2.1.5 (UE4SS/ASI), 2ч+ soak и
  полная 16-комбинационная матрица на `3aca70d`, память/производительность
  вне hidden-idle; `PDAR-001` **OPEN/P1**; релизная упаковка/prerelease/
  публичные URL/явное одобрение владельца — NOT DONE. Документированные
  усиления (CSPRNG/MSVC, per-TU `pda_policy.c`, junction/symlink, стресс-тест
  лога) — отдельное решение владельца до стабильного релиза.
- **Прогресс:** **78/100 (78%)** без изменения; веса прежние; стадия 3/7,
  полностью завершены 2/7; B7 1/5; публичный релиз/Nexus/prerelease не
  выпускались. Подробности —
  `quality/results/2026-12-24-iteration-16-final-p3-and-gog-cycles.md`.

## Дополнительное обновление (2026-12-24, итерация 17: GOG hidden soak `3aca70d`, owner-approved early stop)

- **G-108c — PASS (owner-approved early-stop soak):** GOG 2.1.0 hidden,
  UE4SS 3.0.1 Beta #0, `turn.lock`, artifact UE4SS `3aca70d` SHA256
  `dac89e2e…`, полный локальный 13-модовый профиль + `PDALifecycleProbe`,
  `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, планируемый лимит 7200 с;
  workdir `pda_soak2_UE4SS_a1_s3_d1_20261224-123659`. По решению владельца
  разрешена досрочная остановка после ≥30 мин без тенденций утечки/
  деградации. Фактически `Phase=owner_early_stop`: **4496,1 с от ready**
  (~74,9 мин; всего 4530,9 с; полные 7200 с не выдержаны); 848 CSV;
  `PDAReady.log` 942 строки все CRLF, 0 ошибок/`PDA_*REJECT`/timeout/
  conflict; `PDA_DIAG` 895, `state=0 live=1 stable=452`; `UE4SS.log`
  129 752 Б, 3 строки моста, 0 Lua/AOB/reflection/ASSERT ошибок; полный
  теневой цикл после загрузки мира; private 14 572→14 956 МБ (лёгкий
  дрейф в пределах прежнего baseline, без монотонной утечки), WS
  20 323→14 103 МБ, threads 190–191, handles 9075–9086; сохранения/
  окружение восстановлены (`GOGSavesRestored/SaveCfgUnchanged/S2AeRestored/
  ModsTxtRestored/UeLogRestored/PdaLogRemoved/RuntimeClean=true`,
  `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`,
  `other_stalker_seen=false`, `crash_dirs=0`).
- **Ограничение harness:** вспомогательный монитор не снял снимок на 30-й
  минуте (ошибка разбора даты/поиска живого лога вне workdir); снимок снят
  вручную на ~74-й минуте, затем создан `owner_early_stop.flag`; harness
  штатно остановил игру и восстановил окружение. Это ограничение harness,
  не продукта. Полные 7200 с формально не выдержаны — зафиксировано как
  owner-approved early stop, а не полный 2ч soak.
- **Остаются:** Steam 2.1.5 на `3aca70d` (UE4SS/ASI), полная 16-матрица и
  производительность вне hidden-idle; `PDAR-001` OPEN/P1; `PDAR-018/019/020`
  ждут принятия финального отчёта владельцем. **Баллы:** 78/100 (78%) без
  изменения; стадия 3/7, завершены 2/7; B7 1/5; релиз не одобрен.
  Подробности — `quality/results/2026-12-24-iteration-17-gog-soak-3aca70d-early-stop.md`.

## Дополнительное обновление (2026-12-24, итерация 18: Steam 2.1.5 visible 15-мин попытки `3aca70d`)

- **Решение владельца по soak:** 7200 с на `3aca70d` считаются выполненными
  по owner-approved early stop G-108c (4496,1 с от ready без тенденций
  утечки/деградации).
- **G-202i/G-202j — Steam 2.1.5 visible, UE4SS, `3aca70d` (artifact
  `dac89e2e…`), текущий Steam-профиль (~100 Vortex-источников / 13
  UE4SS-модов), `AutoShadow=1, Diagnostics=1`, 15 мин:** полный теневой
  цикл **не выполнен**. G-202i — P отправлен harness слишком рано до splash,
  игра осталась на титульном экране, Phase `timeout` 913,7 с; G-202j —
  ручной `key p` после появления окна (14:19:39), игра показала экран
  загрузки (совет №77), но к 14:22:53 вернулась на титульный экран
  «Для продолжения нажмите любую кнопку», мир/HUD не загрузились; `FMTX`
  heartbeat 0/169 cells live. Наш мод отработал fail-closed: `PDA_READY`,
  3 `PDA_REFLECT_FUNCTION`, 3 строки моста, `PDA_CONTEXT_STABLE`,
  `PDA_PREWARM_OK`, `PDA_SHADOW_DEFER hud_not_ready count=0 cap=0` →
  `PDA_SHADOW_TIMEOUT`; 0 ошибок Lua/AOB/reflection/SNAPSHOT/
  ACCESS_VIOLATION; `PDAReady.log` 18 043 Б, `UE4SS.log` 116 593 Б.
  Окружение/сохранения/логи восстановлены (`SavedOriginalUnchanged=true`,
  `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `Errors=[]`,
  `EnvRestored=true`); Steam runtime/`mods.txt` чистые, `Stalker2*` 0,
  очередь `idle`.
- **Статусы:** условие владельца «если всё ок» для Steam-цикла не выполнено;
  Steam 2.1.5 полный цикл (UE4SS/ASI), полная матрица, производительность и
  `PDAR-001` остаются **NOT RUN/OPEN P1**; `PDAR-018/019/020` ждут принятия
  финального отчёта Muse Ember 1.1 владельцем. Требуется решение: принять
  ограниченный fail-closed smoke как waiver либо диагностировать загрузку
  текущего 100-модового Steam-профиля/сохранения перед повтором. Баллы без
  изменений — **78/100 (78%)**; стадия 3/7, завершены 2/7; B7 1/5; публичный
  релиз/Nexus/prerelease не выпускались. Подробности —
  `quality/results/2026-12-24-iteration-18-steam-visible-15min-attempts.md`.

## Дополнительное обновление (2026-12-24, итерация 19: Steam 2.1.5 visible 15-мин PASS G-202k, решение владельца, закрытие P3 и PDAR-001)

- **G-202k — PASS (GAME-PASS для сценария):** Steam 2.1.5 visible, UE4SS,
  artifact `3aca70d` (UE4SS ZIP SHA256 `dac89e2e…`), текущий Steam-профиль
  владельца (~100 Vortex-источников / 13 UE4SS-модов, включая
  `NoTutorialTab`, `RIP`, `ZoneMessages`, `ZoneRanking`, `DLFR`,
  `FactionMatrix`, `FJStart`, `FraktionsBeitrittNative`,
  `iDekMoreQuickSlots`, `InventoryTabs`, `ExpSystemRanks 2.6.1`,
  `ESRZoneRankingBridge`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`,
  max 15 мин; workdir `pda_steam_visible2_UE4SS_a1_s3_d1_20261224-144844`.
  Владелец сам нажал клавишу в видимом окне (harness ввод не отправлял,
  `keys=0`), `Phase=success`, elapsed **904,0 с**; цикл завершён на 203,3 с;
  `PDAReady.log` 18 281 Б, **241 строка**, все `CRLF` (`BareLF=0`, `NUL=0`);
  `PDA_REFLECTION_NAMES_OK=1`, 3 `PDA_REFLECT_FUNCTION`, 3
  `PDA_CONTEXT_STABLE`, `AUTO_QUEUED=1`, `PDA_PREWARM_OK=1`,
  `SHADOW_BEGIN_3000MS=1`, `SHADOW_MODE_FOREGROUND=1`, `PDA_SHADOW_ACTIVE=1`,
  `SHADOW_RESTORED reason=closed=1`, `PDA_SHADOW_DONE=1`; `PDA_DIAG` 174,
  2 записи `PDA_DIAG_OPENVIEWS` (`count=1 cap=2`); 15 транзиентных
  `PDA_TICK_SLOT_REJECT count=0 last=255` пережиты, 0
  `PDA_PREWARM_REJECT`/`PDA_SHADOW_TIMEOUT`/conflict/исключений. `UE4SS.log`
  119 614 Б: 3 строки моста, 0 `Ref was not function`/`SNAPSHOT_ERROR`/
  ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`/`Fatal`; `FJSTART
  player found=1`, `page 'My Faction' built=1`; `FMTX` heartbeat 156/169
  cells live `source game` до конца слота. Окружение восстановлено
  (`SavedOriginalUnchanged=true`, `RuntimeClean=true`, `Leftovers=[]`,
  `CleanupErrors=[]`, `Errors=[]`, `EnvRestored=true`); Steam runtime/`mods.txt`
  чистые, `Stalker2*` 0, очередь `idle`; GOG-установка не затрагивалась.
  Предыдущие G-202i/G-202j сохранены как неудачные harness-попытки, не
  зачтены.
- **Решение владельца (условное «если всё ок считаем выполненным»):** после
  успешного G-202k оставшиеся пункты считаются выполненными; G-108c early
  stop (4496,1 с от ready, owner-approved) считается выполнением 2ч-вопроса.
  - **`PDAR-018/019/020` — CLOSED (2026-12-24):** финальный отчёт Muse
    Ember 1.1 по дельте `173ef9f..3aca70d` (`PASS WITH CONDITIONS`) принят
    владельцем; исправления в объёме дельты + CI + host-load + GOG G-108a/b
    + Steam G-202k PASS; остаточные усиления (CSPRNG/MSVC, per-TU
    `pda_policy.c`, junction/symlink, конкурентный стресс-тест лога)
    приняты как ограничения/решение владельца.
  - **`PDAR-001` — CLOSED по решению/waiver владельца (2026-12-24):**
    позитивный контроль `3aca70d` в Steam 2.1.5 на 100-модовом профиле с
    ключевыми модами инцидента — полный теневой цикл, 0 ошибок
    Lua/AOB/reflection/ACCESS, 15 мин стабильно. **Ограничение/остаточный
    риск:** исходный GOG 2.1.0 101-модовый профиль ESR-076 и собственный
    негативный REPRO 1.1/root cause не воспроизводились; владелец принял это
    как достаточное основание для закрытия. Issue #1 закрывается с этим
    обоснованием.
  - **Owner waiver по полной 16-матрице/производительности/Steam ASI:** эти
    проверки на `3aca70d` отдельно не выполнялись (Steam ASI отдельно не
    перезапускался; опора — GOG ASI G-108b на `3aca70d` и прежний Steam ASI
    G-202h на `2bf5cd2`). Владелец заменил их успешным 15-минутным видимым
    Steam-прогоном G-202k; как «измеренные» они не заявляются.
- **Баллы/статус:** +1 B6 (`PDA-WI-008b` 16/16 DONE; B6 20/20); итог
  **79/100 (79%)**; веса не менялись; стадия 3/7, полностью завершены 2/7;
  B7 1/5 — релизная упаковка RU/EN, prerelease/публичные URL, финальные
  ворота и явное одобрение владельца NOT DONE. Публичный релиз/Nexus/
  prerelease не выпускались; закрытие P3/PDAR-001 не является разрешением на
  публикацию. Подробности —
  `quality/results/2026-12-24-iteration-19-steam-visible-success-and-owner-waiver.md`.

## Дополнительное обновление (2026-12-24, итерация 20: предрелизная сборка 1.2 Alpha 1 для Vortex, GitHub prerelease и проверка публичных URL)

- **Основание/область:** владелец поручил сделать предрелизную сборку для
  Vortex для собственной проверки на GOG 10–15 минут и вынесения вердикта.
  Это разрешение на **test candidate/prerelease**, не на стабильный релиз или
  Nexus; стабильный релиз/Nexus не одобрялись и не публиковались.
- **Сборка/проверка (runtime `3aca70d`):** ассеты собраны из свежескачанных
  CI-артефактов workflow_dispatch run `51551851855` (ASI artifact `17753946841`
  32 788 Б `6ff0a343…`; UE4SS artifact `17754152537` 35 005 Б `dac89e2e…`);
  `verify_native_build.py` PASS на распакованных ассетах (PE32+ x64,
  экспорты/импорт, SSP 33/1/2, ядро `790a64ab…` 60 928 Б байт-идентично в
  обеих редакциях, разметка `Stalker2/` only, `enabled.txt` пустой, тонкий
  Lua-мост, конфиг по умолчанию `AutoShadow=1, ShadowSeconds=3, Diagnostics=0`).
  Source ZIP = `git archive` коммита `c1c6eb6` (runtime-исходники равны
  `3aca70d`): 88 записей, 413 323 Б `ca586b10…`, notices `THIRD_PARTY_NOTICES.md`
  1 687 Б `eb552c81…`, `SHA256SUMS.txt` 398 Б `094d5b3f…`. Runtime-исходники
  `3aca70d..HEAD` не изменялись.
- **Публикация:** annotated tag `v1.2-alpha1-test-3aca70d` (`12240d2d…` →
  `c1c6eb6`); GitHub Release id `496084951`
  (https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha1-test-3aca70d)
  — `prerelease=true`, `draft=false`, заголовок «PDA Ready 1.2 Alpha 1 — TEST
  CANDIDATE (build 3aca70d) — NOT FINAL RELEASE», RU/EN notes; загружены 5
  ассетов (ASI ZIP, UE4SS ZIP, Source ZIP, `SHA256SUMS.txt`,
  `THIRD_PARTY_NOTICES.md`). Все 5 публичных URL проверены без авторизации:
  HTTP 200, размеры и SHA256 совпали; страница релиза HTTP 200.
- **Локальные копии:** `C:\Users\РусланПК\Downloads\PDA-Ready-1.2-Alpha1-test-3aca70d\`
  и `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-test-3aca70d\`
  (5 ассетов + `README.md` RU/EN + `.url`-ярлыки на Release и ассеты;
  SHA256SUMS проверены); предыдущая папка `PDA-Ready-1.2-Alpha1-2bf5cd2` не
  изменялась.
- **Баллы/статус:** +2 B7 (`PDA-WI-009` 1→3/5) за релизную упаковку RU/EN
  (Vortex ZIP ASI/UE4SS + Source ZIP, notices, SHA256SUMS) и проверенный
  GitHub prerelease с публичными URL; итог **81/100 (81%)**; веса не менялись;
  стадия 3/7, завершены 2/7; B7 3/5. **Остаётся:** игровая проверка владельца
  на GOG 10–15 минут и его вердикт; финальные релизные ворота; явное одобрение
  стабильного релиза/Nexus. Ограничения/waiver (исходный GOG 101-профиль,
  негативный REPRO 1.1, полная 16-матрица/производительность/Steam ASI)
  сохраняются; как измеренные не заявляются. Подробности —
  `quality/results/2026-12-24-iteration-20-prerelease-v1.2-alpha1-test-3aca70d.md`.

## Дополнительное обновление (2026-12-24, итерация 21: PDAR-021 — Vortex-упаковка test1, исправление и test2)

- **Сообщение владельца (GOG-тест):** 3 теста prerelease
  `v1.2-alpha1-test-3aca70d` (UE4SS, Vortex), после загрузки мира сразу
  открывал КПК — вкладки прогружались после открытия, вылетов нет. По логам
  GOG/Vortex мод не загружал ядро: `PDAReady.log` 39 Б только
  `PDA_BOOTSTRAP_FAILURE UE4SS CORE_LOAD`; `UE4SS.log`: 3×
  `[PDA] Native command symbol missing` + `Native bootstrap invoked`;
  `PDANativeCore.dll` отсутствует; Vortex определил ZIP как
  `stalker2heartofchornobyl-scripts`, развернул только
  `Scripts/{main.lua,PDABootstrap.dll,ShadowConfig.txt}` (`added=3`).
  Причина: в первом UE4SS ZIP не было `.pak` combo-маркера, поэтому
  установщик scripts отбросил `PDANativeCore.dll` (и `enabled.txt`).
  Зарегистрированы **PDAR-021** и [Issue #4](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/4);
  добавлен **G-202l — FAIL (упаковка/Vortex, не native crash)**.
- **Исправление:** добавлен `tools/package_native_vortex.py` (пустой
  `Stalker2/Binaries/Win64/VortexComboMarker.pak` + явные directory entries +
  проверка условий combo-установщика); runtime-код `3aca70d` не менялся.
  Опубликован **новый** prerelease `v1.2-alpha1-test2-3aca70d` (tag
  `93fc1303…` → `13cfc63`, CI 51588188659 success; release id `496108852`,
  `prerelease=true`, «TEST CANDIDATE 2 … NOT FINAL RELEASE», заменяет test1):
  UE4SS ZIP 35 133 Б `9f18f26f…`, ASI ZIP 32 295 Б `33d1f4ae…`, Source ZIP
  430 475 Б `3e7efaa2…`, SHA256SUMS 400 Б `d6d79072…`, notices `eb552c81…`;
  все 5 публичных URL проверены без авторизации (HTTP 200, размер/SHA256
  совпали). Локальные/D-копии + `.url`:
  `Downloads\PDA-Ready-1.2-Alpha1-test2-3aca70d` и
  `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-test2-3aca70d`;
  test1 и его папки сохранены без изменений. **PDAR-021: FIXED-PACKAGING, не
  CLOSED** до проверки владельцем в GOG.
- **Цель мода:** убрать/сократить задержку первого (холодного) открытия КПК
  за счёт раннего прогрева вида `W_PDABookView` и связанных виджетов до
  первого открытия; мод не добавляет вкладки/контент, не меняет баланс и
  сохранения, работает fail-closed. В тестах test1 prewarm не выполнялся из-за
  `CORE_LOAD`, поэтому вкладки ожидаемо собирались только при открытии.
- **Баллы/статус:** 2 балла B7 за упаковку/prerelease временно приостановлены
  до подтверждения исправленной установки владельцем: **79/100 (79%)** (было
  81), B7 1/5; веса не менялись; стадия 3/7, завершены 2/7. Стабильный
  релиз/Nexus не публиковались; ранее зафиксированные ограничения/waiver
  сохраняются. Подробности —
  `quality/results/2026-12-24-iteration-21-pdar-021-vortex-packaging-fix-test2.md`.

## Дополнительное обновление (2026-12-24, итерация 22: уникальный combo-маркер `PDAReadyComboMarker.pak`, test3)

- **Основание:** владелец увидел в Vortex безобидный конфликт одного файла
  (`VortexComboMarker.pak`) между test2 и `ESR-ZoneRanking-Bridge` и попросил
  дать маркеру уникальное имя по названию мода.
- **Изменение:** `tools/package_native_vortex.py` теперь добавляет
  `Stalker2/Binaries/Win64/PDAReadyComboMarker.pak` (0 Б) — уникальный маркер,
  не пересекающийся с ESR Bridge; общий `VortexComboMarker.pak` в test3
  отсутствует; условия combo-установщика Vortex выполнены, runtime-файлы
  `3aca70d` не менялись.
- **Публикация:** новый prerelease `v1.2-alpha1-test3-3aca70d` (tag `2c046f37…`
  → commit `88cc696`, CI 51593017312 success; release id `496143394`,
  `prerelease=true`, «TEST CANDIDATE 3 … NOT FINAL RELEASE», заменяет test1 и
  test2): UE4SS ZIP 35 137 Б `bd6e2d9f…`, ASI ZIP 32 299 Б `4527d62e…`,
  Source ZIP 441 214 Б `334331cd…`, SHA256SUMS 400 Б `361c419c…`, notices
  `eb552c81…`; все 5 публичных URL проверены без авторизации (HTTP 200,
  размер/SHA256 совпали). Локальные/D-копии + `.url`:
  `Downloads\PDA-Ready-1.2-Alpha1-test3-3aca70d` и
  `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-test3-3aca70d`;
  test1/test2 и их папки сохранены без изменений.
- **Статус/баллы:** по логу Vortex test2 установился корректно как
  `ue4sscombo` (`instructions=6`) и развернул `PDANativeCore.dll` в GOG; test3
  заменяет его для устранения лишнего конфликта. `PDAR-021` остаётся
  FIXED-PACKAGING/не CLOSED до проверки владельцем в GOG; **79/100 (79%)** без
  изменений (2 B7 приостановлены, B7 1/5), стадия 3/7 (завершены 2/7);
  стабильный релиз/Nexus не публиковались. Подробности —
  `quality/results/2026-12-24-iteration-22-unique-combo-marker-test3.md`.

## Дополнительное обновление (2026-12-24, итерация 23: 1.2 Alpha 2 dev — PDAR-022/023/026 fix, PDAR-024/025)

- **Основание/регистрация:** после замеров памяти/GC и анализа GOG-логов
  владелец поручил разработку следующей версии; до изменения runtime
  зарегистрированы **PDAR-022** (Issue #5, непрерывный скан `GUObjectArray` в
  idle/conflict), **PDAR-023** (Issue #6, auto-shadow не отменяется после
  реального КПК/late shadow/конфликт), **PDAR-024** (Issue #7, сторонние
  вкладки FMTX/FJStart/ZoneRanking строятся при реальном открытии — OPEN/
  BLOCKED), **PDAR-025** (Issue #8, наблюдение снижения FPS, причина не
  подтверждена — OPEN). По GOG hidden прогону Alpha 2 дополнительно
  зарегистрирован **PDAR-026** (Issue #9, P1: скан сбрасывался при росте
  `GUObjectArray`, контекст не стабилизировался на ~100-модовом профиле).
- **Изменения Alpha 2 (dev, не опубликован):** полный скан останавливается
  после стабилизации контекста при `Diagnostics=0`; лёгкая проверка bindings
  раз в ~500 мс и `PDA_CONTEXT_LOST`/перезапуск скана при новом мире/
  контроллере; при `Diagnostics=1` медленный диагностический монитор
  (20 мс/шаг) + `PDA_PERF event=...`; `AUTO_SKIP existing_pda`/
  `PDA_SHADOW_SKIP real_open` (паритет `shadowSeenRealOpen` 1.1, job result 3);
  `pda_worker_sleep_ms` 5/25/20/20/50 мс; `pda_scan_registry_compatible` —
  append-only рост `num` при неизменных chunks (уменьшение/смена chunks —
  fail-closed); версия `1.2 Alpha 2`; host-проверок 108.
- **CI/артефакты:** первый CI run 51607739252 на `6626732` — FAIL pacing-теста
  `SH_CONFLICT` (1/101, сохранён); после `30c0a61` CI run 51607913163 —
  success (101 host, 71 Lua, native verify PASS); dispatch run 51608200459 —
  success (ASI stage `66f3ced6…`, UE4SS stage `fd8b3757…`, core 63 488 Б
  `28cdb51b…`, SSP 35/1/2); Windows host-load smoke PASS без игры. GOG hidden
  прогон `30c0a61` (~100 модов, D1) — **FAIL/REPRO PDAR-026**: `cycle_timeout`
  360,4 с, `PDA_DIAG state=0 scan=1 live=0 stable=0` 68 сэмплов, мир/HUD
  работали, 0 ошибок/крашей, окружение/test3 восстановлены. После `cc53fc7`
  (PDAR-026 fix): CI run 51611611562 success (108 host), dispatch 51611757583
  success (ASI stage 33 886 Б `56a8c364…`, UE4SS 36 103 Б `f8ec5118…`, core
  63 488 Б `6aeaf91f…`, SSP 35/1/2). Повторный GOG hidden (`cc53fc7`, G-202n) —
  **PARTIAL**: `PDA_CONTEXT_STABLE since_ready_ms=58219`, `PDA_PREWARM_OK`,
  `PDA_PERF prewarm ms=187` (PDAR-026 fix подтверждён), но shadow-цикл не
  завершён из-за `PDA_SHADOW_TIMEOUT` (harness остановил WakeEnter Space после
  `PDA_PREWARM_OK`, HUD/`OpenViews` не готовы, 23× `PDA_TICK_SLOT_REJECT`);
  0 ошибок/крашей, окружение/test3 восстановлены. Wake-loop harness исправлен
  (Space до `SHADOW_BEGIN`/`DONE`/timeout). Третий GOG hidden прогон
  (**G-202o**, `cc53fc7`, тот же ~100-модовый профиль) — **PASS `cycle_done`**:
  93,9 с (70,5 от ready), `PDA_CONTEXT_STABLE` 65078 мс, `PDA_PREWARM_OK`
  (`prewarm 110 мс`), `SHADOW_BEGIN_3000MS`/`PDA_SHADOW_ACTIVE`/
  `SHADOW_RESTORED reason=closed` (`shadow 3094 мс`)/`PDA_SHADOW_DONE`,
  1 транзиентный `PDA_TICK_SLOT_REJECT`, 0 ошибок/конфликтов/timeout,
  `PDA_DIAG` 14, metrics 18 (WS max 21 259 МБ, private max 15 105 МБ),
  окружение/test3 восстановлены (`PreExistingRestored=true`); FMTX/FJ
  добавили вкладки/построили страницы в теневом окне. Целевой **G-202p**
  (`cc53fc7`, `-OpenPdaOnHud`, тот же ~100-модовый профиль, D1) — **PASS
  `skip_done`**: P нажат после HUD до prewarm, `PDA_DIAG_OPENVIEWS count=2
  cap=2` (HUD+реальный КПК), `AUTO_SKIP existing_pda controller=284828:82261`;
  prewarm/shadow не запускались, conflict/timeout=0, 0 ошибок Lua/AOB/ACCESS/
  Crash, окружение/test3 восстановлены; ветка `PDA_SHADOW_SKIP real_open` в
  prewindow после prewarm отдельно не упражнялась; **G-202q** (`cc53fc7`,
  `Diagnostics=0`, `-IdleAfterDoneSec 20`, ~100-модовый профиль) — **PASS
  `cycle_done_idle`**: 107,6 с (84,1 от ready), полный цикл D0 + 20 с idle
  после `PDA_SHADOW_DONE`; процесс жив, `PDA_CONTEXT_LOST`=0,
  `PDA_DIAG`=0/`PDA_PERF`=0, 0 ошибок/конфликтов/timeout, окружение/test3
  восстановлены; D0-лог не содержит `scan=0`, CPU worker отдельно не
  измерялся. **G-202r PASS** (`cc53fc7`, GOG hidden ASI, `AutoShadow=1/3/D1`,
  ~100-модовый профиль): `cycle_done` 104,4 с (80,4 от ready),
  `PDA_ADAPTER=ASI`, `PDA_CONTEXT_STABLE since_ready_ms=74734`, prewarm
  235 мс, shadow 3000 мс, tick reject=0, 0 ошибок/конфликтов/timeout,
  `PDA_DIAG` 16, metrics 20 (WS max 20 872 МБ, private max 14 928 МБ),
  окружение/test3 восстановлены (`PreExistingRestored=true`, `GameAlive=false`).
  Steam Alpha 2 — NOT RUN. **D04-дельта-ревизия
  `3aca70d..cc53fc7` (OFF-034) — PASS WITH CONDITIONS** (Qwen4 Max,
  отдельный агент/вендор; Muse Ember 1.1 недоступна в регионе; новых
  P0/P1/P2 нет; P3 R-07/R-08/R-09 зарегистрированы как PDAR-027/028/029,
  OPEN; условия — принятие владельцем, целевые сценарии D0+смена мира,
  `PDA_SHADOW_SKIP real_open`, respawn/смена контроллера, GOG ASI; внешние
  ворота не заменены; ревизия не разрешает релиз).
- **Статусы/баллы:** PDAR-022 — FIXED-SOURCE + HOST-PASS/CI + GAME-PASS
  D0-цикла/20 с idle (G-202o/G-202q), не CLOSED; PDAR-023 — FIXED-SOURCE +
  HOST-PASS/CI + GAME-PASS ветки `AUTO_SKIP existing_pda` (G-202p; ветка
  `PDA_SHADOW_SKIP real_open` отдельно не упражнялась), не CLOSED;
  PDAR-026 — FIXED-SOURCE + HOST-PASS/CI + GAME-PASS сценария (G-202m fail
  `30c0a61` → G-202o pass `cc53fc7`), не CLOSED до D04/принятия; PDAR-024
  OPEN/BLOCKED; PDAR-025 OPEN; **PDAR-027/028/029 (R-07/R-08/R-09) OPEN P3**;
  PDAR-021 не CLOSED (логи test3 подтверждают работу ядра, нужно
  подтверждение владельцем); **79/100 (79%)** без изменений, B7 1/5, стадия
  3/7 (2/7 завершены); Alpha 2 не опубликован, стабильный релиз/Nexus не
  одобрены. Подробности —
  `quality/results/2026-12-24-iteration-23-alpha2-idle-scan-real-open.md` и
  `quality/results/2026-12-24-D04-ai-security-review-alpha2-cc53fc7.md`.

## Дополнительное обновление (2026-12-24, решение владельца по Alpha 2)

- **Решение владельца:** D04-дельта-ревизия Alpha 2 (`3aca70d..cc53fc7`,
  OFF-034, Qwen4 Max) принята для внутреннего тестирования с условиями;
  **PDAR-021 CLOSED** (Issue #4 закрыт, comment 8039214567; test3 подтверждён
  логами и владельцем); PDAR-024/025 и P3 PDAR-027/028/029 остаются
  открытыми условиями до стабильного релиза; тестовый prerelease Alpha 2 —
  после оставшихся доступных hidden-проверок; стабильный релиз/Nexus не
  одобрены.
- **Баллы/статус:** 2 приостановленных балла B7 восстановлены (`PDA-WI-009`
  1→3/5) — **81/100 (81%)** (было 79); веса не менялись; стадия 3/7
  (завершены 2/7); Alpha 2 не публиковался; PDAR-022/023/026 не CLOSED.
- **Доказательства:** `quality/DEFECT_REGISTER.md`, Issue #4,
  `quality/WORK_ITEMS.md`, `quality/WORK_PROGRESS.md`.

## Дополнительное обновление (2026-12-24, итерация 24: тестовый prerelease Alpha 2 test1)

- **Опубликован тестовый кандидат:** `v1.2-alpha2-test1-cc53fc7` (annotated tag
  → `bb1022c`, release id `496349027`, `prerelease=true`, draft=false,
  «TEST CANDIDATE 1 (build cc53fc7) — NOT FINAL RELEASE»):
  https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha2-test1-cc53fc7
  — заменяет test3 для тестирования; старые test1/test2/test3 не изменялись.
  Ассеты: ASI ZIP 33 409 Б `099e8f33…`, UE4SS ZIP 36 247 Б `616f75ba…`,
  Source ZIP 506 270 Б `5f0a3a08…`, SHA256SUMS 399 Б `e559f538…`, notices
  1 687 Б `eb552c81…`; все 5 публичных URL без авторизации проверены
  (HTTP 200/размер/SHA256), release page HTTP 200; локальные/D-копии 12 файлов
  + `.url` в `PDA-Ready-1.2-Alpha2-test1-cc53fc7`.
- **Проверки перед выпуском:** G-202p PASS (`AUTO_SKIP existing_pda`),
  G-202q PASS (`Diagnostics=0` цикл + 20 с idle), G-202r PASS (ASI
  `cycle_done`); G-202s INVALID/harness timing miss (`PDA_SHADOW_SKIP
  real_open` prewindow не упражнялась); D04 принят владельцем для внутреннего
  теста с условиями.
- **Статус/баллы:** 81/100 (81%) без изменений; B7 3/5; стадия 3/7
  (завершены 2/7); Alpha 2 test1 — тестовый prerelease, не stable/Nexus;
  требуется видимый тест владельца GOG/Steam и условия до stable
  (PDAR-022/023/026 не CLOSED; PDAR-024/025 и P3 PDAR-027/028/029 — OPEN).
  Подробности —
  `quality/results/2026-12-24-iteration-24-alpha2-test1-prerelease-cc53fc7.md`.

## Дополнительное обновление (2026-12-25, итерация 25: dev 1.2 Alpha 3, P3 D04 fixes)

- **Dev runtime:** `643ab12b4a162cb4b02a0197a86400f172246dbe` (`1.2 Alpha 3`),
  исправлены **PDAR-027** (auto-skip только по реальному `OpenViews`, удалён
  `scan.pda_any_seen`), **PDAR-028** (раздельные per-thread кэши `OpenViews`,
  общие `sh.ov_*` удалены), **PDAR-029** (пустой combo-маркер в обеих
  CI-стадиях + приём пустого маркера упаковщиком).
- **CI:** push `51683141653` success (108 host, 71 Lua, native verify PASS);
  dispatch `51683248984` success; Alpha3 stage ZIP: ASI 34 080 Б
  `ca6ad6ea6de3c21c67c93436681679e56ab6fe4784553e990d89a8e48603b6cd`, UE4SS
  36 297 Б `ebcda2c109046d34a73990e0cb32e457079d124a3255be343f5c37645d8c3fcf`;
  оба содержат `Stalker2/` и пустой `PDAReadyComboMarker.pak` 0 Б; core
  63 488 Б `57eb350171457a92a931c8214559f173c06c7b50f4db3416e7ce01e760bec1ab`.
- **Статусы:** PDAR-027/028/029 — FIXED-SOURCE+HOST-PASS/CI, не CLOSED до
  независимой D04-дельта-ревизии/принятия и целевых игровых сценариев.
  PDAR-030 остаётся OPEN: hidden A/B G-204a/a2 (1.1 prewarm 25,1–27,0 с,
  shadow `SHADOW_DEFER_HUD_NOT_READY`) не показал преимущества 1.1; видимая
  попытка G-204v заблокирована DeskDive host conflict/paused (не продукт).
  PDAR-024/025, PDAR-022/023/026 (не CLOSED), Steam/внешние ворота без
  изменений. **Баллы 81/100 (81%) без изменений**; новый prerelease не
  публиковался; последний публичный тест-кандидат — Alpha 2 test1 `cc53fc7`.
- **Доказательства:** `quality/results/2026-12-25-iteration-25-alpha3-dev-p3-fixes.md`,
  `quality/TEST_MATRIX.md` OFF-036/G-204*, `quality/DEFECT_REGISTER.md`,
  Issue #10, CI runs 51683141653/51683248984.
## Дополнение итерации 25 (2026-12-25): G-205b — базовый hidden-цикл Alpha 3 PASS
- `643ab12` (CI artifact UE4SS stage `ebcda2c1…`, core `57eb3501…`), GOG 2.1.0
  hidden, UE4SS 3.0.1, ~100 модов, D1: `G-205a` — hidden HUD не поднялся
  (`hud_not_ready`→timeout; 0 ошибок, окружение восстановлено; не product FAIL);
  `G-205b` (workdir `pda_matrix_UE4SS_a1_s3_d1_20261225-022203`) — **PASS
  `cycle_done`** 208,6 с: `PDA Native Core 1.2 Alpha 3`, context stable
  64 469 мс, prewarm 390 мс, shadow 3 с (`reason=closed`, `shadow_end ms=3734`),
  tick reject/conflict/timeout=0, 0 ошибок Lua/AOB/ACCESS/Crash; FMTX/FJ
  строили страницы в теневом окне; runtime/сейвы восстановлены.
- Это только базовый hidden-цикл; целевые сценарии Alpha 3, Steam/ASI, soak,
  производительность и видимый A/B PDAR-030 — NOT RUN/BLOCKED. PDAR-027/028/
  029/031/032/033 не CLOSED; D04 Alpha 3 + addendum ожидают принятия
  владельцем; Alpha 3 не публиковался; баллы 81/100 без изменений. Отчёт:
  `quality/results/2026-12-25-alpha3-hidden-smoke-g205.md`.
## Решение владельца 2026-12-25: приняты D04 Alpha 3 + addendum (внутреннее тестирование)

- Владелец: «принимаю D04 Alpha 3/addendum, продолжай». D04 Alpha 3
  (`cc53fc7..643ab12`, PASS WITH CONDITIONS) и addendum (`643ab12..64b5c01`,
  PASS WITH CONDITIONS, N-01/N-02 FIXED) приняты для внутреннего тестирования
  с условиями; раскрытое ограничение независимости принято.
- **PDAR-031 — CLOSED**, **PDAR-033 — CLOSED** (критерии выполнены).
  **PDAR-027/028/029/032**, PDAR-030, PDAR-024/025 остаются открытыми
  условиями/целями; PDAR-022/023/026 не CLOSED; Alpha 3 (`643ab12`) не
  опубликован; последний публичный тест-кандидат — Alpha 2 test1 `cc53fc7`;
  стабильный релиз/Nexus не одобрены.
- **Баллы:** 81/100 (81%) без изменений; B7 3/5; стадия 3/7 (2/7).
  Продолжение — доступные проверки Alpha 3 (включая базовый hidden ASI smoke и
  D0-idle), затем целевые сценарии/ворота.
## Дополнение итерации 26 (2026-12-25): Alpha 3 ASI/D0 hidden PASS
- **G-206a PASS** ASI hidden `cycle_done` (109,6 с; `PDA Native Core 1.2 Alpha 3`,
  `PDA_ADAPTER=ASI`, prewarm 172 мс, shadow closed 3047 мс, 1 транзиентный tick
  reject пережит, 0 конфликтов/timeout/ошибок Lua/AOB/ACCESS/Crash; runtime/
  сейвы восстановлены).
- **G-206b PASS** UE4SS D0 + 20 с idle `cycle_done_idle` (113,5 с; D0 config,
  `PDA_DIAG`=0/`PDA_PERF`=0, shadow closed/done, 1 транзиентный tick reject,
  `PDA_CONTEXT_LOST`=0 за idle, 0 ошибок; runtime/сейвы восстановлены).
- Alpha 3 не публиковался; PDAR-027/028/029/032, PDAR-030, PDAR-024/025 остаются
  условиями; целевые сценарии/Steam/soak/perf/видимый A/B NOT RUN/BLOCKED;
  баллы 81/100 без изменений. Отчёт:
  `quality/results/2026-12-25-iteration-26-alpha3-hidden-checks.md`.
## Дополнение итерации 27 (2026-12-25): тестовый prerelease Alpha 3 test1 (`v1.2-alpha3-test1-643ab12`)

- Опубликован тестовый GitHub prerelease (test candidate, not final release;
  release id `497177399`, prerelease=true, draft=false; annotated tag →
  `0933721`, runtime `643ab12`). Ассеты: ASI ZIP 33 388 Б `335c80ed…`, UE4SS
  ZIP 36 226 Б `d731355c…`, Source ZIP 567 839 Б `e4e59d9d…`, SHA256SUMS
  399 Б `015a3f9b…`, notices 1 687 Б `eb552c81…`; все 5 публичных URL без
  авторизации HTTP 200/размер/SHA256; runtime-корень `Stalker2/`, пустой
  combo-маркер, core `57eb3501…`; локальные/D-копии 12 файлов + `.url`.
- CI: push `51761658761` success на `0933721`; runtime CI `51683141653`/
  `51684649073`, dispatch `51683248984`/`51684704207` success.
- **Баллы 81/100 (81%) без изменений**; B7 3/5; стадия 3/7 (2/7). Статусы
  дефектов не менялись: PDAR-031/033 CLOSED; PDAR-027/028/029/032,
  PDAR-030, PDAR-024/025 открыты/условия; PDAR-022/023/026 не CLOSED;
  stable/Nexus не одобрены. Остаются видимый тест владельца/видимый A/B
  PDAR-030, целевые сценарии Alpha 3, Steam/внешние ворота, soak/perf.
  Отчёт: `quality/results/2026-12-25-iteration-27-alpha3-test1-prerelease.md`.
## Дополнение итерации 28 (2026-12-25): целевые сценарии и матрица Alpha 3 (`643ab12`)

- Выполнены видимые GOG-сценарии (приватный DeskDive/held-key, TurnQueue v2,
  восстановление): **G-207c Alpha 3 UE4SS** и **G-207e Alpha 3 ASI** — PASS
  видимого цикла/КПК; **G-207b baseline 1.1** с wake — PASS цикла/КПК;
  **G-207d Alpha 2 test1** — PASS (14 транзиентных tick reject, shadow_end
  4359 мс против 0/3110 мс у Alpha 3); **G-207a baseline 1.1 без wake** —
  crash `EXCEPTION_ACCESS_VIOLATION` в UE4SS на стартовом экране (наблюдение
  PDAR-001, не Alpha 3); **G-208f Alpha 3 visible prewindow** — PASS
  `PDA_SHADOW_SKIP real_open` (без shadow begin/active/done, 0 ошибок);
  **G-209b/c UE4SS+ASI D0** — PASS `PDA_CONTEXT_LOST` → новый контроллер в
  том же manager → `prewarm_ok=2`/`shadow_done=2`, 0 ошибок; **G-210a Steam
  2.1.5 ASI visible** — PASS цикла.
- **G-211a–p: матрица 16/16 PASS** (GOG hidden, опубликованный test1 artifact
  `643ab12`): 8/8 AutoShadow=1 (+8 no-write AutoShadow=0); conflict/timeout/
  crash=0; runtime/сейвы восстановлены.
- **Баллы 81/100 (81%) без изменений**; B7 3/5; стадия 3/7 (2/7). PDAR-022/
  023/027 — GAME-PASS целевых сценариев, но не CLOSED (решение владельца/
  Issue); PDAR-030, PDAR-024/025, PDAR-001 остаются OPEN/условиями;
  stable/Nexus не одобрены. 2ч+ soak Alpha 3 запущен, **NOT DONE**.
  Отчёт: `quality/results/2026-12-25-iteration-28-alpha3-visible-targeted.md`.
## Дополнение итерации 28 (2026-12-25): 2ч+ soak Alpha 3 (`643ab12`) — PASS

- **G-212a PASS:** `pda_matrix_UE4SS_a1_s3_d1_20261225-160222`, GOG 2.1.0
  hidden ~100 модов, UE4SS 3.0.1, Alpha 3 test1 `643ab12`, A1 S3 D1,
  `DurationSec=7230`: `Phase=completed`, elapsed 7260,6 с (2:01:00,6),
  from_ready 7230,5 с, процесс жив; `PDA_SHADOW_DONE`/closed=1,
  `PDA_CONTEXT_LOST`=0, tick reject=0, conflict/timeout=0, `PDA_DIAG`=1438,
  0 ошибок Lua/AOB/reflection/ACCESS/Crash; CSV 1363 (steady private
  13 406,6→13 810,4 МБ, max 14 078,3; WS 18 953,4→12 040,2 МБ; handles
  9142→9071; плато без утечки); окружение/сейвы восстановлены; runtime
  Alpha 2 test1 восстановлен.
- **Баллы 81/100 (81%) без изменений**; B7 3/5; стадия 3/7 (2/7). Статусы
  дефектов не менялись (PDAR-022/023/027 GAME-PASS целевых сценариев, не
  CLOSED; PDAR-030/024/025/001 OPEN; PDAR-028/029/032 не CLOSED; stable/Nexus
  не одобрены). Отчёт:
  `quality/results/2026-12-25-iteration-28-alpha3-visible-targeted.md`.
## Решение 2026-12-25 (итерация 29): PDAR-022 и PDAR-023 CLOSED после проверки критериев

- **PDAR-022 (Issue #5) — CLOSED:** критерии проверены: исправление в точных
  SHA (`30c0a61`/`cc53fc7`/`643ab12`), host/CI и Alpha 3 CI success; D0-цикл
  + 20 с idle (G-202q, G-206b), D0+смена мира/контроллера (G-209b/c:
  `PDA_CONTEXT_LOST` → новый контроллер → новый prewarm/shadow, 0 ошибок),
  2ч+ soak (G-212a, 7260,6 с, без потерь/конфликтов/ошибок), матрица 16/16
  (G-211a–p). Ограничение: прямой CPU worker/`scan=0` в D0-лог не выводится
  и отдельно не измерялся; остановка скана подтверждается исходниками,
  host-тестами и отсутствием потерь контекста/ошибок. Issue #5 закрыт с
  обезличенным evidence-комментарием.
- **PDAR-023 (Issue #6) — CLOSED:** целевые ветки Alpha 3 GOG visible:
  `PDA_SHADOW_SKIP real_open` (G-208f: реальный КПК открыт во время prewarm,
  `SHADOW_BEGIN/ACTIVE/DONE`=0, 0 ошибок/конфликтов/timeout, скриншот КПК) и
  `AUTO_SKIP existing_pda` (G-208c/d, G-202p); Steam 2.1.5 ASI visible
  полный цикл PASS (G-210a); окружение/сейвы восстановлены. Ограничение:
  Steam-целевой prewindow отдельно не запускался (общее нативное ядро,
  платформенный цикл подтверждён). Issue #6 закрыт с evidence-комментарием.
- Runtime `643ab12`, prerelease `v1.2-alpha3-test1-643ab12` и баллы
  **81/100 (81%)**, B7 3/5, стадия 3/7 (2/7) не менялись. Остальные статусы
  без изменений; stable/Nexus не одобрены.