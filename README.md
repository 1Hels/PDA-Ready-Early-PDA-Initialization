# PDA Ready — Early PDA Initialization

Мод для **S.T.A.L.K.E.R. 2: Heart of Chornobyl** (UE4SS), выполняющий раннюю
инициализацию и прогрев КПК (PDA), чтобы интерфейс КПК открывался без задержки
и «холодной» загрузки страниц.

> **Обязательное требование:** для работы мода нужен **актуальный UE4SS,
> совместимый с установленной версией игры**. UE4SS не входит в архив мода и
> устанавливается отдельно. После обновления игры (включая патч 2.1.5 от
> 21.12.2026) сначала обновите/почините UE4SS и его сигнатуры; иначе Lua-моды
> могут не запускаться. Мод не заменяет и не чинит UE4SS.

[English version below](#english)

---

## Русский

### Текущий статус репозитория

- В репозитории зафиксирована историческая базовая версия **1.1 (RC1)** от
  11.12.2026: архив `baseline/1.1/PDA-Ready-Early-PDA-Initialization-1.1.zip`
  (22 334 байта, SHA256
  `ab5956d8de8d9540579300a12ad2d3f05539c838c255ed1a34c612be4db6e0c7`),
  распакованные файлы — в `runtime/1.1/`.
- **1.1 RC1 не рекомендуется к установке** до исправления дефекта **PDAR-001**:
  в диагностическом отчёте ExpSystemRanks (ESR-076, 2026-12-17/18) зафиксированы
  падения `UE4SS.dll` (`ACCESS_VIOLATION`) и Lua-ошибки при использовании
  `PDALifecycleProbe` вместе с другими UE4SS-модами (в частности,
  `NoTutorialTab`). Подробности — в `quality/DEFECT_REGISTER.md`.
- Исходники C/C++ для `PDAWarm.dll` в архиве отсутствуют и на диске не найдены;
  план восстановления/переписывания — `source/README.md` и
  `docs/NEXT_VERSION_PLAN.md`. Следующая версия разрабатывается в ветке
  `dev/1.2` (план находится на согласовании приоритетов у владельца).
- Участие, правила, тесты и отчётность — `AGENTS.md`, `quality/ACCEPTANCE.md`,
  `quality/TEST_MATRIX.md`, `quality/WORK_PROGRESS.md`, `quality/WORK_ITEMS.md`,
  `quality/results/`.

### Стадия 1.2 Alpha 1 (dev, НЕ публичный релиз)

- Архитектура расширена по решению владельца: **единое нативное ядро
  `PDANativeCore.dll`** + два тонких загрузчика: **ASI** (`PDAReadyASI.asi`,
  требуется Ultimate ASI Loader x64) и **UE4SS** (`PDABootstrap.dll` +
  `main.lua` только с `require("PDABootstrap")`; логики в Lua нет). Требуется
  актуальный UE4SS (для UE4SS-редакции) либо Ultimate ASI Loader x64 (для
  ASI-редакции).
- Динамическое разрешение символов игры PE-паттернами без привязки к SHA256/RVA
  конкретной сборки (как в `ExpSystemRanks`): проверено статически на GOG 2.1.0 и
  Steam 2.1.5, а также GOG-smoke в hidden-desktop для discovery/layout/config/
  loader обеих редакций (CI-артефакт `b569d62`).
- Полный теневой сценарий (`AutoShadow=1`) проверен в GOG 2.1.0
  hidden-desktop на CI-артефакте `e650438`: UE4SS 3 с и 5 с, ASI 3 с,
  `PDA_PREWARM_OK`/`PDA_SHADOW_ACTIVE`/`SHADOW_RESTORED reason=closed`/
  `PDA_SHADOW_DONE`. Команды консоли 1.2 (`PDAShadowTest`, `PDAShadowTest5`,
  `PDAShadowAbort` — UE4SS-редакция, тонкий мост к нативным экспортам) и
  `Diagnostics=1` (`PDA_DIAG`) реализованы и проверены в GOG 2.1.0
  hidden-desktop (CI-артефакт `17a37bf`): ручной тест 3 с, тест 5 с с отменой
  и восстановлением, отказ повторного запуска, диагностические строки.
  короткие 540-секундные full-profile контрольные прогоны на `de3b6ba`
  проведены (негативный 1.1 внешний REPRO не воспроизвёл, позитивный 1.2 прошёл
  без ошибок), но 2ч+ soak, Steam-матрица, полная матрица конфигов и 101-модовый
  профиль ESR-076 ещё **не завершены**; 1.2 Alpha 1 не публиковался как публичный
  релиз — только внутренние CI-артефакты. Исходники и описание —
  `source/native/README.md`, `docs/NEXT_VERSION_PLAN.md`. Видимые игровые
  проверки с 2026-12-22 выполняются через DeskDive MCP (см. `AGENTS.md`),
  скрытые/изолированные прогоны сохранены.

### Что делает мод

- Lua-мод UE4SS `PDALifecycleProbe` с нативной библиотекой `PDAWarm.dll`
  (загружается через `package.loadlib`).
- После загрузки карты и стабилизации игрового контекста (менеджер UI,
  контроллер игрока, пешка) находит класс/ассет `W_PDABookView`
  (`/Game/GameLite/FPS_Game/UIRemaster/PDA/W_PDABookView.W_PDABookView`),
  выполняет ограниченный прогрев (`Prewarm`) и при необходимости — фоновое
  «теневое» открытие КПК (`Shadow`) на 3 или 5 секунд с восстановлением
  состояния.
- Одна попытка на подтверждённую личность контроллера игрока; без хранения
  ссылок на UObject между тиками; конфигурация — только данные.
- Автоматический режим (`AutoShadow=1`) и диагностические команды консоли.

### Установка через Vortex

1. Установите **актуальный UE4SS**, совместимый с вашей версией игры.
2. Скачайте проверенный Vortex-совместимый ZIP из GitHub Release (публикуется
   только после прохождения ворот приёмки; тестовые кандидаты помечаются как
   `prerelease`).
3. В Vortex: **Mods → Install from file** → выберите ZIP → включите мод →
   **Deploy**.
4. Структура архива: в корне только `Stalker2/`; мод устанавливается в
   `Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/`. Никаких исходников,
   логов и вложенных архивов внутри runtime-ZIP нет.

### Настройка

Файл `Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/ShadowConfig.txt`:

```ini
# PDA Shadow Open 1.1 RC1. Test on a disposable save.
AutoShadow=1
ShadowSeconds=3
# Detailed page/widget sampling for troubleshooting only.
Diagnostics=0
```

- `AutoShadow=0|1` — автоматический прогрев/теневое открытие КПК (`1` в 1.1).
- `ShadowSeconds=3|5` — длительность нативного окна (только 3 или 5).
- `Diagnostics=0|1` — подробная диагностика (включать временно).
- Некорректный или лишний параметр отключает `AutoShadow` и пишет
  `SHADOW_CONFIG_INVALID` в лог.

### Команды консоли (диагностика)

- `PDAShadowTest` — тест 3 секунды.
- `PDAShadowTest5` — тест 5 секунд.
- `PDAShadowAbort` — отмена и восстановление состояния.

Команды доступны только при готовом предварительно прогретом КПК-кандидате;
во время теста не открывайте КПК и другое UI. Требуется доступная консоль UE4SS.
В 1.2 Alpha 1 команды доступны в UE4SS-редакции через тонкий Lua-мост к
нативным экспортам ядра (`PDAShadowTest*`/`PDAShadowAbort`); при
`SHADOW_REFUSE not_ready`/`reflection_unavailable` повторите команду после
стабилизации контекста. Ответы пишутся в `PDAReady.log`.

### Лог

Строки с префиксом `[PDA-LIFE 1.1RC1] ` пишутся в `UE4SS.log` (обычно
`Stalker2/Binaries/Win64/ue4ss/UE4SS.log`). Нативный модуль пишет собственные
строки (`PROFILE_*`, `SHADOW_*` и т.д.) в тот же лог.

### Совместимость и безопасность

- Платформы: PC (GOG и Steam). Исторические проверки 1.1: GOG 2.1.0 и
  Steam 2.1.1 с UE4SS 3.0.1 Beta #0; для актуального патча 2.1.5 требуется
  обновлённый/исправленный UE4SS и повторная проверка (см.
  `quality/TEST_MATRIX.md`).
- Мод работает с объектами игры через документированные API UE4SS и нативный
  модуль; перед тестами делайте резервную копию сохранений, конфигов,
  `mods.txt` и runtime (см. `docs/TESTING.md`).
- Публикация в Nexus и стабильный релиз — только с явного одобрения владельца.

---

## English

**PDA Ready — Early PDA Initialization** is a mod for **S.T.A.L.K.E.R. 2: Heart of
Chornobyl** (UE4SS) that performs early PDA (`W_PDABookView`) prewarm/shadow
initialization to reduce first-open PDA lag.

> **Requirement:** the mod requires a **current UE4SS build compatible with your
> game version**. UE4SS is not bundled and must be installed separately. After a
> game update (including patch 2.1.5 from 2026-12-21), update/repair UE4SS and
> its signatures first; otherwise Lua mods may not start. This mod does not
> replace or repair UE4SS.

### Status

- Historical baseline **1.1 (RC1)** is preserved in `baseline/1.1/` and
  `runtime/1.1/` (archive SHA256
  `ab5956d8de8d9540579300a12ad2d3f05539c838c255ed1a34c612be4db6e0c7`).
- **1.1 RC1 is not recommended** until **PDAR-001** is fixed: external
  diagnostic runs (ESR-076) recorded `UE4SS.dll` `ACCESS_VIOLATION` crashes and
  Lua errors correlated with `PDALifecycleProbe` in multi-mod UE4SS profiles
  (notably with `NoTutorialTab`). See `quality/DEFECT_REGISTER.md`.
- Native C/C++ sources for `PDAWarm.dll` are missing from the archive and were
  not found on disk; see `source/README.md` and `docs/NEXT_VERSION_PLAN.md`.
- Next version work is planned on branch `dev/1.2`; priorities require owner
  approval before runtime changes.

### Stage 1.2 Alpha 1 (dev, NOT a public release)

- Owner-approved architecture: one shared native core `PDANativeCore.dll` with two
  thin loaders: **ASI** (`PDAReadyASI.asi`, requires Ultimate ASI Loader x64) and
  **UE4SS** (`PDABootstrap.dll` + thin `main.lua` that only calls
  `require("PDABootstrap")`; no Lua logic). UE4SS edition still requires a current
  UE4SS build compatible with your game version.
- Dynamic pattern-based engine resolution (no EXE SHA256/RVA profile gate, like
  `ExpSystemRanks`): verified statically on GOG 2.1.0 and Steam 2.1.5 and by a
  hidden-desktop GOG smoke test of discovery/layout/config/loader for both
  editions (CI artifact `b569d62`).
- Full shadow window (`AutoShadow=1`), PDAR-001 regression, console commands and
  Steam matrix are **not yet validated**; 1.2 Alpha 1 is not published as a
  release (internal CI artifacts only). See `source/native/README.md` and
  `docs/NEXT_VERSION_PLAN.md`.

### Installation (Vortex)

1. Install a **current UE4SS** compatible with your game version.
2. Download a verified Vortex-compatible ZIP from GitHub Releases (only verified
   candidates are published; test candidates are marked `prerelease`).
3. Vortex → **Mods → Install from file** → select the ZIP → enable → **Deploy**.
4. The archive root contains only `Stalker2/`; the mod is installed to
   `Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/`.

### Configuration and console commands

`ShadowConfig.txt` (in `.../PDALifecycleProbe/Scripts/`):
`AutoShadow=0|1`, `ShadowSeconds=3|5`, `Diagnostics=0|1`. Invalid values disable
automatic shadow mode.

Console commands (diagnostics): `PDAShadowTest` (3 s), `PDAShadowTest5` (5 s),
`PDAShadowAbort` (abort/restore). Do not open PDA/UI during a test.

Log prefix: `[PDA-LIFE 1.1RC1] ` in `UE4SS.log`.

### Links

- Quality ledger: `quality/DEFECT_REGISTER.md`, `quality/TEST_MATRIX.md`,
  `quality/ACCEPTANCE.md`, `quality/WORK_PROGRESS.md`, `quality/WORK_ITEMS.md`
- Testing/backup rules: `docs/TESTING.md`
- Next version plan: `docs/NEXT_VERSION_PLAN.md`
- Baseline audit report: `quality/results/2026-12-22-baseline-1.1-audit.md`
