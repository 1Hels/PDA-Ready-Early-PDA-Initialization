# Пооперационный учёт работ / Work items — PDA Ready — Early PDA Initialization

Дата: 2026-12-22 (итерация 3). Связанные документы: `quality/WORK_PROGRESS.md`,
`quality/TEST_MATRIX.md`, `quality/DEFECT_REGISTER.md`,
`quality/results/2026-12-22-iteration-3-shadow-prewarm.md`.

| ID | Блок | Вес (баллы) | Заработано | Статус | Описание/цель | Доказательство | Критерий завершения | Ответственный |
|---|---|---:|---:|---|---|---|---|---|
| PDA-WI-001 | B1 | 5 | 5 | DONE | Создать репозиторий, структуру, AGENTS.md, README/CHANGELOG/notices, quality-каркас, baseline 1.1 | Коммит `ef1072a`, тег `baseline-1.1` | Репозиторий создан, файлы доступны | AI-разработчик |
| PDA-WI-002 | B1 | 5 | 5 | DONE | Настроить CI (baseline verify, package layout, Lua mocks, hygiene, native-build, package artifact) | CI run 51112413207, 51127721023, 51127876356 — success | CI зелёный на точных SHA | AI-разработчик |
| PDA-WI-003 | B2 | 10 | 10 | DONE | Аудит baseline 1.1, инвентаризация 0.1–1.1, поиск исходников (диск + GitHub), PDAR-001 + Issue #1, план | `quality/results/2026-12-22-baseline-1.1-audit.md`, `source/README.md`, Issue #1 | Отчёт сохранён, Issue создан, план предложен | AI-разработчик |
| PDA-WI-004a | B3 | 8 | 8 | DONE | Clean-room единое нативное ядро `PDANativeCore.dll`, тонкие загрузчики ASI/UE4SS, динамическое discovery без hash-гейта, сборка/verify в CI | `source/native/*`, коммит `b569d62`, CI 51127721023/51127876356, `verify_native_build.py` PASS, GOG discovery/layout smoke PASS (ASI+UE4SS) | Сборка/верификация/динамическое discovery подтверждены офлайн и в GOG smoke | AI-разработчик |
| PDA-WI-004b | B3 | 12 | 6 | PARTIAL | Довести/подтвердить полный теневой сценарий ядра в игре (prewarm `fn(manager,10)`, OpenViews insert/restore, 3/5с окно, отмены, конфликты) на GOG и Steam | Коммит `e650438`; CI 51158200283/51158223745; `quality/results/2026-12-22-iteration-3-shadow-prewarm.md`: GOG hidden-desktop CI-артефакт `e650438`, AutoShadow=1 3 с ASI+UE4SS, 5 с UE4SS, negative conflict guard, восстановление окружения | Полный цикл PASS в реальной игре обеих редакций + negative controls + Steam; зачтена подтверждённая часть GOG (6/12), Steam/остальные negative/полная доводка — нет | AI-разработчик |
| PDA-WI-005a | B4 | 2 | 2 | DONE | Тонкий `main.lua` без Lua-логики, перенос конфига/планировщика в нативное ядро | `source/native/ue4ss_main.lua`, 45 Lua-тестов PASS, GOG UE4SS smoke `PDA_ADAPTER=UE4SS` | Lua-обёртка только вызывает `PDABootstrap`; ядро само читает конфиг | AI-разработчик |
| PDA-WI-005b | B4 | 18 | 0 | NOT DONE | PDAR-001 root cause + исправление/подтверждение; вернуть команды `PDAShadowTest*`/`PDAShadowAbort`; устойчивость/UX/логи; полная валидация | — | PDAR-001 regression PASS, команды работают, нет регрессий | AI-разработчик |
| PDA-WI-006 | B5 | 5 | 5 | DONE | Baseline verifier/package/Lua mocks (1.1) | Локально + CI 51112413207 | Проверки зелёные на точном SHA | AI-разработчик |
| PDA-WI-007a | B5 | 5 | 5 | DONE | Native host policy/pattern tests (47), `verify_native_build.py` с маркерами reflection/asset, CI native-build clang/lld, Lua thin tests (45) | CI 51127721023; CI 51158200283/51158223745 на `e650438`; локальные прогоны 47/47 и 45/45; обновлённый verifier проверен на docs-коммите | Проверки зелёные на `e650438` | AI-разработчик |
| PDA-WI-007b | B5 | 5 | 0 | NOT DONE | Расширенные negative/state-machine тесты ядра и игровой regression harness | — | CI покрывает вставку/восстановление/конфликты/команды и реальные сценарии | AI-разработчик |
| PDA-WI-008a | B6 | 4 | 4 | DONE | GOG 2.1.0 hidden-desktop smoke discovery/layout/config/loader для UE4SS и ASI на CI-артефакте `b569d62` с backup/restore | `quality/results/2026-12-22-iteration-2-native-core-and-ue4ss-215.md`; сводки восстановления: SaveGames/S2AE unchanged, leftovers отсутствуют | Оба загрузчика стартуют в GOG, discovery/layout PASS, окружение восстановлено | AI-разработчик |
| PDA-WI-008b | B6 | 16 | 5 | PARTIAL | Полная реальная матрица: AutoShadow=1 prewarm+shadow, PDAR-001 negative/positive, soak 2ч+, GOG/Steam ASI+UE4SS, backup/restore, метрики | Коммит `e650438`; CI 51158200283/51158223745; отчёт iteration 3: GOG CI-артефакт `e650438` — 3 с ASI+UE4SS, 5 с UE4SS, `SHADOW_RESTORED reason=closed`, negative conflict guard, полное восстановление окружения; hidden-desktop без ввода — fail-closed timeout | Все требуемые строки `quality/TEST_MATRIX.md` GAME-PASS на точном SHA; зачтена часть GOG AutoShadow=1 (5/16), PDAR-001/soak/Steam/остальная матрица — NOT RUN/BLOCKED | Владелец (Steam visible/окно) + AI-разработчик |
| PDA-WI-009 | B7 | 5 | 0 | NOT STARTED | Релизная упаковка 1.2 (Vortex ZIP + Source ZIP), документация RU/EN, независимая security-ревизия/waiver, prerelease + проверка публичных URL, локальные копии + `.url` | — | Ворота `quality/ACCEPTANCE.md` выполнены, одобрение владельца | Владелец + AI-разработчик |
| **Итого** | | **100** | **55** | | | | | |

