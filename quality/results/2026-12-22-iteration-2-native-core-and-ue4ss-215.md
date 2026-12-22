# Отчёт итерации 2: единое нативное ядро 1.2 Alpha 1 (ASI + UE4SS), динамическое discovery и UE4SS 2.1.5

**Дата:** 2026-12-22
**ID задач:** PDA-WI-004a (B3, 8), PDA-WI-005a (B4, 2), PDA-WI-007a (B5, 5),
PDA-WI-008a (B6, 4); начаты/не завершены: PDA-WI-004b, PDA-WI-005b, PDA-WI-007b,
PDA-WI-008b
**Ветка:** `dev/1.2`
**Проверенный SHA:** `b569d62019facf2b2f5768d27a3ecd9c280c4633`
**CI:**
- push [run 51127721023](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51127721023) — success (`offline-verify` + `native-build`);
- workflow_dispatch [run 51127876356](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51127876356) — success (сборка и проверка стадий ASI/UE4SS 1.2 Alpha 1; внутренние CI-артефакты, не релиз).
**Взвешенный прогресс:** было 25/100 → стало **44/100 (44%)**.
**Стадия:** 2/7 завершены полностью; этап 3/7 выполнен частично (ядро/сборка/
discovery/layout/loader smoke в GOG; полный теневой сценарий не проверен).
**Рекомендуемый уровень размышлений:** high.

## 1. Решения владельца и задание итерации

Владелец (2026-12-22) согласовал приоритеты P0-1 → P0-2 → P0-3, P1 и P2,
разрешил реальные GOG/Steam-прогоны через hidden desktop с резервным
копированием/восстановлением, указал на необходимость актуального UE4SS/фикса для
патча 2.1.5 (Nexus mod 3405) и потребовал:

- искать исходники `PDAWarm.dll` на GitHub владельца;
- сделать **ASI-редакцию с единым нативным ядром**, как в `ExpSystemRanks`
  (общее ядро + тонкие загрузчики ASI/UE4SS, без дублирования логики в Lua);
- обеспечить работу на разных версиях игры аналогично `ExpSystemRanks`
  (динамическое разрешение, fail-closed, без привязки к конкретному EXE);
- оставить репозиторий публичным с именем `PDA-Ready-Early-PDA-Initialization`.

**Ожидаемое поведение:** единое ядро + тонкие загрузчики собираются в CI,
динамически разрешают символы игры и безопасно выполняют discovery/layout на
GOG 2.1.0 без привязки к SHA256 EXE; окружение после игровых smoke-тестов
восстанавливается; baseline 1.1 и файлы ExpSystemRanks не изменяются.
**Допустимые изменения:** `source/native/`, `tools/verify_native_build.py`,
`.github/workflows/ci.yml`, документация/quality; временные изменения игровых
установок только в рамках hidden-desktop smoke с backup/restore.

## 2. Поиск исходников `PDAWarm.dll`

Полный отчёт — `source/README.md`. Проверены все репозитории владельца (включая
private: `ExpSystemRanks`, `stalker2-anomaly-overhaul`, `GhostsOfDaysGoneBy`,
`Python-lessons`, `PDA-Ready-Early-PDA-Initialization`), все ветки/теги,
рекурсивные деревья, code search (`PDAWarm`, `PDALifecycleProbe`,
`ShadowStartAuto5`, `PDA Shadow Open`, `DCRNativeMultiASI`), commit search и
gists. Исходников `PDAWarm.dll` нет; в `ExpSystemRanks` есть только read-only
документ ESR-076, упоминающий внешний `PDA-Shadow`. Вариант A невозможен;
по согласованному P0-1 выполняется вариант B (чистовая реконструкция).

## 3. Что реализовано (clean-room 1.2 Alpha 1)

- `source/native/pda_policy.h/.c` — переносимая логика: строгий парсер конфига,
  план вставки/восстановления `OpenViews`, политика foreground/ввода, парсер и
  поиск PE-паттернов.
- `source/native/pda_core.c` — единое нативное ядро `PDANativeCore.dll`:
  - динамическое разрешение `GameEngine::Tick`, `FName::ToString`,
    `UObject::ProcessEvent` (из проверенного хвоста вычисляется
    `GUObjectArray`), `GMalloc` (и `Free` в его vtable), функции PDA-вида
    (`fn(manager,10)`); никакого `BCrypt`/хеш-гейта EXE;
  - проверка PE32+ x64, исполняемых страниц, layout `GUObjectArray`, владения
    GMalloc; ожидание инициализации object array;
  - чтение имён через `FName::ToString` с проверкой владельца памяти;
  - классификация объектов по классам (`UIManagerEx`, `GameEngine`/
    `Stalker2GameEngine`, `BP_Stalker2PlayerContoller_C`, `BP_Stalker2Character_C`,
    `W_PDABookView_C`), reflection-поиск свойств (`Pawn`, `OpenViews`);
  - планировщик game-thread задач через временную подмену слота vtable Tick с
    проверкой/восстановлением слота;
  - автомат: 4 стабильных полных прохода сканирования → одна попытка на
    контроллер (до 64) → `fn(manager,10)` с валидацией класса/`view_id` →
    проверка `OpenViews` (`count==1`, `capacity>=2`, HUD-view `id=0x11`) →
    CAS слота 1 и count 1→2 → окно 3/5с с проверкой контекста/foreground/ввода →
    восстановление count 2→1 и слота 1; любые несоответствия — fail-closed
    конфликт без дальнейших записей.
