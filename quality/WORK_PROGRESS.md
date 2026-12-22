# Прогресс работ / Work progress — PDA Ready — Early PDA Initialization

Оценка прогресса — инженерная оценка трудоёмкости по фиксированным блокам, не
измеренные часы, не вероятность безошибочной работы и не разрешение на выпуск.
`BLOCKED`/`NOT RUN`/`SKIPPED` не засчитываются как `PASS`. Зелёный повтор без
нового результата не повышает процент.

**Дата:** 2026-12-22
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветки:** `main` — базовая фиксация (`ef1072aea8b98d5cf3db976357a9e03ab60e5d64`,
тег `baseline-1.1`); `dev/1.2` — рабочая ветка (от `main`).
**Проверенные SHA:**
- `ef1072aea8b98d5cf3db976357a9e03ab60e5d64` — baseline/документы/CI-каркас;
  CI [run 51112413207](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51112413207) — success.
- `7648ddbe76c3a8d25db1ed022128326f631c3f78` — заполненные отчётные поля
  (docs-only, код/baseline/тесты без изменений); CI push
  [run 51113050399](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51113050399) — success;
  workflow_dispatch
  [run 51113074901](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51113074901) — success,
  artifact `PDA-Ready-Early-PDA-Initialization-1.1-stage` (id 17569843991,
  22 657 байт, SHA256 `790ba64b84936e00a90ec3c2937140b5299c94dd3fd8fdf33d45fad156e2778f`)
  скачан и проверен: в корне ZIP `Stalker2/...` (4 файла), готов к Vortex.
Последующие коммиты в `dev/1.2` на этой итерации — только документация.
**Текущий взвешенный прогресс:** **25% (25/100 баллов)**
**Стадия:** 1–2 из 7 (базовая фиксация/аудит завершены, этап 3 «восстановление
исходников `PDAWarm.dll`» — BLOCKED до решения владельца)
**Рекомендуемый уровень размышлений:** high

## Фиксированные блоки и веса (цель — допуск кандидата 1.2 к боевому тесту и релизу)

| Блок | Вес | Обоснование |
|---|---:|---|
| B1. Управление проектом, репозиторий, нормативная база, CI-каркас | 10 | Новый репозиторий, правила, структура, README/лицензии, quality-документы, CI |
| B2. Аудит baseline 1.1, воспроизведение PDAR-001, инвентаризация исходников/окружения | 10 | Проверка архива/хэшей/PE/Lua, инвентаризация 0.1–1.1, поиск исходников, регистрация дефекта и Issue, план |
| B3. Восстановление/чистовая реализация `PDAWarm.dll`, сборка, профили EXE | 20 | Ключевой нативный компонент; без него нельзя исправить профиль и причину падений |
| B4. Доработка Lua/контракта 1.2 (PDAR-001, устойчивость, команды, конфиг) | 20 | Исправления main.lua и взаимодействия с нативным модулем |
| B5. Офлайн-тесты и CI-верификация (моки UE4SS, native unit-тесты, verifier, package/audit) | 15 | Регрессия без игры; текущий baseline-каркас — часть блока |
| B6. Реальная игровая матрица GOG/Steam + актуальный UE4SS (backup/restore, soak, метрики) | 20 | GAME-PASS и проверка PDAR-001 на реальной игре |
| B7. Релизная упаковка, документация RU/EN, независимая ревизия, prerelease/проверка ассетов | 5 | Финальная поставка и проверка публичных ссылок |
| **Итого** | **100** | |

## Начисленные баллы

| Блок | Вес | Заработано | Основание |
|---|---:|---:|---|
| B1 | 10 | 10 | Репозиторий/структура/документы/quality-каркас (5, PDA-WI-001) + CI-каркас (5, PDA-WI-002, зелёный CI run 51112413207 на `ef1072a`) |
| B2 | 10 | 10 | Аудит baseline 1.1, инвентаризация архивов 0.1–1.1, поиск исходников, PDAR-001 + Issue #1, отчёт и план (PDA-WI-003) |
| B3 | 20 | 0 | BLOCKED: исходники `PDAWarm.dll` отсутствуют на диске; нужно решение владельца |
| B4 | 20 | 0 | NOT STARTED: ожидает согласования приоритетов/плана |
| B5 | 15 | 5 | Baseline verifier + package tool + Lua mock suite (38 проверок, Lua 5.4.8/CI `lua5.4`) + CI (PDA-WI-006); расширенные тесты 1.2 и native tests (10) — NOT STARTED |
| B6 | 20 | 0 | BLOCKED/NOT RUN: реальная игра не запускалась; Steam 2.1.5 требует актуального UE4SS |
| B7 | 5 | 0 | NOT STARTED: prerelease/ревизия/одобрение владельца |
| **Итого** | **100** | **25** | **25%** |

## Журнал (append-only)

### 2026-12-22 — Итерация 1: базовая фиксация, аудит, план

- **ID задач:** PDA-WI-001 (5), PDA-WI-002 (5), PDA-WI-003 (10), PDA-WI-006 (5)
  — см. `quality/WORK_ITEMS.md`.
- **Ожидаемое поведение:** сохранённый baseline 1.1 воспроизводим по SHA;
  репозиторий и quality-журнал созданы; известный дефект зарегистрирован в
  реестре и Issue; исходники проверены на наличие; план 1.2 предложен
  владельцу; runtime-код не изменяется.
