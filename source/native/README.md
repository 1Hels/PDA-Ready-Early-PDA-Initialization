# PDA Native Core 1.2 Alpha 3 (clean-room unified core)

Этот каталог содержит новую архитектуру PDA Ready — **единое нативное ядро**,
которое используется двумя тонкими загрузчиками:

| Редакция | Загрузчик | Общие файлы | Требования |
|---|---|---|---|
| ASI | `PDAReadyASI.asi` | `PDANativeCore.dll` | Ultimate ASI Loader x64 (например, `dsound.dll`/`dinput8.dll` в `Win64`) |
| UE4SS | `ue4ss/Mods/PDALifecycleProbe/Scripts/main.lua` + `PDABootstrap.dll` | `PDANativeCore.dll` | актуальный UE4SS, совместимый с версией игры |

`PDANativeCore.dll` в обеих редакциях **байт-в-байт одинаковый**. Lua-обёртка
не содержит логики жизненного цикла, опросов, UI или конфигурации: `main.lua`
только вызывает `require("PDABootstrap")`, который загружает `PDANativeCore.dll`
и вызывает `PDA_StartWithEdition(2)`. ASI-загрузчик вызывает
`PDA_StartWithEdition(1)`. Повторный/смешанный адаптер отклоняется.

## Файлы

- `pda_policy.h`, `pda_policy.c` — переносимая логика (парсер конфига, план
  вставки/восстановления OpenViews, политика foreground/ввода, парсер и
  сопоставление PE-паттернов); покрыта host-тестами.
- `pda_core.c` — нативное ядро: динамическое разрешение символов игры по
  PE-паттернам (без таблицы известных SHA256/RVA EXE), работа с GUObjectArray,
  `FName::ToString`/конструктор FName через проверенный GMalloc, классификация
  объектов, нативная предзагрузка класса `W_PDABookView_C` через проверенные
  reflection-UFUNCTION и `ProcessEvent`, планировщик game-thread задач через
  временную подмену слота vtable `GameEngine::Tick` с восстановлением, автомат
  теневого окна (`OpenViews`).
- `pda_asi_loader.c` — тонкий ASI-загрузчик.
- `pda_ue4ss_loader.c` — Lua C-модуль `PDABootstrap` (`luaopen_PDABootstrap`).
- `ue4ss_main.lua` — тонкий Lua-мост: загружает `PDABootstrap` и регистрирует
  консольные команды `PDAShadowTest`, `PDAShadowTest5`, `PDAShadowAbort`,
  вызывая экспорты ядра `PDA_LuaShadowTest3/5`/`PDA_LuaShadowAbort` через
  `package.loadlib`; логики автомата/UI/конфига в Lua нет.
- `PDAShadowConfig.txt` — конфиг по умолчанию (`AutoShadow=1`,
  `ShadowSeconds=3`, `Diagnostics=0`).
- `*.def`, `win_support.s`, `build.sh` — кросс-сборка Clang/LLD под Windows x64
  (Ubuntu CI); допускается сборка MSVC вручную.
- `tests/test_policy.c`, `tests/run_host_tests.sh` — 108 host-проверок
  (политика конфига/команд/плана вставки-восстановления, темпа worker/скана,
  append-only роста `GUObjectArray`, auto-skip реального КПК, паттернов,
  границ путей и дедлайнов планировщика).

## Динамическое разрешение (без привязки к версии игры)

Ядро не содержит хешей EXE и таблиц RVA известных сборок. При старте оно
сканирует исполняемые секции текущего PE-образа по сигнатурам:

- `GameEngine::Tick` (для планировщика game-thread);
- `FName::ToString` (чтение имён UObject/классов);
- конструктор `FName::FName(const wchar_t*)` (интернирование FName-путей и
  имён; первые 16 байт пролога замаскированы, т.к. UE4SS может ставить туда
  hook-переход; корректность проверяется round-trip через `FName::ToString`);
- `UObject::ProcessEvent` (из его проверенного хвоста вычисляется
  `GUObjectArray`, как в ExpSystemRanks);
- глобальный указатель `GMalloc` (и слот `Free` в его vtable);
- функция создания/получения PDA-вида (`UIManagerEx`-метод с сигнатурой
  `(rcx=manager, edx=10) -> UObject*`), проверенная маскированной сигнатурой.

Офлайн-проверка сигнатур на реальных исполняемых файлах (2026-12-22):

| Паттерн | GOG 2.1.0 (RVA) | Steam 2.1.5 (RVA) |
|---|---|---|
| GameEngine Tick | `0x68FEEE` | `0x6A7BCA` |
| FName::ToString | `0x1FDCD42` | `0x204D520` |
| FName ctor (wide) | `0x1FDBD2E` | `0x204C670` |
| ProcessEvent | `0x207F260` | `0x212C7B8` |
| GMalloc global ptr | `0x9FEB640` | `0x9FBE700` |
| PDA view function | `0x316BB80` | `0x2FC619A` |

Для `PDA view function` офлайн найдено уникальное совпадение маскированной
сигнатуры в обоих EXE; для остальных паттернов — единственный hit/единственный
target. После разрешения ядро проверяет layout GUObjectArray, кодовые страницы,
владение GMalloc и (в рантайме) строгую форму `OpenViews`/связей объектов;
при любом несоответствии — fail-closed без записи в память.

## Нативная предзагрузка класса PDA (reflection + ProcessEvent)

Перед вызовом `fn(manager, 10)` ядро само загружает класс
`W_PDABookView_C`, как это делал Lua-этап `LoadAsset` в 1.1, но без UE4SS API:

