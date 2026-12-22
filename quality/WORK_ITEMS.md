# Пооперационный учёт работ / Work items — PDA Ready — Early PDA Initialization

Дата: 2026-12-22. Связанные документы: `quality/WORK_PROGRESS.md` (блоки/веса),
`quality/TEST_MATRIX.md` (результаты), `quality/DEFECT_REGISTER.md`.

| ID | Блок | Вес (баллы) | Заработано | Статус | Описание/цель | Доказательство | Критерий завершения | Ответственный |
|---|---|---:|---:|---|---|---|---|---|
| PDA-WI-001 | B1 | 5 | 5 | DONE | Создать отдельный GitHub-репозиторий, структуру, AGENTS.md (правила проекта), README RU/EN, CHANGELOG, THIRD_PARTY_NOTICES, quality-каркас, baseline 1.1 | Репозиторий `1Hels/PDA-Ready-Early-PDA-Initialization`, коммит `ef1072aea8b98d5cf3db976357a9e03ab60e5d64`, тег `baseline-1.1` | Репозиторий создан, `main`/`dev/1.2` запушены, файлы доступны | AI-разработчик |
| PDA-WI-002 | B1 | 5 | 5 | DONE | Настроить CI (`.github/workflows/ci.yml`): baseline verify, package/Vortex layout, Lua mocks, гигиена; stage-artifact | CI [run 51112413207](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51112413207) — success на `ef1072a` | `offline-verify` зелёный на точном SHA; workflow и скрипты в репозитории | AI-разработчик |
| PDA-WI-003 | B2 | 10 | 10 | DONE | Аудит baseline 1.1: архив/SHA/структура/PE/Lua, инвентаризация версий 0.1–1.1, поиск исходников, анализ ESR-076, регистрация PDAR-001 + Issue, план 1.2, отчёт | `quality/results/2026-12-22-baseline-1.1-audit.md`, `quality/DEFECT_REGISTER.md`, [Issue #1](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/1) | Отчёт сохранён, Issue создан, план предложен | AI-разработчик |
| PDA-WI-004 | B3 | 20 | 0 | BLOCKED | Восстановить исходники `PDAWarm.dll` (вариант A — от владельца; вариант B — clean-room по контракту); собрать MSVC x64; профили GOG/Steam/2.1.5 | `source/README.md` | Исходники в `source/native/`, сборка/экспорты/маркер в CI, поведение сопоставлено с 1.1 | Владелец (решение/исходники) + AI-разработчик |
| PDA-WI-005 | B4 | 20 | 0 | NOT STARTED (ожидает приоритетов) | Исправить PDAR-001 и доработать Lua/контракт 1.2 (снижение нагрузки колбэков, защита типов API, команды/конфиг/UX, совместимость с актуальным UE4SS и патчем 2.1.5) | — | Негативный контроль 1.1 воспроизводит проблему; кандидат 1.2 проходит регрессию; код в `dev/1.2` | AI-разработчик |
| PDA-WI-006 | B5 | 5 | 5 | DONE | Офлайн-каркас baseline: `verify_baseline.py`, `package_runtime.py`, Lua mock suite (5 групп/38 проверок), CI workflow | Локальные прогоны 2026-12-22 (Python PASS; Lua 5.4.8 38/38) + CI run 51112413207 (success) | Все проверки зелёные на точном SHA | AI-разработчик |
| PDA-WI-007 | B5 | 10 | 0 | NOT STARTED | Расширенные регрессионные тесты 1.2: Lua-моки переходов состояний/команд, unit-тесты нативного автомата, сборка DLL в CI, проверка Source-архива | — | CI 1.2 зелёный, тесты покрывают исправление PDAR-001 | AI-разработчик |
| PDA-WI-008 | B6 | 20 | 0 | BLOCKED / NOT RUN | Реальная матрица GOG/Steam + актуальный UE4SS: Vortex install, PDAR-001 negative/positive, конфиги, команды, soak 2ч, backup/restore, память/производительность | `quality/TEST_MATRIX.md` | Требуемые строки матрицы GAME-PASS на точном SHA; отчёт в `quality/results/` | Владелец (доступ/окно) + AI-разработчик |
| PDA-WI-009 | B7 | 5 | 0 | NOT STARTED | Релизная упаковка 1.2 (Vortex ZIP + Source ZIP), документация RU/EN, независимая security-ревизия/waiver, prerelease и проверка публичных URL (200/размер/SHA256), локальные копии + `.url` | — | Ворота `quality/ACCEPTANCE.md` выполнены; одобрение владельца на stable/Nexus | Владелец (ревизия/одобрение) + AI-разработчик |
| **Итого** | | **100** | **25** | | | | | |

## Легенда и разделение статусов

- **Разработка (выполнено в этой итерации):** WI-001, WI-002, WI-003, WI-006.
- **Подготовка тестов:** офлайн-каркас (WI-006) выполнен и проверен в CI;
  расширенные тесты (WI-007) и реальные прогоны (WI-008) — впереди.
- **HOST-PASS:** офлайн/CI-проверки baseline (`ef1072a`, CI run 51112413207).
- **GAME-PASS:** ни одного на 2026-12-22 (WI-008 NOT RUN/BLOCKED).
- **Внешние блокеры:** отсутствие исходников `PDAWarm.dll`; необходимость
  актуального UE4SS для Steam 2.1.5; ожидание решения владельца по плану и
  доступу к игровым прогонам.

## Изменения объёма/весов

- 2026-12-22: первичная фиксация блоков и весов (100 баллов) для нового
  проекта; обоснование — в `quality/WORK_PROGRESS.md`. Изменений весов после
  первичной фиксации не было.
