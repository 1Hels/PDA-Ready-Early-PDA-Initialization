# Пооперационный учёт работ / Work items — PDA Ready — Early PDA Initialization

Дата: 2026-12-22 (итерация 2). Связанные документы: `quality/WORK_PROGRESS.md`,
`quality/TEST_MATRIX.md`, `quality/DEFECT_REGISTER.md`.

| ID | Блок | Вес (баллы) | Заработано | Статус | Описание/цель | Доказательство | Критерий завершения | Ответственный |
|---|---|---:|---:|---|---|---|---|---|
| PDA-WI-001 | B1 | 5 | 5 | DONE | Создать репозиторий, структуру, AGENTS.md, README/CHANGELOG/notices, quality-каркас, baseline 1.1 | Коммит `ef1072a`, тег `baseline-1.1` | Репозиторий создан, файлы доступны | AI-разработчик |
| PDA-WI-002 | B1 | 5 | 5 | DONE | Настроить CI (baseline verify, package layout, Lua mocks, hygiene, native-build, package artifact) | CI run 51112413207, 51127721023, 51127876356 — success | CI зелёный на точных SHA | AI-разработчик |
| PDA-WI-003 | B2 | 10 | 10 | DONE | Аудит baseline 1.1, инвентаризация 0.1–1.1, поиск исходников (диск + GitHub), PDAR-001 + Issue #1, план | `quality/results/2026-12-22-baseline-1.1-audit.md`, `source/README.md`, Issue #1 | Отчёт сохранён, Issue создан, план предложен | AI-разработчик |
| PDA-WI-004a | B3 | 8 | 8 | DONE | Clean-room единое нативное ядро `PDANativeCore.dll`, тонкие загрузчики ASI/UE4SS, динамическое discovery без hash-гейта, сборка/verify в CI | `source/native/*`, коммит `b569d62`, CI 51127721023/51127876356, `verify_native_build.py` PASS, GOG discovery/layout smoke PASS (ASI+UE4SS) | Сборка/верификация/динамическое discovery подтверждены офлайн и в GOG smoke | AI-разработчик |
| PDA-WI-004b | B3 | 12 | 0 | NOT DONE (PARTIAL) | Довести/подтвердить полный теневой сценарий ядра в игре (prewarm `fn(manager,10)`, OpenViews insert/restore, 3/5с окно, отмены, конфликты) на GOG и Steam | — | Полный цикл PASS в реальной игре обеих редакций + negative controls | AI-разработчик |
| PDA-WI-005a | B4 | 2 | 2 | DONE | Тонкий `main.lua` без Lua-логики, перенос конфига/планировщика в нативное ядро | `source/native/ue4ss_main.lua`, 45 Lua-тестов PASS, GOG UE4SS smoke `PDA_ADAPTER=UE4SS` | Lua-обёртка только вызывает `PDABootstrap`; ядро само читает конфиг | AI-разработчик |
| PDA-WI-005b | B4 | 18 | 0 | NOT DONE | PDAR-001 root cause + исправление/подтверждение; вернуть команды `PDAShadowTest*`/`PDAShadowAbort`; устойчивость/UX/логи; полная валидация | — | PDAR-001 regression PASS, команды работают, нет регрессий | AI-разработчик |
| PDA-WI-006 | B5 | 5 | 5 | DONE | Baseline verifier/package/Lua mocks (1.1) | Локально + CI 51112413207 | Проверки зелёные на точном SHA | AI-разработчик |
| PDA-WI-007a | B5 | 5 | 5 | DONE | Native host policy/pattern tests (46), `verify_native_build.py`, CI native-build clang/lld, Lua thin tests (45) | CI 51127721023, локальные прогоны 46/46 и 45/45 | Проверки зелёные на `b569d62` | AI-разработчик |
| PDA-WI-007b | B5 | 5 | 0 | NOT DONE | Расширенные negative/state-machine тесты ядра и игровой regression harness | — | CI покрывает вставку/восстановление/конфликты/команды и реальные сценарии | AI-разработчик |
| PDA-WI-008a | B6 | 4 | 4 | DONE | GOG 2.1.0 hidden-desktop smoke discovery/layout/config/loader для UE4SS и ASI на CI-артефакте `b569d62` с backup/restore | `quality/results/2026-12-22-iteration-2-native-core-and-ue4ss-215.md`; сводки восстановления: SaveGames/S2AE unchanged, leftovers отсутствуют | Оба загрузчика стартуют в GOG, discovery/layout PASS, окружение восстановлено | AI-разработчик |
| PDA-WI-008b | B6 | 16 | 0 | NOT RUN/BLOCKED | Полная реальная матрица: AutoShadow=1 prewarm+shadow, PDAR-001 negative/positive, soak 2ч+, GOG/Steam ASI+UE4SS, backup/restore, метрики | — | Все требуемые строки `quality/TEST_MATRIX.md` GAME-PASS на точном SHA | Владелец (Steam visible/окно) + AI-разработчик |
| PDA-WI-009 | B7 | 5 | 0 | NOT STARTED | Релизная упаковка 1.2 (Vortex ZIP + Source ZIP), документация RU/EN, независимая security-ревизия/waiver, prerelease + проверка публичных URL, локальные копии + `.url` | — | Ворота `quality/ACCEPTANCE.md` выполнены, одобрение владельца | Владелец + AI-разработчик |
| **Итого** | | **100** | **44** | | | | | |

## Легенда и разделение статусов

- **Разработка:** WI-001, WI-002, WI-003, WI-004a, WI-005a, WI-006, WI-007a,
  WI-008a выполнены; WI-004b, WI-005b, WI-007b, WI-008b, WI-009 впереди.
- **Подготовка тестов:** офлайн/CI-каркас и native-build готовы; реальный
  функциональный regression harness ещё не готов.
- **HOST-PASS:** baseline verifier/package, Lua-моки, host policy tests (46),
  native build/verify, статическая проверка паттернов GOG 2.1.0/Steam 2.1.5.
- **GAME-PASS:** только GOG 2.1.0 hidden-desktop discovery/layout/config/loader
  smoke для UE4SS и ASI на CI-артефакте `b569d62` (не полный функциональный
  GAME-PASS; `AutoShadow=0`, без вызова игровых функций/записи в память).
- **Внешние блокеры:** Steam 2.1.5 hidden-desktop/UE4SS не доходит до Lua-модов
  (нужен видимый Steam-прогон по согласованию); полный shadow-сценарий требует
  следующего игрового прогона; независимая security-ревизия не назначена.

## Изменения объёма/весов

- 2026-12-22 (итерация 1): первичная фиксация блоков и весов (100 баллов).
- 2026-12-22 (итерация 2): веса блоков B1–B7 **не менялись** (10/10/20/20/15/20/5);
  для прозрачности операции внутри B3/B4/B5/B6 разделены на подоперации a/b без
  изменения суммарных весов блоков.