1. При старте через `FName::FName(const wchar_t*)` создаются и проверяются
   round-trip через `FName::ToString` идентификаторы имён
   `AssetRegistryHelpers`, `AssetRegistryImpl`, `AssetRegistry`,
   `GetAssetRegistry`, `GetAsset`, `GetAssetByObjectPath` и пути класса
   `/Game/GameLite/FPS_Game/UIRemaster/PDA/W_PDABookView.W_PDABookView_C`.
2. Фоновый проход GUObjectArray ищет объекты класса `Function` с этими
   FName-именами и проверяет владельца (`UClass` и его CDO; для CDO
   допускаются template-flags через отдельную проверку identity). Дубликаты и
   конфликты владельцев отклоняются (`PDA_REFLECT_CONFLICT`).
3. Для каждого UFunction проверяются native/static flags, `ParmsSize`,
   `ReturnValueOffset`, свойства (`Function`/`DelegateFunction`+offsets/sizes)
   и имена параметров (`InAssetData`, `ObjectPath`,
   `bIncludeOnlyOnDiskAssets`, `ReturnValue`). При несоответствии —
   fail-closed (`PDA_ASSET_REJECT reflection`/`asset_class_name` и т.п.).
4. На game-thread через проверенный `UObject::ProcessEvent` выполняются:
   `UAssetRegistryHelpers::GetAssetRegistry()` →
   `IAssetRegistry::GetAssetByObjectPath(FName, false)` (TScriptInterface →
   UAssetRegistryImpl CDO; возвращается FAssetData) →
   `UAssetRegistryHelpers::GetAsset(FAssetData)` → `W_PDABookView_C`.
   Полученный объект проверяется по GUObjectArray и имени класса; только после
   этого вызывается `fn(manager, 10)`. При `0` результат повторяется до 20 раз
   с шагом 100 мс (класс может стать видимым не сразу), затем отказ.

## Контракт безопасности теневого окна

1. Найти ровно один живой `UIManagerEx`, один `GameEngine`, один
   `PlayerController` с живым `Pawn` (через reflection-свойство `Pawn`);
   выдержать 4 одинаковых полных прохода сканирования.
2. Одна попытка на идентичность контроллера (до 64 контроллеров).
3. Источник истины — `OpenViews` (offset свойства находится через reflection,
   а не жёстко). Пустой `TArray` (`count==0, capacity==0`) — валидное состояние
   «HUD ещё не готов», а не повреждённый массив. Требуется: `count==1`,
   `capacity>=2`, слот 0 — живой HUD-вид с `view_id==0x11`, слот 1 читаем,
   целевой вид валиден и не открыт реально. Ожидание готовности HUD ограничено
   (120 с, повтор каждые 250 мс); при отсутствии HUD — таймаут без записи в
   память.
4. Вставка: проверенная запись на game-thread (read-check-write-readback)
   слота 1 (`old spare -> target`), затем count (`1 -> 2`); это не аппаратный
   CAS, эксклюзивность обеспечивается game-thread job. При ошибке/расхождении —
   `SHADOW_CONFLICT_*` и запрет дальнейших записей.
5. Окно 3/5 с: проверка контекста, `OpenViews`, foreground/ввода; при
   контексте/вводе/завершении — восстановление: проверенная запись count
   (`2 -> 1`), затем слота 1 (`target -> old spare`), проверка структуры;
   любое расхождение — конфликт/отказ. Постоянный отказ планировщика/abort
   ограничен дедлайном (≥3 попыток и ≥15 с) и переводит состояние в
   `SHADOW_CONFLICT_SCHEDULE_TIMEOUT_EXIT_GAME`/`PDA_CONFLICT_DISABLED`.
6. `AutoShadow=0` — автоматическое окно не запускается, `fn(manager,10)` не
   вызывается и `OpenViews` не изменяется; ядро продолжает только чтение
   реестра для готовности контекста/reflection и ручных команд.

### 1.2 Alpha 3 dev: исправления P3 D04 (PDAR-027/028/029)

- **PDAR-027 (R-07):** удалён `scan.pda_any_seen`; в `SH_IDLE` auto-skip
  выполняется только при реальном открытом КПК в `OpenViews`
  (`worker_real_pda_open`), а не при существовании любого экземпляра
  `W_PDABookView_C` (включая собственный предпрогретый вид). Предотвращает
  пропуск prewarm для нового контроллера после respawn/смены контроллера в
  том же мире.
- **PDAR-028 (R-08):** общий кэш `sh.openviews_prop_off`/`ov_prop_known`/
  `ov_cls` удалён; worker и game-thread jobs используют раздельные кэши
  (`ovprop_worker_cache`/`ovprop_game_cache`) через `worker_read_openviews`/
  `read_openviews`; кросс-поточных записей нет. Проверки заголовка/двойного
  чтения/fail-closed `read_openviews` сохранены.
- **PDAR-029 (R-09):** CI `package` job добавляет пустой
  `Stalker2/Binaries/Win64/PDAReadyComboMarker.pak` в обе стадии перед upload;
  `tools/package_native_vortex.py::read_stage` принимает опциональный пустой
  маркер в CI-стадии и канонически пересоздаёт его в финальном ZIP; непустой
  маркер отклоняется. Артефакты Alpha 3: `PDA-Ready-1.2-Alpha3-ASI-stage` и
  `PDA-Ready-1.2-Alpha3-UE4SS-stage`.