- Тонкие загрузчики: `pda_asi_loader.c` → `PDAReadyASI.asi` (вызывает
  `PDA_StartWithEdition(1)`), `pda_ue4ss_loader.c` → `PDABootstrap.dll`
  (`luaopen_PDABootstrap`, вызывает `PDA_StartWithEdition(2)`), `ue4ss_main.lua`
  (388 байт, только `require("PDABootstrap")` + сообщение; логики нет).
- Сборка: `source/native/build.sh` (clang/lld, `/nodefaultlib`), `.def`,
  `win_support.s`; проверка `tools/verify_native_build.py`.
- Тесты: 46 host-проверок (`tests/test_policy.c`), 45 Lua-проверок (включая
  Test 6 для тонкого `main.lua`).

## 4. Проверки и результаты

### 4.1 Офлайн/CI (HOST-PASS, `b569d62`)

- CI push 51127721023 — success, в т.ч. job `Native core build and verification`:
  host policy tests 46/46, clang/lld сборка, `verify_native_build.py` PASS.
- CI dispatch 51127876356 — success. Артефакты (ZIP с корнем `Stalker2/`,
  внутреннее CI-зеркало, **не релиз**):
  - `PDA-Ready-1.2-Alpha1-UE4SS-stage`: ZIP 23 378 байт, SHA256
    `8a0f2b8264aaa81871a97f70322ab3696976229e4e399b07e69c3e4ba906cea2`
    (id 17577345487);
  - `PDA-Ready-1.2-Alpha1-ASI-stage`: ZIP 22 296 байт, SHA256
    `73f07569efd944d9d234ebbaddd8dcef6076cf2404c713bfe97307a0bdbb1bf5`
    (id 17576498561);
  - `PDANativeCore.dll`: 40 960 байт, SHA256
    `91015f5a81f17f5d363a016c5181afd10c3fc6c7b632e696eee38ee184f37d63`
    (байт-в-байт одинаков в обеих редакциях);
  - `PDAReadyASI.asi`: 3 072 байта, SHA256
    `6c29573c824bca4e62250a210fbb43b98facfaf5a6ce2cd4f9d2e6638c5a86ff`;
  - `PDABootstrap.dll`: 3 584 байта, SHA256
    `a9b08dca4c02609d058744d71f26b20e78b89f13680643cc6f8e0a43c57790e6`;
  - `main.lua`: 388 байт, SHA256
    `a852cc9efe354f4017077d881db823deee7772fd72c6cc2efc10f81d967469f7`;
  - `ShadowConfig.txt`/`PDAShadowConfig.txt`: 162 байта, SHA256
    `b64695126562b0cdd8e3ae62ad7bf5cc956fa36319744a58bc7c4b1630d66f61`.
- `verify_native_build.py` подтвердил: PE32+ x64; экспорты ядра
  `PDA_Start`, `PDA_StartWithEdition`, `PDA_Status`; экспорт
  `luaopen_PDABootstrap`; импорт `PDANativeCore.dll` в ASI; маркер
  `PDA Native Core 1.2 Alpha 1`; отсутствие `PROFILE_SELECTED_GOG/STEAM`,
  `PROFILE_OK_SHA256`, `BCryptOpenAlgorithmProvider`; точные layout стадий с
  корнем `Stalker2/`.
- Статическая проверка паттернов на реальных EXE (read-only, Python):
  GOG 2.1.0 — `TICK=0x68FEEE`, `FNAME=0x1FDCD42`, `PROCESS_EVENT=0x207F260`,
  `GMALLOC=0x9FEB640`, `VIEWFN=0x316BB80`, `GUOBJECTARRAY=0xA0EE900`;
  Steam 2.1.5 — `TICK=0x6A7BCA`, `FNAME=0x204D520`,
  `PROCESS_EVENT=0x212C7B8`, `GMALLOC=0x9FBE700`, `VIEWFN=0x2FC619A`.
  Все паттерны имеют уникальные совпадения/цели.

### 4.2 Реальная игра: GOG 2.1.0 hidden-desktop smoke (PASS для smoke-объёма)

Установка `D:\Program Files (x86)\STALKER 2 Heart of Chornobyl`, скрытый рабочий
стол (`CreateDesktop` + `CreateProcess` с `lpDesktop`, без перехвата рабочего
стола владельца), CI-артефакт `b569d62`, `AutoShadow=0` (ядро только
discovery/layout/конфиг/loader, без вызова игровых функций и записи в память).