- **Разрешённые изменения:** документация, структура репозитория, read-only
  проверки, CI/утилиты проверки и Lua-тесты на моках; `runtime/1.1` и
  `baseline/1.1` — только фиксация исходных байтов.
- **Критерий проверки:** `verify_baseline.py`, `package_runtime.py`, Lua-тесты
  и GitHub Actions CI зелёные на точном SHA; PDAR-001 в реестре и Issue;
  отчёт `quality/results/2026-12-22-baseline-1.1-audit.md`.
- **Результаты:**
  - Архив 1.1 проверен: 22 334 байта, SHA256
    `ab5956d8de8d9540579300a12ad2d3f05539c838c255ed1a34c612be4db6e0c7`, 4 записи
    с корнем `Stalker2/`, хэши файлов совпали (`main.lua` 12c8c2e3…, `PDAWarm.dll`
    2fee4e84…, `ShadowConfig.txt` 59ccda8a…, `enabled.txt` e3b0c442…);
    `PDAWarm.dll` — PE32+ x64, 29 экспортов, 3 импорта DLL, маркеры
    `PDA_SHADOW 1.1RC1 ` / `PROFILE_SELECTED_GOG` / `PROFILE_SELECTED_STEAM`.
  - Инвентаризированы архивы 0.1–1.1 (22 шт.); 1.0↔1.1 `main.lua` отличается
    только 3 версионными строками; `PDAWarm.dll` изменён (26 624→27 648 байт).
  - Исходники `PDAWarm.dll` на диске не найдены (подробный перечень областей
    поиска — в отчёте и `source/README.md`); зафиксировано как BLOCKED.
  - Изучен read-only отчёт ESR-076 (ExpSystemRanks, не изменялся); зарегистрирован
    **PDAR-001** (P1, REPRO, OPEN) и создан GitHub Issue
    [#1](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/1).
  - Локально: `verify_baseline.py` — PASS; `package_runtime.py` — PASS
    (Vortex-ZIP 22 295 байт, SHA256 `3814e2043e342d89217e08272fff0c87042aaaee6a1af8f1a90c00157a595f5d`,
    stage 4 файла, корень `Stalker2/`); Lua 5.4.8 (собран локально из
    официального исходника lua.org) `tests/lua/run_tests.lua` — **38 passed,
    0 failed**.
  - GitHub: создан публичный репозиторий `1Hels/PDA-Ready-Early-PDA-Initialization`;
    коммит `ef1072aea8b98d5cf3db976357a9e03ab60e5d64` на `main`, тег
    `baseline-1.1`; CI
    [run 51112413207](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51112413207)
    — успех (baseline verify, package/stage validation, `lua5.4` тесты, hygiene);
    ветка `dev/1.2` создана и запушена.
  - Отчётные поля зафиксированы коммитом
    `7648ddbe76c3a8d25db1ed022128326f631c3f78` в `dev/1.2`: CI push
    [run 51113050399](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51113050399)
    — success; workflow_dispatch
    [run 51113074901](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51113074901)
    — success (job `Package staged Vortex contents (manual)` + `offline-verify`);
    artifact `PDA-Ready-Early-PDA-Initialization-1.1-stage` (id 17569843991)
    скачан и проверен: 22 657 байт, SHA256
    `790ba64b84936e00a90ec3c2937140b5299c94dd3fd8fdf33d45fad156e2778f`,
    внутри только `Stalker2/...` (4 файла мода), т.е. artifact сам является
    устанавливаемым Vortex-ZIP.
  - Снимок окружения: GOG 2.1.0 (exe 174 852 656 байт, buildId 60150937492953411),
    Steam 2.1.5 (exe 174 631 888 байт, buildid 27465765); в обеих установках
    `UE4SS.dll` SHA256 `c253d52b…bf65c124c72` (3.0.1 Beta #0); в Steam `UE4SS.log`
    ошибки AOB `ProcessLocalScriptFunction`. Сторонний фикс 2.1.5 в `Downloads`
    (SHA256 `f788816b…60e2`) не применялся.
  - Баллы: было 0/100 → стало **25/100 (25%)**: B1 10/10, B2 10/10, B5 5/15.
- **Блокеры:** исходники `PDAWarm.dll` отсутствуют; реальные игровые прогоны не
  выполнялись (нужно решение владельца по плану/доступу); Steam 2.1.5 — ошибки
  AOB в текущем UE4SS (нужен актуальный/исправленный UE4SS); независимая
  security-ревизия — `SKIPPED до новых распоряжений владельца`.
- **Следующая контрольная точка:** решение владельца по исходникам (A/B/C) и
  приоритетам; затем старт P0-1 (исходники/сборка) и P0-2 (негативный контроль
  PDAR-001, исправление Lua/нативного модуля).

## Что не засчитано

- Steam/GOG реальные прогоны — NOT RUN/BLOCKED (0 баллов B6).
- Восстановление исходников/PDAWarm — BLOCKED (0 баллов B3).
- Расширенные тесты 1.2/native tests — NOT STARTED (10 баллов B5 не начислены).
- Независимая security-ревизия — SKIPPED (входит в B7, не засчитана).
- Стабильный релиз/Nexus — NOT APPROVED.