- **Статус:** dev-коммит `643ab12` (`1.2 Alpha 3`), CI push `51683141653`
  success (108 host, 71 Lua, `NATIVE BUILD VERIFY: PASS`), dispatch
  `51683248984` success; stage-артефакты и combo-маркер проверены. PDAR-027/
  028/029 — FIXED-SOURCE+HOST-PASS/CI, **не CLOSED** до принятия и целевых
  игровых сценариев. **Опубликован тестовый prerelease
  `v1.2-alpha3-test1-643ab12`** (test candidate, not final release; release id
  `497177399`, tag → `0933721`, CI push `51761658761` success; все 5 публичных
  URL проверены, локальные/D-копии созданы). Подробности —
  `quality/results/2026-12-25-iteration-25-alpha3-dev-p3-fixes.md`,
  `quality/results/2026-12-25-iteration-27-alpha3-test1-prerelease.md`.

### 1.2 Alpha 2: idle-скан, паритет `shadowSeenRealOpen`, темп worker (PDAR-022/023)

- **Остановка полного скана (PDAR-022):** после `stable_passes >= 4` и при
  `Diagnostics=0` полный проход `GUObjectArray` останавливается; worker только
  раз в ~500 мс проверяет валидность bindings `live_snap`
  (`manager`/`controller`/`pawn`/`engine`). При их изменении пишется
  `PDA_CONTEXT_LOST`, скан перезапускается и находит новый мир/контроллер.
  Это возвращает lightweight-idle-поведение, аналогичное `IDLE_LIGHTWEIGHT`
  1.1, и исключает непрерывные `ReadProcessMemory` в idle/`SH_CONFLICT`.
  При `Diagnostics=1` сохраняется медленный мониторинговый скан (шаг 1024
  объекта + пауза 20 мс) для `PDA_DIAG_VIEW`/`PDA_DIAG_OPENVIEWS`.
- **Устойчивость скана к росту реестра (PDAR-026):**
  `pda_scan_registry_compatible(start_num, start_chunks, cur_num, cur_chunks)`
  допускает append-only рост `num` при неизменном указателе chunks (новые
  объекты попадут в следующий проход); уменьшение `num` или смена chunks
  по-прежнему сбрасывают проход и сбрасывают `live_valid`/`stable_passes`
  (fail-closed). Это устраняет голодание скана на ~100-модовом профиле, когда
  любое добавление объекта во время длинного прохода обнуляло прогресс.
- **Темп worker:** `pda_worker_sleep_ms` — 5 мс при активной подготовке
  контекста, 25 мс при неудачном старте скана, 20 мс для медленного
  диагностического монитора, 20 мс в активных состояниях shadow без скана,
  50 мс в idle/`SH_CONFLICT`.
- **Пропуск auto-shadow при реальном КПК (PDAR-023, паритет 1.1):**
  в `SH_IDLE` auto-режим проверяет наличие существующего `W_PDABookView_C`
  (по скану/`OpenViews`) и при наличии потребляет контроллер с
  `AUTO_SKIP existing_pda controller=<index>:<serial>` без prewarm/shadow.
  В `SH_PREWARM`/`SH_WAIT_START` и в `job_start` при `PDA_PLAN_REAL_PDA_OPEN`
  auto-попытка завершается `PDA_SHADOW_SKIP real_open` без записи в
  `OpenViews` (job возвращает 3). Ручные команды `PDAShadowTest*` сохраняют
  прежний контракт ожидания/таймаута и этот skip не используют.
- **Диагностика производительности (`Diagnostics=1`):** дополнительные строки
  `PDA_PERF event=context_stable|prewarm|shadow_start|shadow_end ...` с
  `ms`/`since_ready_ms`/`t_s` (без адресов). При `Diagnostics=0` не пишутся.
  `PDA_PERF` помогает измерить время стабилизации контекста, prewarm и
  теневого окна в реальной игре.
- **Важно:** `Diagnostics=0` — режим по умолчанию; `PDA_DIAG`/`PDA_DIAG_VIEW`/
  `PDA_PERF` пишутся только при `Diagnostics=1`. `PDA_CONTEXT_LOST`,
  `AUTO_SKIP existing_pda`, `PDA_SHADOW_SKIP real_open` пишутся всегда.

## Команды консоли, AutoShadow=0, Diagnostics

- Экспорты ядра `PDA_LuaShadowTest3`, `PDA_LuaShadowTest5`,
  `PDA_LuaShadowAbort` имеют сигнатуру Lua C-функции, но не вызывают Lua API и
  возвращают 0 значений; они только атомарно передают код команды
  (`cmd_slot`) рабочему потоку. Тонкий `main.lua` (UE4SS-редакция) загружает их
  через `package.loadlib("...\\PDANativeCore.dll", symbol)` и регистрирует
  имена `PDAShadowTest`, `PDAShadowTest5`, `PDAShadowAbort`. В ASI-редакции
  API консольных команд UE4SS отсутствует (паритет с 1.1, где команды были
  только в Lua-модуле UE4SS).
- `PDAShadowTest`/`PDAShadowTest5`: команда принимается только при
  `PDA_SH_IDLE`, валидном конфиге, стабильном контексте, готовом reflection и
  неиспользованной попытке контроллера; в лог пишется
  `SHADOW_QUEUED seconds=3|5; close console and DO NOT open any UI until test ends`.
  Попытка контроллера считается использованной в момент постановки в очередь
  (одна попытка на контроллер, как и для `AutoShadow=1`). Команда работает и
  при `AutoShadow=0`: ядро по явному запросу выполняет prewarm и показывает
  окно 3/5 с; автоматическое окно без команды не запускается. Отказы:
  `SHADOW_REFUSE busy|conflict_disabled|config_invalid|not_ready|reflection_unavailable|controller_used|bad_seconds`.
