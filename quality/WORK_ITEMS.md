# Пооперационный учёт работ / Work items — PDA Ready — Early PDA Initialization

Дата: 2026-12-22. Связанные документы: `quality/WORK_PROGRESS.md` (блоки/веса),
`quality/TEST_MATRIX.md` (результаты), `quality/DEFECT_REGISTER.md`.

| ID | Блок | Вес (баллы) | Заработано | Статус | Описание/цель | Доказательство | Критерий завершения | Ответственный |
|---|---|---:|---:|---|---|---|---|---|
| PDA-WI-001 | B1 | 5 | PENDING_WI001 | IN PROGRESS → DONE после push | Создать отдельный GitHub-репозиторий, структуру, AGENTS.md (правила проекта), README RU/EN, CHANGELOG, THIRD_PARTY_NOTICES, quality-каркас, baseline 1.1 | PENDING_HEAD | Репозиторий создан, ветка `main`/`dev/1.2` запушена, файлы доступны | AI-разработчик |
| PDA-WI-002 | B1 | 5 | PENDING_WI002 | IN PROGRESS → DONE после зелёного CI | Настроить CI (`.github/workflows/ci.yml`): baseline verify, package/Vortex layout, Lua mocks, гигиена; stage-artifact | PENDING_CI | `offline-verify` зелёный на точном SHA; workflow и скрипты в репозитории | AI-разработчик |
| PDA-WI-003 | B2 | 10 | PENDING_WI003 | DONE после push/Issue | Аудит baseline 1.1: архив/SHA/структура/PE/Lua, инвентаризация версий 0.1–1.1, поиск исходников, анализ ESR-076, регистрация PDAR-001 + Issue, план 1.2, отчёт | `quality/results/2026-12-22-baseline-1.1-audit.md`, `quality/DEFECT_REGISTER.md`, Issue #TBD | Отчёт сохранён, Issue создан, план предложен | AI-разработчик |
| PDA-WI-004 | B3 | 20 | 0 | BLOCKED | Восстановить исходники `PDAWarm.dll` (вариант A — от владельца; вариант B — clean-room по контракту); собрать MSVC x64; профили GOG/Steam/2.1.5 | `source/README.md` | Исходники в `source/native/`, сборка/экспорты/маркер в CI, поведение сопоставлено с 1.1 | Владелец (решение/исходники) + AI-разработчик |
| PDA-WI-005 | B4 | 20 | 0 | NOT STARTED (ожидает приоритетов) | Исправить PDAR-001 и доработать Lua/контракт 1.2 (снижение нагрузки колбэков, защита типов API, команды/конфиг/UX, совместимость с актуальным UE4SS и патчем 2.1.5) | — | Негативный контроль 1.1 воспроизводит проблему; кандидат 1.2 проходит регрессию; код в `dev/1.2` | AI-разработчик |
| PDA-WI-006 | B5 | 5 | PENDING_WI006 | IN PROGRESS → DONE после зелёного CI | Офлайн-каркас baseline: `verify_baseline.py`, `package_runtime.py`, Lua mock suite (5 тестов), CI workflow | PENDING_CI | Все проверки зелёные на точном SHA | AI-разработчик |
| PDA-WI-007 | B5 | 10 | 0 | NOT STARTED | Расширенные регрессионные тесты 1.2: Lua-моки переходов состояний/команд, unit-тесты нативного автомата, сборка DLL в CI, проверка Source-архива | — | CI 1.2 зелёный, тесты покрывают исправление PDAR-001 | AI-разработчик |
| PDA-WI-008 | B6 | 20 | 0 | BLOCKED / NOT RUN | Реальная матрица GOG/Steam + актуальный UE4SS: Vortex install, PDAR-001 negative/positive, конфиги, команды, soak 2ч, backup/restore, память/производительность | `quality/TEST_MATRIX.md` | Требуемые строки матрицы GAME-PASS на точном SHA; отчёт в `quality/results/` | Владелец (доступ/окно) + AI-разработчик |
| PDA-WI-009 | B7 | 5 | 0 | NOT STARTED | Релизная упаковка 1.2 (Vortex ZIP + Source ZIP), документация RU/EN, независимая security-ревизия/waiver, prerelease и проверка публичных URL (200/размер/SHA256), локальные копии + `.url` | — | Ворота `quality/ACCEPTANCE.md` выполнены; одобрение владельца на stable/Nexus | Владелец (ревизия/одобрение) + AI-разработчик |
| **Итого** | | **100** | **PENDING_TOTAL** | | | | | |

## Легенда и разделение статусов

- **Разработка:** WI-001, WI-002, WI-003, WI-006 (выполнено в этой итерации);
  WI-004, WI-005, WI-007, WI-009 — впереди.
- **Подготовка тестов:** офлайн-каркас (WI-006) готовится/проверяется в CI;
  реальные тесты (WI-008) требуют игры и решения владельца.
- **HOST-PASS:** только офлайн/CI-проверки baseline (WI-002, WI-006) после
  зелёного CI на точном SHA.
- **GAME-PASS:** ни одного на 2026-12-22 (WI-008 NOT RUN/BLOCKED).
- **Внешние блокеры:** отсутствие исходников `PDAWarm.dll`; необходимость
  актуального UE4SS для Steam 2.1.5; ожидание решения владельца по плану и
  доступу к игровым прогонам.

## Изменения объёма/весов

- 2026-12-22: первичная фиксация блоков и весов (100 баллов) для нового
  проекта; обоснование — в `quality/WORK_PROGRESS.md`.
