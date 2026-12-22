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
  `FName::ToString` через проверенный GMalloc, классификация объектов,
  планировщик game-thread задач через временную подмену слота vtable
  `GameEngine::Tick` с восстановлением, автомат теневого окна (`OpenViews`).
- `pda_asi_loader.c` — тонкий ASI-загрузчик.
- `pda_ue4ss_loader.c` — Lua C-модуль `PDABootstrap` (`luaopen_PDABootstrap`).
- `ue4ss_main.lua` — тонкий Lua-файл для UE4SS.
- `PDAShadowConfig.txt` — конфиг по умолчанию (`AutoShadow=1`,
  `ShadowSeconds=3`, `Diagnostics=0`).
- `*.def`, `win_support.s`, `build.sh` — кросс-сборка Clang/LLD под Windows x64
  (Ubuntu CI); допускается сборка MSVC вручную.
- `tests/test_policy.c`, `tests/run_host_tests.sh` — 46 host-проверок.

## Динамическое разрешение (без привязки к версии игры)

Ядро не содержит хешей EXE и таблиц RVA известных сборок. При старте оно
сканирует исполняемые секции текущего PE-образа по сигнатурам:

- `GameEngine::Tick` (для планировщика game-thread);
- `FName::ToString` (чтение имён UObject/классов);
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
| ProcessEvent | `0x207F260` | `0x212C7B8` |
| GMalloc global ptr | `0x9FEB640` | `0x9FBE700` |
| PDA view function | `0x316BB80` | `0x2FC619A` |

Для `PDA view function` офлайн найдено уникальное совпадение маскированной
сигнатуры в обоих EXE; для остальных паттернов — единственный hit/единственный
target. После разрешения ядро проверяет layout GUObjectArray, кодовые страницы,
владение GMalloc и (в рантайме) строгую форму `OpenViews`/связей объектов;
при любом несоответствии — fail-closed без записи в память.

## Контракт безопасности теневого окна

1. Найти ровно один живой `UIManagerEx`, один `GameEngine`, один
   `PlayerController` с живым `Pawn` (через reflection-свойство `Pawn`);
   выдержать 4 одинаковых полных прохода сканирования.
2. Одна попытка на идентичность контроллера (до 64 контроллеров).
3. Источник истины — `OpenViews` (offset свойства находится через reflection,
   а не жёстко). Требуется: `count==1`, `capacity>=2`, слот 0 — живой HUD-вид с
   `view_id==0x11`, слот 1 читаем, целевой вид валиден и не открыт реально.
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

- **Сделано:** исходники, сборка в CI (clang/lld), 46 host-проверок,
  верификация артефактов, обе редакции (ASI/UE4SS) с общим ядром.
- **Не подтверждено в игре на момент написания:** полный сценарий
  prewarm/shadow в реальной игре; discovery/скан требуют игровой проверки.
  До завершения проверок артефакты 1.2 Alpha 1 — внутренние dev-артефакты CI,
  не публичный релиз.
- **Ограничения Alpha 1:** команды консоли `PDAShadowTest*`/`PDAShadowAbort`
  пока не перенесены в тонкую оболочку; ручной ASI-запуск требует установленного
  Ultimate ASI Loader x64; загрузка класса `W_PDABookView_C` перед `fn(manager,10)`
  выполняется игрой/движком (проверяется в игровом тесте).