- `PDAShadowAbort`: в `SH_IDLE` — `SHADOW_ABORT_IDLE`; в `SH_PREWARM`/
  `SH_WAIT_START` — `SHADOW_ABORTED stage=prewindow reason=manual_abort` без
  записи в `OpenViews`; в `SH_ACTIVE` — `SHADOW_ABORT_REQUESTED`, затем
  восстановление на game-thread (`SHADOW_RESTORED reason=manual_abort`,
  `PDA_SHADOW_ABORTED`); в `SH_CONFLICT` — `SHADOW_REFUSE conflict_disabled`.
  После отмены попытка контроллера остаётся израсходованной до нового
  контроллера/перезагрузки.
- `Diagnostics=1`: рабочий поток раз в 5 с пишет
  `PDA_DIAG state=... scan=... live=... stable=... consumed=... refl=... auto=... seconds=... diagnostics=1`
  (без адресов памяти); при `Diagnostics=0` строк `PDA_DIAG` нет. Дополнительно
  при `Diagnostics=1` отслеживаются живые объекты `W_PDABookView_C` и состав
  `UIManagerEx.OpenViews` без хранения UObject-ссылок (только `index:serial`):
  события `PDA_DIAG_VIEW event=NEW|OPEN|CLOSE|GONE id=<index>:<serial>
  t_s=<сек>`, и при каждом изменении состава
  `PDA_DIAG_OPENVIEWS count=... cap=... ids=<index:serial|...> t_s=<сек>`
  (включая HUD/КПК). Это позволяет проверить, пересоздаёт ли игра экземпляр
  КПК при повторных открытиях и после длительного времени; логика теневого
  окна и проверки безопасности не меняется.
- Строки контекста/цели/возвращённого вида (`PDA_CONTEXT_STABLE`,
  `CALL_RETURN`, `PDA_PREWARM_OK`, `SHADOW_OPEN_MEMBER`, `AUTO_QUEUED`) пишут
  `index:serial`, а не абсолютные адреса памяти; `base=` не логируется.
- Дедлайн активного окна: при постоянном отказе планировщика/abort (≥3 попыток
  и ≥15 с) состояние переходит в терминальный
  `SHADOW_CONFLICT_SCHEDULE_TIMEOUT_EXIT_GAME`/`PDA_CONFLICT_DISABLED`.
- При таймауте задачи в полёте (`job_state==2` или гонка с враппером)
  планировщик не очищает `job_*`/`tick_original_fn` и уходит в quarantine
  (`PDA_TICK_TIMEOUT_INFLIGHT`), исключая параллельное переиспользование
  глобальных слотов; защита страницы проверяется после восстановления.
- Путь конфига проверяется на вместимость с NUL до копирования
  (`PDA_CONFIG_PATH_REJECT` при переполнении).
- Логирование атомарно по строкам: фрагменты собираются в слоте потока под
  `log_slot_lock`; idle-слоты (`len==0`) переиспользуются другими потоками со
  сбросом `tid`/`len`, mid-line слоты не крадутся; завершённая строка пишется
  одним `WriteFile` под `log_lock`. Фрагменты worker/game/loader-потоков не
  могут перемешиваться между строками; буфер ограничен, переполнение не даёт
  частичной записи строки под локом.
- `ue4ss_main.lua` загружает ядро только из абсолютного пути канонической
  раскладки `...\ue4ss\Mods\<mod>\Scripts\main.lua` →
  `Win64\PDANativeCore.dll`; если UE4SS передаёт логический путь, путь
  выводится из `package.searchpath("PDABootstrap", package.cpath)` и
  принимается только каноническая absolute-раскладка
  `...\ue4ss\Mods\<mod>\Scripts\PDABootstrap.dll`. Неканонические пути,
  drive-relative формы и любые компоненты `.`/`..` (включая `<mod>`)
  отклоняются без загрузки; абсолютный некорректный `debug.getinfo().source`
  не откатывается к bootstrap; к голому имени DLL мост не откатывается.
  Junction/symlink и trailing dot/space остаются вне лексической проверки
  при доверенной локальной раскладке.
- Все ответы команд и диагностика пишутся в `PDAReady.log` (не в игровую
  консоль); факт регистрации/ошибки моста видны в `UE4SS.log` как
  `[PDA] Native console command bridged: ...`.
- `SHADOW_REFUSE not_ready`/`reflection_unavailable` означают, что контекст или
  reflection ещё не стабилизированы (например, сразу после загрузки карты или в
  скрытом рабочем столе); команду можно повторить, пока попытка контроллера не
  израсходована. После принятой команды повторный запуск на том же контроллере
  отклоняется с `controller_used`.
- Планировщик game-thread при поиске слота `GameEngine::Tick` в vtable не
  прерывает скан на слотах с временно неисполняемыми указателями, делает до 5
  попыток поиска и до 30 с повторяет `PREWARM` при `PDA_TICK_SLOT_REJECT`
  (`PDA_PREWARM_DEFER schedule_reject`), не переходя к ложному отказу; при
  фактическом отказе вызова `fn(manager,10)` — `PDA_PREWARM_REJECT`.

## Сборка и проверки

**Vortex-упаковка:** для установки через Vortex оба runtime-ZIP должны
содержать пустой combo-маркер с уникальным именем мода
`Stalker2/Binaries/Win64/PDAReadyComboMarker.pak` и явные directory entries:
тогда установщик Vortex выбирает `stalker2heartofchornobyl-ue4sscombo`
(targetPath = корень игры) и сохраняет все файлы `Stalker2/...`. Уникальное
имя (не общий `VortexComboMarker.pak`) исключает безобидный конфликт с другими
combo-модами (например, ESR-ZoneRanking-Bridge). Без `.pak`-маркера Vortex
выбирает `stalker2heartofchornobyl-scripts`, копирует только `Scripts` и
теряет `PDANativeCore.dll` (PDAR-021). Упаковка выполняется
`python tools/package_native_vortex.py --asi-stage ... --ue4ss-stage ... --out-dir ...`
(маркер 0 байт, игрой не используется; runtime-файлы/хэши не меняются).