## Легенда и разделение статусов

- **Разработка:** WI-001, WI-002, WI-003, WI-004a, WI-005a, WI-006, WI-007a,
  WI-008a выполнены; WI-004b, WI-008b частично выполнены (6/12 и 5/16);
  WI-005b, WI-007b, WI-009 впереди.
- **Подготовка тестов:** офлайн/CI-каркас, native-build и игровой hidden-desktop
  harness с имитацией ввода для готовности HUD готовы; расширенный
  negative/state-machine regression harness ещё не готов.
- **HOST-PASS:** baseline verifier/package, Lua-моки (45), host policy tests
  (47), native build/verify с маркерами reflection/asset, статическая проверка
  паттернов GOG 2.1.0/Steam 2.1.5 (включая FName ctor).
- **GAME-PASS:** GOG 2.1.0 hidden-desktop discovery/layout/config/loader smoke
  (UE4SS и ASI, CI-артефакт `b569d62`); GOG 2.1.0 hidden-desktop `AutoShadow=1`
  теневой цикл с имитацией ввода: 3 с ASI и UE4SS, 5 с UE4SS на CI-артефакте
  `e650438`, с проверенным восстановлением окружения (G-103a/b/c). Не полный
  GAME-PASS: PDAR-001/soak/Steam/команды не проверены.
- **Внешние блокеры:** Steam 2.1.5 hidden-desktop/UE4SS не доходит до Lua-модов
  (нужен видимый Steam-прогон по согласованию); независимая security-ревизия не
  назначена.

## Изменения объёма/весов

- 2026-12-22 (итерация 1): первичная фиксация блоков и весов (100 баллов).
- 2026-12-22 (итерация 2): веса блоков B1–B7 **не менялись** (10/10/20/20/15/20/5);
  для прозрачности операции внутри B3/B4/B5/B6 разделены на подоперации a/b без
  изменения суммарных весов блоков.
- 2026-12-22 (итерация 3): веса не менялись; частично начислено 6/12 по
  `PDA-WI-004b` и 5/16 по `PDA-WI-008b` за подтверждённый реальной игрой
  GOG-объём (CI-артефакт `e650438`); оставшиеся критерии (Steam, PDAR-001,
  soak/метрики, остальные negative/config/команды) не засчитаны.
