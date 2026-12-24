# PDA Ready — Early PDA Initialization

Мод для **S.T.A.L.K.E.R. 2: Heart of Chornobyl**, выполняющий раннюю
инициализацию и прогрев объекта КПК (`W_PDABookView`) до первого открытия,
чтобы уменьшить задержку и «холодную» загрузку страниц интерфейса.

> **Обязательное требование:** для работы мода нужен подходящий загрузчик:
> **актуальный UE4SS, совместимый с установленной версией игры** (для
> UE4SS-редакции), либо **Ultimate ASI Loader x64** (для ASI-редакции).
> Загрузчик не входит в архив мода и устанавливается отдельно. После обновления
> игры (включая патч 2.1.5 от 21.12.2026) сначала обновите/восстановите
> совместимый UE4SS и его сигнатуры; иначе Lua-моды могут не запускаться.
> Мод не заменяет и не чинит UE4SS.

[English version below](#english)

---

## Русский

### Текущий статус репозитория

- Историческая базовая версия **1.1 (RC1)** сохранена в `baseline/1.1/` и
  `runtime/1.1/` (архив 22 334 байта, SHA256
  `ab5956d8de8d9540579300a12ad2d3f05539c838c255ed1a34c612be4db6e0c7`).
  **1.1 RC1 не рекомендуется к установке** до исправления дефекта **PDAR-001**:
  по внешним диагностическим данным ESR-076 зафиксированы падения
  `UE4SS.dll` (`ACCESS_VIOLATION`) и Lua-ошибки при использовании
  `PDALifecycleProbe` вместе с другими UE4SS-модами (включая
  `NoTutorialTab`). Подробности — `quality/DEFECT_REGISTER.md`.
- **1.2 Alpha 1** — внутренний тестовый кандидат, **не публичный релиз**.
  Исходники нативного ядра и загрузчиков находятся в `source/native/`;
  отчёты и результаты проверок — в `quality/`.

### Кандидат 1.2 Alpha 1 (внутренний, не публичный релиз)

- **Архитектура:** единое нативное ядро `PDANativeCore.dll` и два тонких
  загрузчика:
  - **ASI:** `PDAReadyASI.asi` (Ultimate ASI Loader x64) + `PDANativeCore.dll`;
  - **UE4SS:** `PDABootstrap.dll`, `main.lua` (только загрузка ядра и тонкий
    мост команд, без Lua-логики жизненного цикла) + то же ядро.
- **Динамическое обнаружение:** поиск функций и структур игры по проверяемым
  PE-паттернам и runtime-валидации layout, без привязки к SHA256 конкретного
  EXE. При несоответствии layout/паттернов мод безопасно отключается
  (fail-closed).
- **Возможности:** автоматический прогрев и теневое открытие КПК
  (`AutoShadow=0|1`, `ShadowSeconds=3|5`), необязательная диагностика
  (`Diagnostics=0|1`), восстановление состояния после окна, одна попытка на
  подтверждённую личность контроллера, команды `PDAShadowTest` /
  `PDAShadowTest5` / `PDAShadowAbort` в UE4SS-редакции.
- **Проверено на внутреннем кандидате:**
  - GOG 2.1.0, скрытый рабочий стол: полная матрица **16/16** комбинаций
    (`ASI`/`UE4SS` × `AutoShadow=0/1` × `ShadowSeconds=3/5` ×
    `Diagnostics=0/1`), окружения восстановлены;
  - GOG 2.1.0, полный локальный 13-модовый профиль + `PDALifecycleProbe`:
    финальный **2ч+ soak** (7200,2 с после готовности) без ошибок Lua/AOB/
    `ACCESS_VIOLATION` и без новых аварийных отчётов; цепочка
    `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` → `PDA_SHADOW_ACTIVE` →
    `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; окружение и
    сохранения восстановлены;
  - Steam 2.1.5, видимый запуск: полные циклы `AutoShadow=1` на **UE4SS** и
    **ASI** (с временным применением и последующим восстановлением фикса
    сигнатур UE4SS для 2.1.5);
  - автоматическая сборка и проверки CI: **89 host-проверок, 63 Lua-теста**,
    `verify_native_build.py` PASS;
  - независимая security-ревизия D04 (Muse Ember 1.1) принята владельцем для
    внутреннего Alpha 1.2 с ограниченным waiver по остаточным P3 (журнал-lock,
    stack protector, сужение Lua-fallback); записи сохранены, waiver не
    является разрешением на публичный релиз.
- **Ограничения и известные вопросы:**
  - **PDAR-001 остаётся OPEN/P1**: исходный 101-модовый профиль ESR-076
    недоступен, собственное воспроизведение падения на baseline 1.1 не
    подтверждено; требуются дополнительные реальные проверки;
  - Steam hidden-desktop/full-матрица, Steam 2ч+ soak и исходный 101-модовый
    профиль не выполнены;
  - ограниченный waiver P3 для внутреннего Alpha 1.2 не закрывает требования
    стабильного релиза;
  - публичный релиз, GitHub prerelease и публикация в Nexus не выполнялись.
- Подробные отчёты, SHA256 артефактов и статусы ворот — `quality/ACCEPTANCE.md`,
  `quality/TEST_MATRIX.md`, `quality/WORK_PROGRESS.md`, `quality/WORK_ITEMS.md`,
  `quality/DEFECT_REGISTER.md` и `quality/results/`.

### Установка через Vortex

1. Установите подходящий загрузчик: **актуальный UE4SS**, совместимый с вашей
   версией игры (UE4SS-редакция), либо **Ultimate ASI Loader x64**
   (ASI-редакция).
2. Используйте проверенный Vortex-совместимый ZIP, опубликованный только после
   прохождения ворот приёмки и одобрения владельца; внутренние тестовые
   сборки не являются публичным релизом.
3. В Vortex: **Mods → Install from file** → выберите ZIP → включите мод →
   **Deploy**.
4. В корне архива только `Stalker2/`. Состав редакций:
   - **UE4SS:** `Stalker2/Binaries/Win64/PDANativeCore.dll` и
     `Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/` (`enabled.txt`,
     `Scripts/main.lua`, `Scripts/PDABootstrap.dll`, `Scripts/ShadowConfig.txt`);
   - **ASI:** `Stalker2/Binaries/Win64/PDANativeCore.dll`,
     `PDAReadyASI.asi`, `PDAShadowConfig.txt`.
   Исходников, логов, промежуточных файлов и вложенных архивов внутри
   runtime-ZIP нет.

### Настройка

Файл конфигурации:

- **UE4SS:** `Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/ShadowConfig.txt`;
- **ASI:** `Stalker2/Binaries/Win64/PDAShadowConfig.txt`.

Формат файла (пример для тестового сохранения):

```ini
# PDA Shadow Open 1.2 Alpha 1. Test on a disposable save.
AutoShadow=1
ShadowSeconds=3
Diagnostics=0
```

- `AutoShadow=0|1` — автоматический прогрев и теневое окно;
- `ShadowSeconds=3|5` — длительность окна (только 3 или 5);
- `Diagnostics=0|1` — подробные диагностические строки (включать временно).
- Некорректный, неполный или содержащий лишние параметры конфиг отключает
  автоматический режим (fail-closed) и пишет диагностику в лог.

### Команды консоли (диагностика, UE4SS-редакция)

- `PDAShadowTest` — тест 3 секунды.
- `PDAShadowTest5` — тест 5 секунд.
- `PDAShadowAbort` — отмена и восстановление состояния.

Команды доступны через тонкий Lua-мост к нативным экспортам ядра. Запускайте
их только при готовом прогретом кандидате; во время теста не открывайте КПК и
другое UI. Ответы и отказы (`SHADOW_QUEUED`, `SHADOW_REFUSE ...`,
`PDA_SHADOW_DONE`, `SHADOW_ABORT_IDLE`) пишутся в `PDAReady.log`; при
`not_ready`/`reflection_unavailable` повторите команду после стабилизации
контекста.

### Лог

Нативное ядро пишет `Stalker2/Binaries/Win64/PDAReady.log`. Тонкий
UE4SS-мост дополнительно пишет строки о регистрации команд в `UE4SS.log`.
Не публикуйте сырые пользовательские логи, сохранения и адреса памяти; для
отчётов используйте обезличенные сводки и SHA256.

### Совместимость и безопасность

- Проверенные платформы: GOG 2.1.0 и Steam 2.1.5 (в применимом объёме,
  указанном в `quality/TEST_MATRIX.md`); для UE4SS-редакции требуется
  актуальный/исправленный UE4SS, для ASI-редакции — Ultimate ASI Loader x64.
- Мод не обращается к сети, не запускает процессы, не использует реестр и не
  изменяет сохранения; запись ведётся в лог и в проверяемые временные поля
  игры с восстановлением состояния. Перед игровыми тестами делайте резервную
  копию сохранений, конфигов, `mods.txt` и runtime (см. `docs/TESTING.md`).
- Публикация в Nexus и стабильный релиз — только с явного одобрения владельца.

### Ссылки

- Журнал качества: `quality/ACCEPTANCE.md`, `quality/TEST_MATRIX.md`,
  `quality/WORK_PROGRESS.md`, `quality/WORK_ITEMS.md`,
  `quality/DEFECT_REGISTER.md`, `quality/results/`.
- Правила тестирования: `docs/TESTING.md`.
- Архитектура и исходники: `docs/ARCHITECTURE.md`,
  `source/native/README.md`, `source/README.md`.
- План версии и аудит baseline: `docs/NEXT_VERSION_PLAN.md`,
  `quality/results/2026-12-22-baseline-1.1-audit.md`.

---

## English

**PDA Ready — Early PDA Initialization** is a mod for **S.T.A.L.K.E.R. 2: Heart of
Chornobyl** that preloads/prewarms the PDA view (`W_PDABookView`) before the
first open, reducing cold PDA page-load lag.

> **Requirement:** the mod needs a compatible loader: a **current UE4SS build
> compatible with your game version** (UE4SS edition) or **Ultimate ASI Loader
> x64** (ASI edition). The loader is not bundled and must be installed
> separately. After a game update (including patch 2.1.5 from 2026-12-21),
> update/repair UE4SS and its signatures first; otherwise Lua mods may not
> start. This mod does not replace or repair UE4SS.

### Repository status

- Historical baseline **1.1 (RC1)** is preserved in `baseline/1.1/` and
  `runtime/1.1/` (archive 22,334 bytes, SHA256
  `ab5956d8de8d9540579300a12ad2d3f05539c838c255ed1a34c612be4db6e0c7`).
  **1.1 RC1 is not recommended** until **PDAR-001** is resolved: external
  diagnostic runs (ESR-076) recorded `UE4SS.dll` `ACCESS_VIOLATION` crashes and
  Lua errors correlated with `PDALifecycleProbe` in multi-mod UE4SS profiles
  (notably with `NoTutorialTab`). See `quality/DEFECT_REGISTER.md`.
- **1.2 Alpha 1** is an internal test candidate, **not a public release**.
  Native core and loader sources are in `source/native/`; reports and test
  evidence are in `quality/`.

### 1.2 Alpha 1 candidate (internal, not a public release)

- **Architecture:** one shared native core `PDANativeCore.dll` with two thin
  loaders:
  - **ASI:** `PDAReadyASI.asi` (Ultimate ASI Loader x64) + `PDANativeCore.dll`;
  - **UE4SS:** `PDABootstrap.dll`, `main.lua` (only loads the core and bridges
    console commands; no lifecycle logic in Lua) + the same core.
- **Dynamic discovery:** verifiable PE pattern resolution and runtime layout
  validation without an EXE SHA256 hash gate; fails closed on mismatch.
- **Features:** automatic prewarm and shadow PDA window (`AutoShadow=0|1`,
  `ShadowSeconds=3|5`), optional diagnostics (`Diagnostics=0|1`), state restore
  after the window, one attempt per verified controller identity, and console
  commands `PDAShadowTest` / `PDAShadowTest5` / `PDAShadowAbort` in the UE4SS
  edition.
- **Verified on the internal candidate:**
  - GOG 2.1.0 hidden desktop: full **16/16** configuration matrix
    (`ASI`/`UE4SS` × `AutoShadow=0/1` × `ShadowSeconds=3/5` ×
    `Diagnostics=0/1`), environment restored after every run;
  - GOG 2.1.0 full local 13-mod profile + `PDALifecycleProbe`: final **2h+
    soak** (7200.2 s after ready) with no Lua/AOB/`ACCESS_VIOLATION` errors and
    no new crash reports; cycle `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` →
    `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` →
    `PDA_SHADOW_DONE`; saves/configs/logs restored;
  - Steam 2.1.5 visible runs: full `AutoShadow=1` cycles on both **UE4SS** and
    **ASI** (temporary 2.1.5 UE4SS signature fix applied and restored);
  - CI build/checks: **89 host checks, 63 Lua tests**, `verify_native_build.py`
    PASS;
  - independent D04 security review (Muse Ember 1.1) accepted by the owner for
    internal Alpha 1.2 with a limited waiver for residual P3 items (log lock,
    stack protector, Lua fallback narrowing); entries remain tracked and the
    waiver is not a release approval.
- **Known limitations:**
  - **PDAR-001 remains OPEN/P1**: original 101-mod ESR-076 profile material is
    unavailable and our own negative 1.1 reproduction has not been confirmed;
  - Steam hidden/full matrix, Steam 2h+ soak and the original 101-mod profile
    were not completed;
  - the limited P3 waiver for internal Alpha 1.2 does not satisfy stable-release
    requirements;
  - no public release, GitHub prerelease or Nexus publication has been made.
- Detailed reports, artifact SHA256 and gate statuses: `quality/ACCEPTANCE.md`,
  `quality/TEST_MATRIX.md`, `quality/WORK_PROGRESS.md`, `quality/WORK_ITEMS.md`,
  `quality/DEFECT_REGISTER.md`, `quality/results/`.

### Installation (Vortex)

1. Install a compatible loader: a **current UE4SS compatible with your game
   version** (UE4SS edition) or **Ultimate ASI Loader x64** (ASI edition).
2. Use a verified Vortex-compatible ZIP published only after acceptance gates
   and owner approval; internal test builds are not public releases.
3. Vortex → **Mods → Install from file** → select the ZIP → enable → **Deploy**.
4. The archive root contains only `Stalker2/`. Contents:
   - **UE4SS:** `Stalker2/Binaries/Win64/PDANativeCore.dll`,
     `Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/` (`enabled.txt`,
     `Scripts/main.lua`, `Scripts/PDABootstrap.dll`, `Scripts/ShadowConfig.txt`);
   - **ASI:** `Stalker2/Binaries/Win64/PDANativeCore.dll`,
     `PDAReadyASI.asi`, `PDAShadowConfig.txt`.
   Runtime ZIPs contain no sources, logs, intermediates or nested archives.

### Configuration and console commands

Configuration file:

- **UE4SS:** `Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/ShadowConfig.txt`;
- **ASI:** `Stalker2/Binaries/Win64/PDAShadowConfig.txt`.

```ini
# PDA Shadow Open 1.2 Alpha 1. Test on a disposable save.
AutoShadow=1
ShadowSeconds=3
Diagnostics=0
```

`AutoShadow=0|1`, `ShadowSeconds=3|5`, `Diagnostics=0|1`; invalid/extra keys
disable automatic shadow mode (fail-closed).

Console commands (diagnostics, UE4SS edition): `PDAShadowTest` (3 s),
`PDAShadowTest5` (5 s), `PDAShadowAbort` (abort/restore). They bridge to native
exports; use only when a prewarmed candidate is ready and do not open PDA/UI
during a test. Responses are written to `PDAReady.log`; repeat after context
stabilises if `SHADOW_REFUSE not_ready`/`reflection_unavailable` appears.

### Log

The native core writes `Stalker2/Binaries/Win64/PDAReady.log`; the thin UE4SS
bridge registers commands in `UE4SS.log`. Do not publish raw user logs, saves
or memory addresses; use anonymised summaries and SHA256 in reports.

### Compatibility and safety

- Tested platforms: GOG 2.1.0 and Steam 2.1.5 within the scope recorded in
  `quality/TEST_MATRIX.md`; UE4SS edition needs a current/patched UE4SS, ASI
  edition needs Ultimate ASI Loader x64.
- The mod performs no network, process, registry or save-file modification; it
  writes a log and verified temporary game state with restore. Back up saves,
  configs, `mods.txt` and runtime before game tests (see `docs/TESTING.md`).
- Nexus publication and stable release require explicit owner approval.

### Links

- Quality ledger: `quality/ACCEPTANCE.md`, `quality/TEST_MATRIX.md`,
  `quality/WORK_PROGRESS.md`, `quality/WORK_ITEMS.md`,
  `quality/DEFECT_REGISTER.md`, `quality/results/`.
- Testing rules: `docs/TESTING.md`.
- Architecture/sources: `docs/ARCHITECTURE.md`, `source/native/README.md`,
  `source/README.md`.
- Version plan/baseline audit: `docs/NEXT_VERSION_PLAN.md`,
  `quality/results/2026-12-22-baseline-1.1-audit.md`.