```bash
bash source/native/tests/run_host_tests.sh   # 108 host-проверок
bash source/native/build.sh            # выход: dist/native/{win64,stage-asi,stage-ue4ss}
python3 tools/verify_native_build.py dist/native
```

`build.sh` требует `clang`, `lld-link` (LLVM) и собирает PE32+ x64 без CRT
(`/nodefaultlib`) со stack protector (`-fstack-protector-strong`). Для
freestanding-сборки `win_support.s` предоставляет `__security_cookie` и
`__security_check_cookie` (Win64 fastcall, fail-fast `int 0x29` при
несовпадении), а `pda_security.c` при `DLL_PROCESS_ATTACH` инициализирует
отдельную случайную cookie каждого модуля до выполнения защищённых функций
(`DllMain` помечен `no_stack_protector`; файл инициализации собирается с
`-fno-stack-protector`). `build.sh` проверяет по ассемблеру
`pda_core.c`, `pda_asi_loader.c`, `pda_ue4ss_loader.c`, что clang вставил
обращения к `__security_cookie` и `__security_check_cookie`, и что
`pda_security.c` не инструментирован. GitHub Actions в `ci.yml` закреплены
по полным commit SHA, версии apt-пакетов — точные. `verify_native_build.py`
проверяет PE, экспорты `PDA_StartWithEdition`/`PDA_Status`/`PDA_Start` и
Lua-мост `PDA_LuaShadowTest3/5`/`PDA_LuaShadowAbort`, импорт
`PDANativeCore.dll` в ASI, `luaopen_PDABootstrap` в bootstrap, отсутствие
хеш-гейта/BCrypt, версионный маркер `1.2 Alpha 3`, маркеры команд/диагностики/
безопасности (включая `PDA_PERF event=`, `PDA_CONTEXT_LOST`,
`PDA_SHADOW_SKIP real_open`, `AUTO_SKIP existing_pda`), совпадение ядра в двух
редакциях, точные layout стадий с корнем `Stalker2/`, а также наличие
guard-рутины `__security_check_cookie` и прямых `call` к ней в `.text` всех
трёх финальных PE (core/ASI/bootstrap).
Остаточные усиления (CSPRNG-энтропия cookie, ручная MSVC-сборка, per-TU
проверка `pda_policy.c`, стресс-тест конкурентного лога) — по решению
владельца 2026-12-24 ограниченный waiver для внутреннего Alpha 1.2; для
стабильного релиза требуется отдельное решение/исправление.

## Статус

