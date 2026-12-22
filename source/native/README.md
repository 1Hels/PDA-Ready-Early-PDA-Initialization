# PDA Native Core 1.2 Alpha 1 (clean-room unified core)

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
- `ue4ss_main.lua` — тонкий Lua-файл для UE4SS.
- `PDAShadowConfig.txt` — конфиг по умолчанию (`AutoShadow=1`,
  `ShadowSeconds=3`, `Diagnostics=0`).
- `*.def`, `win_support.s`, `build.sh` — кросс-сборка Clang/LLD под Windows x64
  (Ubuntu CI); допускается сборка MSVC вручную.
- `tests/test_policy.c`, `tests/run_host_tests.sh` — 47 host-проверок.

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
4. Вставка: CAS слота 1 (`old spare -> target`), затем CAS count (`1 -> 2`);
   при ошибке/несовпадении — `SHADOW_CONFLICT_*` и запрет дальнейших записей.
5. Окно 3/5 с: проверка контекста, `OpenViews`, foreground/ввода; при
   контексте/вводе/завершении — восстановление: CAS count (`2 -> 1`), затем
   CAS слота 1 (`target -> old spare`), проверка структуры; любое расхождение —
   конфликт/отказ.
6. `AutoShadow=0` — ядро только выполняет discovery/layout/конфиг и пишет лог,
   не вызывая игровые функции и не изменяя память игры.

## Сборка и проверки

```bash
bash source/native/tests/run_host_tests.sh
bash source/native/build.sh            # выход: dist/native/{win64,stage-asi,stage-ue4ss}
python3 tools/verify_native_build.py dist/native
```

`build.sh` требует `clang`, `lld-link` (LLVM) и собирает PE32+ x64 без CRT
(`/nodefaultlib`). `verify_native_build.py` проверяет PE, экспорт
`PDA_StartWithEdition`/`PDA_Status`/`PDA_Start`, импорт `PDANativeCore.dll` в
ASI, `luaopen_PDABootstrap` в bootstrap, отсутствие хеш-гейта/BCrypt,
версионный маркер, совпадение ядра в двух редакциях и точные layout стадий с
корнем `Stalker2/`.

## Статус

- **Сделано:** исходники, сборка в CI (clang/lld), 47 host-проверок,
  верификация артефактов, обе редакции (ASI/UE4SS) с общим ядром; нативная
  предзагрузка `W_PDABookView_C` и полный теневой цикл `AutoShadow=1` на
  GOG 2.1.0 hidden-desktop (CI-артефакт `e650438`): UE4SS 3 с и 5 с, ASI 3 с —
  `PDA_PREWARM_OK`, `SHADOW_BEGIN_3000MS/5000MS`, `PDA_SHADOW_ACTIVE`,
  `SHADOW_RESTORED reason=closed`, `PDA_SHADOW_DONE`, окружение восстановлено.
- **Наблюдения hidden-desktop:** без пользовательского ввода HUD/OpenViews в
  скрытом рабочем столе не регистрируется; ядро fail-closed ждёт готовности HUD
  (120 с) и завершает попытку по таймауту без записи в память. В игровом
  harness ввод имитируется (клавиши `P,P,Esc,Esc` до старта окна), как в
  прежних soak-прогонах. При внешнем изменении `OpenViews` во время окна
  (открытие реального КПК) ядро фиксирует `SHADOW_CONFLICT_*` и отключает
  дальнейшие записи.
- **Ещё не подтверждено:** Steam 2.1.5 (hidden-desktop/UE4SS заблокирован на
  ранней инициализации; нужен видимый прогон/решение владельца), PDAR-001
  negative/positive regression, soak 2ч+ и метрики, `Diagnostics=1`/полная
  матрица конфигов, команды консоли `PDAShadowTest*`/`PDAShadowAbort`.
- **Ограничения Alpha 1:** команды консоли пока не перенесены в тонкую оболочку;
  ручной ASI-запуск требует установленного Ultimate ASI Loader x64.
  До завершения проверок артефакты 1.2 Alpha 1 — внутренние dev-артефакты CI,
  не публичный релиз.
