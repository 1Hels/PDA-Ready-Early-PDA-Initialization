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