- **Текущий статус (2026-12-25, итерация 25, dev 1.2 Alpha 3):**
  исправлены P3 D04 Alpha 2: **PDAR-027** (auto-skip в `SH_IDLE` только по
  реальному `OpenViews`, поле `scan.pda_any_seen` удалено), **PDAR-028**
  (раздельные per-thread кэши `OpenViews` worker/game, общие `sh.ov_*`
  удалены), **PDAR-029** (пустой combo-маркер в обеих CI-стадиях + приём
  пустого маркера упаковщиком); версия маркера `1.2 Alpha 3`, dev-коммит
  `643ab12b4a162cb4b02a0197a86400f172246dbe`. CI push `51683141653` success
  (108 host, 71 Lua, native verify PASS); dispatch `51683248984` success
  (Alpha3 stage ZIP 34 080 Б `ca6ad6ea…` и 36 297 Б `ebcda2c1…`, после
  извлечения `Stalker2/` + пустой `PDAReadyComboMarker.pak` 0 Б; core
  63 488 Б `57eb350171457a92a931c8214559f173c06c7b50f4db3416e7ce01e760bec1ab`).
  **PDAR-027/028/029 — FIXED-SOURCE+HOST-PASS/CI, не CLOSED** до независимой
  D04-дельта-ревизии/принятия и целевых игровых сценариев; новый prerelease
  не публиковался. Последний публичный тестовый кандидат — Alpha 2 test1
  `cc53fc7` (см. ниже). D04-дельта-ревизия Alpha 3 (`cc53fc7..643ab12`,
  Qwen4 Max) — **PASS WITH CONDITIONS**, новых P0/P1/P2 нет, PDAR-027/028/029
  подтверждены; N-01/N-02 → PDAR-031/032 исправлены (`64b5c01`: верификатор
  принимает опциональный пустой combo-маркер, CI добавляет маркер до verify;
  CI push 51684649073 success, dispatch 51684704207 success), addendum
  подтвердил FIXED и выявил процессную P3 N-03 (незакоммиченные статусы) →
  PDAR-033, исправлен коммитом/пушем `82a2027`; runtime-SHA остаётся `643ab12`,
  отчёты в `quality/results/2026-12-25-D04-ai-security-review-alpha3-643ab12*.md`.
  **Владелец принял D04 Alpha 3 + addendum 2026-12-25** для внутреннего
  тестирования с условиями (раскрытое ограничение независимости принято);
  **PDAR-031/033 CLOSED**, PDAR-027/028/029/032 остаются не CLOSED до
  критериев/игровых проверок. **Опубликован тестовый prerelease
  `v1.2-alpha3-test1-643ab12`** (test candidate, not final release; release id
  `497177399`, annotated tag → `0933721`, CI push `51761658761` success; ASI/
  UE4SS ZIP 33 388/36 226 Б, Source 567 839 Б, SHA256SUMS, notices; все 5
  публичных URL проверены без авторизации, локальные/D-копии 12 файлов +
  `.url`; старые релизы не изменялись). **G-205b PASS** hidden-цикла Alpha 3 (`643ab12`, UE4SS, GOG ~100 модов, D1):
  `cycle_done` 208,6 с, context stable 64 469 мс, prewarm 390 мс, shadow
  3 с `closed` (3734 мс), tick reject/conflict/timeout=0, 0 ошибок
  Lua/AOB/ACCESS/Crash; FMTX/FJ строили страницы в теневом окне; runtime/сейвы
  восстановлены. G-205a — hidden HUD not ready (`SHADOW_TIMEOUT`, PARTIAL, не
  product FAIL). Дополнительно **G-206a PASS ASI** (`cycle_done` 109,6 с,
  prewarm 172 мс, shadow closed 3047 мс, 1 tick reject пережит, 0 ошибок) и
  **G-206b PASS UE4SS D0+20 с idle** (`cycle_done_idle` 113,5 с, D0,
  `PDA_DIAG`=0/`PDA_PERF`=0, `PDA_CONTEXT_LOST`=0, 0 ошибок); runtime/сейвы
  восстановлены. **Итерация 28 (runtime `643ab12` не менялся):** видимые
  A/B/КПК 1.1 / Alpha 2 / Alpha 3 UE4SS+ASI PASS (Alpha 3 0/1 tick reject,
  shadow 3110/3000 мс; Alpha 2 14 reject/4359 мс; baseline 1.1 с wake PASS,
  без wake — crash UE4SS на стартовом экране, наблюдение PDAR-001); G-208f
  PASS `PDA_SHADOW_SKIP real_open` prewindow; G-209b/c PASS D0+смена
  мира/контроллера (UE4SS+ASI, `PDA_CONTEXT_LOST`, новый контроллер в том же
  manager, prewarm=2/shadow_done=2); G-210a Steam 2.1.5 ASI visible PASS;
  G-211a–p матрица 16/16 PASS; G-212a 2ч+ soak PASS (7260,6 с, from_ready
  7230,5 с, `PDA_SHADOW_DONE`=1, tick reject/conflict/timeout=0, 1438
  `PDA_DIAG`, CSV 1363: private 13,4→13,8 ГБ плато, WS 19,0→12,0 ГБ,
  окружение восстановлено). PDAR-022/023/027 — GAME-PASS целевых сценариев,
  не CLOSED (Issue/решение владельца); PDAR-030, PDAR-024/025, PDAR-001
  остаются OPEN; PDAR-028/029/032 не CLOSED; stable/Nexus не одобрены.
  Ранее в Alpha 2:
  исправлены в исходниках **PDAR-022** (остановка полного скана в
  idle/conflict), **PDAR-023** (auto-skip после реального открытия КПК,
  паритет 1.1) и **PDAR-026** (скан допускает append-only рост
  `GUObjectArray`); runtime переведён на маркер `1.2 Alpha 2`, host-проверок
  108. **GOG hidden Alpha 2** на `cc53fc7` (~100-модовый профиль):
  **G-202o PASS `cycle_done`** (93,9 с; context stable 65,1 с, prewarm 110 мс,
  shadow 3094 мс, 0 ошибок/конфликтов/timeout, окружение/test3 восстановлены);
  **G-202p PASS `skip_done`** (реальный КПК открыт после HUD до prewarm →
  `AUTO_SKIP existing_pda`, prewarm/shadow не запускались, 0 ошибок);
  **G-202q PASS `cycle_done_idle`** (`Diagnostics=0`, полный цикл + 20 с idle
  после `PDA_SHADOW_DONE`: `PDA_CONTEXT_LOST`/ошибок/timeout нет; оговорка:
  D0-лог не содержит `scan=0`, отдельный CPU worker не измерялся);
  **G-202r PASS (ASI)** (`PDA_ADAPTER=ASI`, 104,4 с; context stable 74,7 с,
  prewarm 235 мс, shadow 3000 мс, 0 tick reject/ошибок/конфликтов/timeout,
  окружение/test3 восстановлены).
  **D04-дельта-ревизия `3aca70d..cc53fc7` (OFF-034) — PASS WITH CONDITIONS**
  (Qwen4 Max, отдельный агент/вендор; Muse Ember 1.1 недоступна в регионе):
  новых P0/P1/P2 нет; P3 R-07/R-08/R-09 зарегистрированы как
  **PDAR-027/028/029** (OPEN; план/waiver до стабильного релиза). Условия:
  принятие отчёта владельцем, целевые сценарии (D0+смена мира,
  `PDA_SHADOW_SKIP real_open` в prewindow, respawn/смена контроллера),
  внешние ворота (Steam/матрица/soak/производительность) не заменены.
  **PDAR-022/023/026** — FIXED-SOURCE + HOST-PASS/CI + GAME-PASS
  соответствующих сценариев/ветки, не CLOSED до принятия/условий; **PDAR-024**
  (сторонние вкладки FMTX/FJStart/ZoneRanking) OPEN/BLOCKED; **PDAR-025**
  (наблюдение снижения FPS, причина не подтверждена) OPEN; **PDAR-021**
  (упаковка Vortex) **CLOSED** 2026-12-24 по решению владельца/логам test3
  (Issue #4 закрыт) — восстановлены 2 балла B7; D04-отчёт принят владельцем
  для внутреннего тестирования с условиями; PDAR-024/025 и P3 PDAR-027..029 —
  условия до стабильного релиза. **Тестовый prerelease Alpha 2 test1
  опубликован:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha2-test1-cc53fc7
  (tag→`bb1022c`, release id `496349027`, prerelease, not final release):
  ASI ZIP 33 409 Б `099e8f33…`, UE4SS ZIP 36 247 Б `616f75ba…`, Source ZIP
  506 270 Б `5f0a3a08…`, SHA256SUMS 399 Б `e559f538…`, notices 1 687 Б
  `eb552c81…`; все 5 публичных URL проверены (HTTP 200/размер/SHA256),
  локальные/D-копии в `PDA-Ready-1.2-Alpha2-test1-cc53fc7`; старые
  test1/test2/test3 сохранены. Steam Alpha 2, respawn/смена мира D0 и
  `PDA_SHADOW_SKIP real_open` prewindow не выполнялись; стабильный
  релиз/Nexus не одобрены. Прогресс 81/100 (81%), B7 3/5, стадия 3/7
  (2/7 завершены).
- **Предыдущий статус (2026-12-24, итерация 20, dev-SHA `3aca70d`):**
  `PDAR-018/019/020` **CLOSED** (финальная дельта-ревизия Muse Ember 1.1
  `173ef9f..3aca70d` PASS WITH CONDITIONS принята владельцем; остаточные
  усиления — ограниченный waiver владельца); `PDAR-011/015/016` CLOSED
  ранее. `PDAR-001` **CLOSED** по решению/waiver владельца (успешный
  15-минутный Steam 2.1.5 visible цикл UE4SS на `3aca70d` с ~100-модовым
  профилем владельца, G-202k; исходный GOG 101-профиль ESR-076 и негативный
  REPRO 1.1 не воспроизводились — остаточный риск). GOG hidden G-108a/b
  PASS, G-108c owner-approved early-stop soak PASS (4496,1 с от ready;
  полные 7200 с не выдержаны). Полная 16-матрица/производительность/Steam
  ASI на `3aca70d` отдельно не измерялись (owner waiver). Первый тестовый
  prerelease `v1.2-alpha1-test-3aca70d` и test2 заменены исправленным
  `v1.2-alpha1-test3-3aca70d` (test candidate, not final release):
  https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha1-test3-3aca70d
  — в runtime ZIP добавлен пустой уникальный combo-маркер
  `Stalker2/Binaries/Win64/PDAReadyComboMarker.pak` для combo-установщика
  Vortex без конфликта с ESR-ZoneRanking-Bridge; PDAR-021 (test1 ZIP
  устанавливался как scripts и терял `PDANativeCore.dll`; в test2 общий
  `VortexComboMarker.pak` давал конфликт) исправлен в упаковке, требуется
  подтверждение владельцем в GOG. Прогресс **79/100 (79%)**, стадия 3/7
  (завершены 2/7), B7 1/5 (2 балла B7 за упаковку/prerelease приостановлены
  до подтверждения исправленной установки); стабильный релиз/Nexus не
  выпускались; ожидается повторная GOG-проверка владельца 10–15 минут и
  вердикт. Доказательства — `quality/`.
- **Сделано:** исходники, сборка в CI (clang/lld), 89 host-проверок,
  65 Lua-проверок (включая отказ на неканонических/traversal-путях
  bootstrap), верификация артефактов, обе редакции (ASI/UE4SS) с общим ядром;
  нативная предзагрузка `W_PDABookView_C` и полный теневой цикл `AutoShadow=1`
  на GOG 2.1.0 hidden-desktop (CI-артефакт `e650438`): UE4SS 3 с и 5 с,
  ASI 3 с — `PDA_PREWARM_OK`, `SHADOW_BEGIN_3000MS/5000MS`,
  `PDA_SHADOW_ACTIVE`, `SHADOW_RESTORED reason=closed`, `PDA_SHADOW_DONE`,
  окружение восстановлено.
- **D04-остаток P3 (`PDAR-011`/`PDAR-015`/`PDAR-016`) — FIXED-SOURCE + CI +
  GOG hidden GAME-PASS сценария на `173ef9f`:** коммиты `994e4a5` (атомарная
  построчная запись лога; канонический Lua fallback без traversal и с
  отрицательными Lua-тестами; CI run 51540573270), `a9b7de7` (stack protector
  и self-contained canary; CI run 51541002104), `173ef9f` (случайная cookie
  на модуль при `DLL_PROCESS_ATTACH`; CI push 51541357061 и dispatch
  51541657978 success). На новом dev-SHA выполнены GOG 2.1.0 hidden-desktop
  циклы `AutoShadow=1, ShadowSeconds=3, Diagnostics=1` на полном локальном
  13-модовом профиле: G-107a UE4SS PASS (124,5 с, 3 строки моста, лог 62
  строки все CRLF, 0 ошибок) и G-107b ASI PASS (130,8 с, `PDA_ADAPTER=ASI`,
  лог 64 строки все CRLF, 0 ошибок), окружение/сохранения восстановлены;
  неудачная harness-попытка G-107a-fail (`PostKey System.Object[]`, не
  продукт) сохранена. Это **новый dev-SHA**, а не артефакт `2bf5cd2`;
  независимая D04-дельта-ревизия и Steam/soak нового SHA не выполнены,
  пункты **не CLOSED** и в релиз не выпущены. Независимая дельта-ревизия
  **Muse Ember 1.1** (read-only, 2026-12-24) — **PASS WITH CONDITIONS**,
  новых P0/P1/P2 нет; остаточные P3-наблюдения R-04/R-05/R-06 оформлены
  как PDAR-018/019/020 (исправить или подтвердить waiver до стабильного
  релиза); закрытие PDAR-011/015/016 — после принятия отчёта владельцем;
  Steam/soak/полная матрица нового SHA и PDAR-001 остаются внешними
  воротами. Отчёт: `quality/results/2026-12-24-D04-ai-security-review-173ef9f-delta.md`.
  Владелец 2026-12-24 принял отчёт по `173ef9f` — `PDAR-011/015/016`
  **CLOSED**. Финальная дельта `173ef9f..3aca70d` (слоты лога, строгий
  Lua-путь +6 тестов, SSP-верификация трёх PE 33/1/2) — **PASS WITH
  CONDITIONS** Muse Ember 1.1, новых P0/P1/P2 нет; отчёт принят
  владельцем 2026-12-24 — `PDAR-018/019/020` **CLOSED** (остаточные
  усиления CSPRNG/MSVC, per-TU, junction/symlink, стресс-тест лога —
  ограниченный waiver владельца). GOG hidden G-108a/G-108b (UE4SS/ASI) на
  `3aca70d` — PASS; GOG hidden soak G-108c (`3aca70d`, UE4SS) —
  owner-approved early stop после 4496,1 с от ready без тенденций
  утечки/деградации (полные 7200 с не выдержаны). Steam 2.1.5 visible
  15-мин цикл UE4SS G-202k (`3aca70d`, ~100-модовый профиль владельца,
  ручной ввод владельца) — **PASS**; `PDAR-001` **CLOSED** по
  решению/waiver владельца (исходный GOG 101-профиль ESR-076 и негативный
  REPRO 1.1 не воспроизводились — остаточный риск). Полная 16-матрица/
  производительность/Steam ASI на `3aca70d` — owner waiver (не
  измерялись); релиз не одобрен. Отчёты:
  `quality/results/2026-12-24-D04-ai-security-review-3aca70d-delta.md`,
  `quality/results/2026-12-24-iteration-17-gog-soak-3aca70d-early-stop.md`,
  `quality/results/2026-12-24-iteration-19-steam-visible-success-and-owner-waiver.md`.
- **Проверено в CI (`17a37bf`/`de3b6ba`):** 73 host-проверки, 56 Lua-проверок,
  `verify_native_build.py` PASS (6 экспортов ядра, маркеры команд/диагностики/
  планировщика), CI 51166987695/51167222477 и 51172263600/51172492123 success.
  После исправлений D04 (PDAR-003…012) — 89 host-проверок, 61 Lua-проверок,
  новые маркеры безопасности/диагностики; точный SHA/CI фиксируются в
  `quality/`.
- **Проверено в игре (GOG 2.1.0 hidden-desktop, UE4SS 3.0.1 Beta #0):**
  `17a37bf` (G-104a–c) — `PDAShadowTest` 3 с при `AutoShadow=0`, `PDAShadowTest5`
  + `PDAShadowAbort` (восстановление `manual_abort`), `AutoShadow=1` +
  `Diagnostics=1`; `de3b6ba` (G-104d/e) — `AutoShadow=1` 3 с + `Diagnostics=1`
  + повторные команды `controller_used`/`SHADOW_ABORT_IDLE`, ручной 5 с + abort;
  `PDA_DIAG` 21–35 строк, 0 ошибок Lua/AOB, окружение восстановлено. Ошибка
  `PDA_TICK_SLOT_REJECT` на `17a37bf` (PDAR-002) исправлена `de3b6ba` и
  проверена G-104d/e; Issue #2 закрыт.
- **Историческое примечание (итерация 4, устарело; актуальный статус —
  выше):** Steam 2.1.5 (hidden-desktop/UE4SS заблокирован на ранней
  инициализации; нужен видимый прогон/решение владельца), завершённая
  PDAR-001-регрессия (собственный негативный контроль 540 с внешний REPRO не
  воспроизвёл; позитивный 540 с прошёл без ошибок, но это не 2ч+ soak),
  2ч+ soak и метрики производительности, полная матрица конфигов
  (ASI/UE4SS, 3/5 с, Diagnostics=0/1). Видимый DeskDive-прогон был остановлен
  `physical_takeover` (не PASS).
- **Наблюдения hidden-desktop:** без пользовательского ввода HUD/OpenViews в
  скрытом рабочем столе не регистрируется; ядро fail-closed ждёт готовности HUD
  (120 с) и завершает попытку по таймауту без записи в память. В игровом
  harness ввод имитируется (клавиши `P,P,Esc,Esc` до старта окна), как в
  прежних soak-прогонах. При внешнем изменении `OpenViews` во время окна
  (открытие реального КПК) ядро фиксирует `SHADOW_CONFLICT_*` и отключает
  дальнейшие записи.
- **Актуальный статус (2026-12-24):** `PDAR-018/019/020` и `PDAR-001`
  CLOSED решением/waiver владельца; GOG hidden G-108a/b PASS, G-108c
  owner-approved early stop PASS, Steam G-202k PASS; остаются B7 (релизная
  упаковка/документация RU/EN, prerelease/публичные URL, финальные ворота,
  явное одобрение владельца) и owner waiver по полной 16-матрице/
  производительности/Steam ASI; прогресс 79/100, публичный релиз не одобрен.
- **Ограничения Alpha 1:** ручной ASI-запуск требует установленного Ultimate
  ASI Loader x64; консольные команды доступны только в UE4SS-редакции через
  тонкий Lua-мост. До завершения проверок артефакты 1.2 Alpha 1 — внутренние
  dev-артефакты CI, не публичный релиз.