- **UE4SS-редакция (`PDA_ADAPTER=UE4SS`) — PASS:** в `PDAReady.log`:
  `PDA Native Core 1.2 Alpha 1`, `PDA_DISCOVERY_BEGIN` … все RVA совпали с
  офлайн-расчётом, `PDA_DISCOVERY_OK`, `LAYOUT_OBJECT_ARRAY_OK`,
  `SHADOW_CONFIG auto=false seconds=3 diagnostics=false`, `PDA_READY`,
  `PDA_AUTO_DISABLED config AutoShadow=0`. Игра не падала; после теста
  восстановлены `mods.txt`, `UE4SS.log`, удалены тестовый мод/ядро/лог;
  SaveGames не изменены, `S2AE.cfg` hash не изменён, процессов/лишних файлов нет
  (`SaveGamesUnchanged=true`, `S2AeUnchanged=true`, `ModsTxtRestored=true`,
  `UeLogRestored=true`, `Leftovers=[]`, `GameProcessAlive=false`).
- **ASI-редакция (`PDA_ADAPTER=ASI`, Ultimate ASI Loader 10.1.0 в `dsound.dll`)
  — PASS:** `PDA_CONFIG_FILE=PDAShadowConfig.txt`, те же RVA,
  `LAYOUT_OBJECT_ARRAY_OK`, `PDA_READY`, `PDA_AUTO_DISABLED`. Окружение
  восстановлено (`SaveGamesUnchanged=true`, `S2AeUnchanged=true`,
  `PdaLogRemoved=true`, `LeftoverFiles=[]`, `UeLogRestored=true`,
  `GameAlive=false`).

### 4.3 Steam 2.1.5 / UE4SS fix (BLOCKED/NOT RUN)

- Локальная копия фикса Nexus 3405: `UE4SS fix for game patch 2.1.5 3405 1.0.0
  2026-12-22T00-49Z oEertexJ3.zip` (2025 байт, SHA256
  `f788816b743d482ac1696b46e0571e4cfb25e6ad6e6438fdf90703cf2d8f60e2`);
  содержит `Stalker2/Binaries/Win64/ue4ss/UE4SS_Signatures/GUObjectArray.lua` и
  `ProcessLocalScriptFunction.lua` + README (требуются для Lua-модов на Steam
  2.1.5; в текущем `UE4SS.log` до фикса — ошибка AOB
  `ProcessLocalScriptFunction`).
- Попытка hidden-desktop Steam 2.1.5 с временно применённым фиксом: UE4SS не
  дошёл до загрузки Lua-модов (останов на ранней инициализации, та же
  особенность, что зафиксирована в ESR-072 для Steam); `PDAReady.log` не создан.
  Результат **BLOCKED/NOT RUN**; после попытки проверено и восстановлено
  окружение (сигнатуры/`mods.txt`/`UE4SS.log`, лишние файлы/процессы удалены).
  Видимый Steam-прогон требует отдельного согласования владельца. Паттерны для
  Steam 2.1.5 проверены только статически (см. §4.1).

## 5. Что не проверено / ограничения

- Полный теневой сценарий 1.2 (`AutoShadow=1`: `fn(manager,10)`, вставка в
  `OpenViews`, окно 3/5с, восстановление, конфликты) в игре **не проверялся**.
- PDAR-001 (сенсорный дефект 1.1) **не воспроизведён и не закрыт**; удаление
  Lua-циклов в 1.2 — архитектурное изменение, а не доказанное исправление.
- Команды `PDAShadowTest`, `PDAShadowTest5`, `PDAShadowAbort` в 1.2 Alpha 1 пока
  не перенесены в тонкую оболочку/ядро.
- Steam-матрица (ASI+UE4SS, 2.1.5) не выполнена; независимая security-ревизия —
  `SKIPPED до новых распоряжений владельца`; публичный релиз/prerelease не
  выпускались (только внутренние CI-артефакты).
- Сырые логи/сводки smoke-тестов сохранены локально в
  `%TEMP%\opencode\pda_smoke_*` / `pda_asi_smoke_*`; тестовые crash-артефакты
  вынесены в `%TEMP%\opencode\pda_smoke_crash_evidence`; в публичный репозиторий
  не включены.

## 6. Следующий шаг

1. Контролируемый GOG-прогон `AutoShadow=1` на одноразовом сохранении (с
   резервной копией и восстановлением) для проверки `PDA_PREWARM_OK` →
   `SHADOW_ACTIVE` → `SHADOW_RESTORED`/конфликтов; при необходимости —
   предзагрузка класса `W_PDABookView_C` и правка по логу.
2. Негативный/позитивный контроль PDAR-001 (1.1 vs 1.2), вернуть команды,
   расширить negative/state-machine тесты и CI.
3. Steam-матрица (видимый прогон по согласованию либо иная безопасная схема),
   затем soak/метрики, документация RU/EN, prerelease только после ворот
   `quality/ACCEPTANCE.md` и одобрения владельца.
