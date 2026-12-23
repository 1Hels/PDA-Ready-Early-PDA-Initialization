# Архитектура мода PDA Ready — Early PDA Initialization

Документ описывает фактическую архитектуру версии 1.1 (RC1) по исходному коду
`main.lua`, строковой таблице `PDAWarm.dll` и экспортам PE. Нативная исходная
реализация отсутствует (см. `source/README.md`), поэтому детали внутренней
логики DLL отмечены как наблюдаемые/предполагаемые.

## Компоненты

| Компонент | Путь | Назначение |
|---|---|---|
| Lua-мод UE4SS | `Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/main.lua` | жизненный цикл, обнаружение контекста, прогрев, теневой запуск, команды консоли, логирование |
| Нативная библиотека | `.../Scripts/PDAWarm.dll` | верификация профиля EXE, безопасная работа с памятью/объектами игры, конечный автомат теневого открытия КПК |
| Конфигурация | `.../Scripts/ShadowConfig.txt` | `AutoShadow`, `ShadowSeconds`, `Diagnostics` (только данные, не код) |
| Флаг включения | `.../PDALifecycleProbe/enabled.txt` | пустой файл-маркер включения мода для UE4SS |

## Загрузка и инициализация Lua (`main.lua`, 626 строк)

1. **Конфиг** (`readShadowConfig`): ищет `ShadowConfig.txt` рядом с `main.lua`
   (через `debug.getinfo`) или по путям `Mods/PDALifecycleProbe/Scripts/...`.
   Читает не более 4096 байт + проверяет отсутствие «лишнего» байта; строки
   `#...` — комментарии; допустимы только пары:
   - `AutoShadow=0|1`
   - `ShadowSeconds=3|5`
   - `Diagnostics=0|1`
   Любая иная строка/ключ/значение → `SHADOW_CONFIG_INVALID`, `AutoShadow`
   принудительно выключается. Лог: `SHADOW_CONFIG auto=... seconds=...
   diagnostics=...`.
2. **Нативная библиотека** (`loadWarm`): через `package.loadlib` загружает:
   - обязательные: `Verify`, `ProfileStatus`, `Arm`, `Begin`, `Commit`;
   - `Digit0`…`Digit9`, `DigitA`…`DigitF` (16 функций);
   - опциональные: `ShadowStart3`, `ShadowStart5`, `ShadowStartAuto3`,
     `ShadowStartAuto5`, `ShadowPoll`, `ShadowAbort`, `ShadowStatus`,
     `ShadowFallback`.
   Затем вызывает `Verify()` и `ProfileStatus("supported","unsupported")`.
   Если профиль не `supported` или загрузка/проверка не удалась — мод
   завершается с `DISABLED no verified native profile` /
   `PROFILE_UNSUPPORTED` / `PREWARM_NATIVE_UNAVAILABLE`.
3. **Хуки и циклы** (только при успешной загрузке нативного модуля):
   - `NotifyOnNewObject("/Script/Stalker2.PDAView", cb)` — уведомление о новых
     объектах PDAView; при `warming` запоминает строковый ID вида
     `W_PDABookView_C`; при `Diagnostics` запускает серию из 24 сэмплов.
   - `RegisterLoadMapPreHook` / `RegisterLoadMapPostHook` — сброс состояния,
     `travel=true/false`, `mapEpoch`, запуск ускоренной подготовки
     (`FAST_PREPARE_MS=100`, бюджет `FAST_PREPARE_TICKS=600`) после `POST`,
     если до этого был `PRE`.
   - `LoopAsync(1000, ...)` — основной тик `queue()` (снимок состояния).
   - `LoopAsync(25, ...)` — `burstQueue()` (диагностический burst) и
     `shadowBackup()` (резервный опрос).
   - `LoopAsync(20, ...)` — `shadowQueue(true)` (быстрый опрос активного
     теневого запуска).
   - `LoopAsync(100, ...)` — `fastPrepareTick()` в окне ускоренной подготовки.
   - `ExecuteInGameThread` — переносит снимки/опросы в игровой поток.

## Безопасные проверки объектов

- `valid(o)` — `o:IsValid()` под `pcall`; `live(o)` — дополнительно запрещает
  `Default__`, CDO/архетипы/уничтожаемые флаги (`HasAnyFlags(0x18030)`).
- `isPda(o)` — `live(o)` и класс, оканчивающийся на `W_PDABookView_C`.
- `arr(o,k)` — чтение массива свойств с ограничением длины (`0..64`) и
  проверкой валидности элементов.
- `children(o)` — обход до 128 дочерних виджетов.
- `find(name)` — `FindAllOf` под `pcall`, результат — таблица не более 128
  элементов.
- **Принцип:** между тиками не сохраняются ссылки на UObject; хранятся только
  строковые ключи/ID (`id(o) = "0x... fullname"`), адреса и счётчики.
  Команды и колбэки проверяют актуальность токенов (`shadowJob`, `shadowRun`,
  `pending`, `warmRequested`).

