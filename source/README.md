# Исходники мода / Source code

## Текущее состояние (обновлено 2026-12-22, итерация 2)

- **Lua-часть baseline 1.1:** исходник доступен в runtime-виде:
  `runtime/1.1/Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/main.lua`
  (SHA256 `12c8c2e3b379fff8884f501971c3650a110013b53d2ff0354c3fe9415d107ba7`).
- **Нативная часть 1.1 (`PDAWarm.dll`):** исходники C/C++ отсутствуют в архиве и
  **не найдены ни на диске, ни на GitHub владельца** (проверка 2026-12-22;
  см. § «Поиск исходников на GitHub»).
- **Новая clean-room реализация (вариант B):** создано единое нативное ядро
  `source/native/` (`PDANativeCore.dll`, `PDAReadyASI.asi`, `PDABootstrap.dll`,
  тонкий `ue4ss_main.lua`), см. `source/native/README.md`. Ядро не привязано к
  SHA256/RVA конкретной сборки игры: символы разрешаются PE-паттернами
  (проверено офлайн на GOG 2.1.0 и Steam 2.1.5) + runtime-валидация layout.
  Версия стадии: `1.2 Alpha 1` (внутренняя dev-сборка CI, не релиз).

## Поиск исходников `PDAWarm.dll` на GitHub (2026-12-22)

Проверено с токеном владельца (доступ ко всем его репозиториям, включая
private; `/user/repos?affiliation=owner,collaborator,organization_member`):

| Репозиторий | Видимость | Ветки | Найдены ли исходники PDA |
|---|---|---|---|
| `1Hels/ExpSystemRanks` | public | 57 веток + теги | нет (только документ `quality/results/2026-12-17-ESR-076-...md`, где упоминается внешний `PDA-Shadow`) |
| `1Hels/stalker2-anomaly-overhaul` | private | `main`, `backlog/pda-bestiary`, `ci/pr-tests` | нет (проект Anomaly/GAMMA, 15k+ файлов) |
| `1Hels/GhostsOfDaysGoneBy` | private | `main` | нет |
| `1Hels/Python-lessons` | private | `main` | нет |
| `1Hels/PDA-Ready-Early-PDA-Initialization` | public | `main`, `dev/1.2` | создан в этой итерации; исходники 1.1 отсутствовали |

Дополнительно:

- рекурсивные деревья всех веток перечисленных репозиториев не содержат
  файлов `PDAWarm*`, `PDALifecycleProbe*`, `ShadowConfig*`, `PDAStackCapture*`;
- GitHub code search (`PDAWarm`, `PDALifecycleProbe`, `ShadowStartAuto5`,
  `PDA Shadow Open`, `DCRNativeMultiASI`, `user:1Hels`) — `total_count = 0`;
- commit search (`PDAWarm`, `PDALifecycleProbe`, `PDA Shadow`) — 0;
- gists (private/public) — 0;
- локальный поиск по диску и архивам 0.1–1.1 — исходников нет (см. отчёт первой
  итерации).

**Вывод:** вариант A (готовые исходники от владельца) реализовать невозможно,
потому что источника нет на GitHub. По согласованному P0-1 выполняется
**вариант B (чистовая реконструкция)** с единым нативным ядром и двумя
тонкими загрузчиками (ASI + UE4SS), как у `ExpSystemRanks`. Если владелец
позже предоставит оригинальные исходники, их можно сопоставить/заменить
реализацию без изменения контракта.

## Что сохранено из baseline 1.1

- `runtime/1.1/.../PDAWarm.dll` (27 648 байт, SHA256
  `2fee4e8400aa9db014a4262241cd78f111d27ea319c2d0493e3178f7f4e0b4c8`) —
  только как исторический baseline; его профиль-гейт по SHA256 EXE (GOG 2.1.0 и
  Steam 2.1.1) не поддерживает Steam 2.1.5 и не используется в 1.2.
- Декомпозиция поведения 1.1 задокументирована в `docs/ARCHITECTURE.md` и
  учтена в `pda_core.c` (проверенная запись на game-thread в OpenViews, слот 1,
  счётчик 1→2→1, проверки контекста/ввода, fail-closed конфликты).

## План дальнейших этапов

1. Игровая проверка discovery/сканирования 1.2 Alpha 1 (GOG 2.1.0; Steam 2.1.5
   с исправленными сигнатурами UE4SS) в hidden-desktop режиме с backup/restore.
2. Довести/подтвердить `fn(manager,10)` (при необходимости — безопасная
   предзагрузка класса `W_PDABookView_C` динамически разрешённым engine-вызовом).
3. Вернуть тонкие команды `PDAShadowTest*`/`PDAShadowAbort` (Lua-обёртка →
   экспорты ядра, без дублирования логики).
4. Расширить host/CI-тесты, прогнать реальную матрицу GOG/Steam (ASI+UE4SS),
   soak, PDAR-001 регрессию, затем Source ZIP + Vortex prerelease только после
   ворот `quality/ACCEPTANCE.md`.