## Жизненный цикл прогрева (`prewarmTick`)

- Контекст `prewarmContext`: ровно один живой `UIManagerEx`, ровно один
  `PlayerController` с живым `Pawn`; классы
  `BP_Stalker2PlayerContoller_C` и `BP_Stalker2Character_C`; извлекаются
  адреса `[manager, managerClass, controller, pawn]`; проверяется отсутствие
  открытого КПК (`OpenViews`).
- Условия готовности: `mapHooksOK`, `mapReady`, не `travel`, `discoveryOK`,
  `viewCount==0`, `not ctx.pdaOpen`; стабильность контекста:
  `STABLE_SAMPLES=12` (для `Arm` достаточно 5).
- `consumed[controllerKey]` — не более 64 контроллеров; попытка расходуется
  при постановке в очередь, включая неудачные.
- Поиск класса `W_PDABookView_C` через `StaticFindObject`, при отсутствии —
  `LoadAsset` по путям `/Game/GameLite/FPS_Game/UIRemaster/PDA/W_PDABookView.W_PDABookView[.C]`.
- Вызов нативного прогрева: `Begin()`, затем для каждого из 4 адресов —
  16 символов `%016X` передаются в `Digit0..DigitF`, затем `Commit()`.
- После прогрева Lua фиксирует `shadowWarmView` по событию `NotifyOnNewObject`
  (во время `warming`) и ожидает появления/закрытия реального КПК.

## Теневой запуск (`shadowTick` / `shadowQueue` / `shadowWatchdog`)

- Кандидат: единственный живой `W_PDABookView_C`, владелец — текущий
  `PlayerController`, живы `Switcher` и `NavigationPanel.SlotContainer`,
  контекст/epoch совпадают с прогревом, КПК ещё ни разу не открывался реально
  (`shadowSeenRealOpen == false`), попытка не расходовалась (`shadowUsed`),
  `mapHooksOK`, `mapReady`, `not travel`, `discoveryOK`.
- Авто-режим (`AutoShadow=1`): `shadowPending` с `remaining=1` → на следующем
  тике `shadowUsed=true`, `shadowRun={...}` и вызов
  `ShadowStartAuto3`/`ShadowStartAuto5` (по `ShadowSeconds`).
- Ручные команды `PDAShadowTest` (3 с) / `PDAShadowTest5` (5 с): только при
  готовом кандидате, иначе `SHADOW_REFUSE_LUA`; ставят `remaining=3`.
- Опрос: `shadowQueue()` через `ExecuteInGameThread` вызывает `ShadowPoll()` и
  проверяет `ShadowStatus("conflict","active","waiting","idle")`; 20 мс —
  основной цикл, 25 мс — резервный (`shadowBackup`), 1000 мс — watchdog
  (`shadowWatchdog` → `ShadowFallback` при остановке опросов).
- Отмена/восстановление: `ShadowAbort` при смене карты (`LOADMAP_PRE`),
  смене контекста/epoch, ручном `PDAShadowAbort`, ошибке опроса; статус
  `idle`/`conflict` завершает мониторинг (`SHADOW_MONITOR_END`).
- Нативный модуль считает состояние конфликтом и, судя по строкам
  `SHADOW_CONFLICT_*_EXIT_GAME`, обязан завершить теневой сценарий и
  восстановить состояние; `SHADOW_ABORT_RESTORED`, `SHADOW_CLOSED_RESTORED`,
  `SHADOW_WATCHDOG_RESTORED` и т.п. — маркеры восстановления.

## Команды консоли

| Команда | Действие |
|---|---|
| `PDAShadowTest` | запросить 3-секундный теневой тест (нужен готовый кандидат) |
| `PDAShadowTest5` | запросить 5-секундный теневой тест |
| `PDAShadowAbort` | отменить ожидание/запуск; при активном запуске поставить `ShadowAbort` в игровой поток |

## Нативный модуль: наблюдаемый контракт (без исходников)

- **Экспорты (29):** `PDAWarmVerify`, `PDAWarmProfileStatus`,
  `PDAWarmArm`, `PDAWarmBegin`, `PDAWarmCommit`, `PDAWarmDigit0..9/A..F`,
  `PDAWarmShadowStartAuto3`, `PDAWarmShadowStartAuto5`, `PDAWarmShadowStart3`,
  `PDAWarmShadowStart5`, `PDAWarmShadowPoll`, `PDAWarmShadowAbort`,
  `PDAWarmShadowStatus`, `PDAWarmShadowFallback`.
- **Импорты:** `KERNEL32.dll`, `bcrypt.dll`, `USER32.dll` (в частности BCrypt
  для SHA256, USER32 для проверки фокуса/ввода/фонового режима).
- **Наблюдаемые строки:** `PROFILE_SELECTED_GOG`, `PROFILE_SELECTED_STEAM`,
  `PROFILE_OK_SHA256`, `PROFILE_REFUSED`, `THREAD_ARMED`, `CALL_BEGIN_ID_10`,
  `PDA_SHADOW 1.1RC1 `, `PDAWarm.dll`, блокировки
  `SHADOW_DEFER_HUD_NOT_READY` / `SHADOW_DEFER_INPUT_API` /
  `SHADOW_REFUSE_STATE_OR_THREAD`, режимы `SHADOW_MODE_BACKGROUND` /
  `SHADOW_MODE_FOREGROUND`, восстановления `SHADOW_*_RESTORED`, конфликты
  `SHADOW_CONFLICT_*_EXIT_GAME`.
- **Предполагаемая модель:** DLL проверяет SHA256 исполняемого файла игры
  (профиль GOG/Steam), получает адреса объектов через функции `Digit*` между
  `Begin`/`Commit`, работает с памятью/вызовами игры в своём потоке/по
  таймеру, открывает и закрывает `W_PDABookView` в фоне и восстанавливает
  исходное состояние.
- **Неизвестно (до восстановления исходников):** точные сигнатуры экспортов и
  соглашение вызовов, используемые смещения/сигнатуры, набор проверяемых
  SHA256 EXE, модель потоков и таймеров, алгоритм восстановления при
  конфликтах.

## Риски и гипотезы по PDAR-001

- **H1 (Lua/UE4SS):** высокая частота колбэков и `ExecuteInGameThread`
  (20/25/100/1000 мс) + `NotifyOnNewObject` + `FindAllOf` создают нагрузку на
  реестр Lua-ref UE4SS; в мультимодовом профиле (NoTutorialTab и др.) это
  приводит к `Ref was not function` и повреждению вызовов (`main.lua:27`,
  `main.lua:493`).
- **H2 (нативный модуль):** `PDAWarm.dll` 1.1 (в отличие от 1.0) изменяет
  объекты/массивы UI в фоновом режиме; взаимодействие с UE4SS-хуками или
  другими модами может приводить к `ACCESS_VIOLATION` в `UE4SS.dll`.
- **H3 (внешняя среда):** совокупность версии игры (GOG 2.1.0) и UE4SS 3.0.1
  Beta #0; без изолированного воспроизведения нельзя отделить вклад мода от
  багов UE4SS/других модов.
- Проверка гипотез — в `docs/NEXT_VERSION_PLAN.md` (изолированные прогоны с
  негативным контролем 1.1 и без мода).

## Версия 1.2 Alpha 1 (2026-12-22): единое нативное ядро и две редакции

По решению владельца архитектура изменена по образцу `ExpSystemRanks`:

- **Один общий core:** `PDANativeCore.dll` (исходники — `source/native/`).
  Логика жизненного цикла, discovery, конфиг, планировщик и теневой автомат
  находятся в ядре; Lua-логики и Lua-циклов нет.
- **Два тонких загрузчика:** `PDAReadyASI.asi` (Ultimate ASI Loader x64, вызов
  `PDA_StartWithEdition(1)`) и `PDABootstrap.dll` (`luaopen_PDABootstrap`,
  вызов `PDA_StartWithEdition(2)`) + `main.lua` только с
  `require("PDABootstrap")`. Смешанный/повторный адаптер отклоняется; ядро
  пиннится в памяти процесса.
- **Динамическое discovery без hash-гейта:** PE-паттерны разрешают
  `GameEngine::Tick`, `FName::ToString`, `ProcessEvent` (из проверенного хвоста
  вычисляется `GUObjectArray`), `GMalloc` и функцию PDA-вида; проверяются
  PE32+ x64, кодовые страницы, layout GUObjectArray, владение GMalloc.
  Runtime-проверки объектов/свойств (`OpenViews`, `Pawn`) идут через
  `GUObjectArray` + reflection, при несоответствии — fail-closed.
- **Game-thread задачи:** временная подмена слота vtable `Tick` на обёртку с
  вызовом оригинала и восстановлением; при ошибке восстановления — quarantine.
  Предусмотрены идентичности-binding (объект/класс/индекс/серия), одна попытка на
  контроллер, проверенная запись на game-thread (не аппаратный CAS) в
  `OpenViews` (слот 1, count 1→2) и обратное восстановление (count 2→1,
  слот 1), сверка всех чтений.
- **Границы проверенного:** discovery/layout/конфиг/загрузчики проверены
  hidden-desktop smoke в GOG 2.1.0 (обе редакции, `AutoShadow=0`) и статически на
  Steam 2.1.5; полный теневой сценарий `AutoShadow=1` в игре ещё не проверен,
  поэтому 1.2 Alpha 1 — внутренняя dev-стадия, не релиз.
