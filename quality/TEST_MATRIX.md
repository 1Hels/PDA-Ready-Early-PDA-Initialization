# Матрица тестирования / Test matrix — PDA Ready — Early PDA Initialization

Статусы: `PASS`, `FAIL`, `REPRO`, `BLOCKED`, `NOT RUN`, `INVALID`, `SKIPPED`.
`HOST-PASS` — офлайн/CI-проверка (не заменяет игру). `GAME-PASS` — только
реальная игра на точном SHA/конфигурации. `BLOCKED`/`NOT RUN` не считаются
`PASS`. Результаты привязаны к коммиту/архиву/окружению.

## 1. Офлайн-, аудит- и CI-проверки

| ID | Проверка | Окружение/команда | Результат | Доказательство |
|---|---|---|---|---|
| OFF-001 | Проверка архива baseline 1.1 (размер, SHA256, 4 записи, корень `Stalker2/`) | 2026-12-22, локально | HOST-PASS | `quality/results/2026-12-22-baseline-1.1-audit.md` |
| OFF-002 | Проверка `runtime/1.1` и манифеста, PE32+ x64, 29 экспортов, маркеры | `python tools/verify_baseline.py` (локально + CI) | HOST-PASS | PASS локально 2026-12-22 и в CI run 51112413207 (`ef1072a`) |
| OFF-003 | Упаковка Vortex-ZIP 1.1, структура/детерминизм/стадия | `python tools/package_runtime.py ...` (локально + CI) | HOST-PASS | PASS; ZIP 22 295 байт, SHA256 `3814e2043e342d89217e08272fff0c87042aaaee6a1af8f1a90c00157a595f5d`, stage 4 файла; CI run 51112413207 |
| OFF-004 | Lua-тесты на моках UE4SS (конфиг/старт/хуки/команды/снимок) | `lua5.4 tests/lua/run_tests.lua` (локально Lua 5.4.8 + CI `lua5.4`) | HOST-PASS | 38 passed / 0 failed (локально 2026-12-22 и CI run 51112413207) |
| OFF-005 | Инвентаризация архивов 0.1–1.1 и SHA256 | 2026-12-22, локально | HOST-PASS | `quality/results/2026-12-22-baseline-1.1-audit.md` |
| OFF-006 | Поиск исходников `PDAWarm.dll` на диске | 2026-12-22, локально | FAIL/BLOCKED (исходники не найдены) | `source/README.md` |
| OFF-007 | GitHub Actions CI `offline-verify` на точном SHA | push/PR | HOST-PASS | [run 51112413207](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51112413207) — success, `ef1072a` (2026-12-22) |
| OFF-007b | CI на отчётном SHA `dev/1.2` | push/PR | HOST-PASS | [run 51113050399](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51113050399) — success, `7648ddbe76c3a8d25db1ed022128326f631c3f78` (docs-only изменения) |
| OFF-009 | workflow_dispatch `package`: artifact = содержимое стадии (Vortex-ZIP) | `workflow_dispatch` run 51113074901, скачивание через API | HOST-PASS | artifact id 17569843991 `PDA-Ready-Early-PDA-Initialization-1.1-stage`, 22 657 байт, SHA256 `790ba64b84936e00a90ec3c2937140b5299c94dd3fd8fdf33d45fad156e2778f`; корень `Stalker2/`, 4 файла; job success |
| OFF-008 | Расширенные Lua-тесты 1.2 / unit-тесты нативного автомата / сборка DLL | CI после восстановления исходников | NOT RUN | план P0-1/P1-2 |

## 2. Снимок окружения (2026-12-22, read-only)

| Компонент | Наблюдение |
|---|---|
| GOG-установка | `D:\Program Files (x86)\STALKER 2 Heart of Chornobyl`; `Stalker2-Win64-Shipping.exe` 174 852 656 байт, 2026-10-26; `goggame-1529799785.info` buildId `60150937492953411`; версия игры 2.1.0 (по ESR-076) |
| Steam-установка | `D:\SteamLibrary\steamapps\common\S.T.A.L.K.E.R. 2 Heart of Chornobyl`; `Stalker2-Win64-Shipping.exe` 174 631 888 байт, 2026-12-21 23:28; appmanifest buildid `27465765`; патч 2.1.5 (по README фикса UE4SS) |
| UE4SS (обе установки) | `UE4SS.dll` 20 630 528 байт, 2026-10-26, SHA256 `c253d52bda795bc9f76181045d9182c5b5851697ea5cf8ddde552bf65c124c72` (v3.0.1 Beta #0 по ESR-076) |
| Steam `UE4SS.log` | повторяющиеся `Was unable to find AOB for 'ProcessLocalScriptFunction' via Lua script` (патч 2.1.5); Lua-моды могут не запускаться до обновления/исправления UE4SS |
| GOG `UE4SS.log` | последние записи 2026-12-22 12:14 — моды работают, ошибок AOB в хвосте нет (read-only просмотр) |
| Фикс UE4SS для 2.1.5 в Downloads | `UE4SS fix for game patch 2.1.5 3405 1.0.0 2026-12-22T00-49Z oEertexJ3.zip` (2025 байт, SHA256 `f788816b743d482ac1696b46e0571e4cfb25e6ad6e6438fdf90703cf2d8f60e2`); **не применялся**; сторонний, требует решения владельца |
| Инструменты | Git 2.56.1, Python 3.15.0 (локально) / 3.12 (CI), MSVC BuildTools `cl.exe` 14.44/14.51 + Windows SDK 10.0.22/26/28, `lua5.4` в CI (ubuntu-latest) |

## 3. Реальная игровая матрица

### 3.1 Внешние данные ESR-076 (GOG 2.1.0, UE4SS 3.0.1 Beta #0, read-only)

| ID | Платформа/игра/UE4SS | Профиль/сценарий | Длительность | Результат | Примечание |
|---|---|---|---|---|---|
| EXT-01 | GOG 2.1.0 / UE4SS 3.0.1 Beta #0 | `NoTutorialTab, PDAShadow, RIP, ZoneMessages, ZoneRanking` (T2) | до падения | **REPRO/FAIL** (crash 75.282 с) | `ACCESS_VIOLATION`, верхний кадр `UE4SS.dll`, 31 кадр UE4SS |
| EXT-02 | GOG 2.1.0 / UE4SS 3.0.1 | `NoTutorialTab, PDAShadow` (T3) | до падения | **REPRO/FAIL** (crash 426.412 с) | `ACCESS_VIOLATION` в `UE4SS.dll`; перед падением `Ref was not function` |
| EXT-03 | GOG 2.1.0 / UE4SS 3.0.1 | `NoTutorialTab, PDAShadow` (T6) | 720 с | SURVIVED, но ошибки | множественные `Ref was not function` и `PDA-LIFE SNAPSHOT_ERROR ... main.lua:27` |
| EXT-04 | GOG 2.1.0 / UE4SS 3.0.1 | `PDAShadow` один (T5) | 720 с | survived 720.012 с, без ошибок | изолированный мод не падал |
| EXT-05 | GOG 2.1.0 / UE4SS 3.0.1 | все моды, кроме `NoTutorialTab`; `PDAShadow` включён (2ч soak) | до падения | **REPRO/FAIL** (crash 356.064 с) | `main.lua:493: attempt to call a table value (for iterator 'for iterator')`, `lua_pcall returned LUA_ERRRUN` |
| EXT-06 | GOG 2.1.0 / UE4SS 3.0.1 | 100/101 без `PDAShadow` (BT17 ASI), R2 | 7200 с | PASS (reduced profile) | 0 ошибок UE4SS; контроль, не GAME-PASS |
| EXT-07 | GOG 2.1.0 / UE4SS 3.0.1 | `NoTutorialTab`+`PDAShadow` 720 с (T6) и T4 (только NoTutorialTab) | 720 с | T4 survived без ошибок | подтверждает вклад связки с PDAShadow |

### 3.2 Собственные реальные прогоны (этот репозиторий)

| ID | Платформа/версия | UE4SS (SHA256) | Профиль/конфиг | Сценарий/длительность | Статус | Доказательство |
|---|---|---|---|---|---|---|
| G-001 | GOG 2.1.0 | c253d5... (3.0.1 Beta #0) | baseline 1.1 + NoTutorialTab (негативный контроль PDAR-001) | загрузка + soak до 2ч | NOT RUN | требуется план/доступ к игре |
| G-002 | GOG 2.1.0 | c253d5... | baseline 1.1 изолированно | 2ч soak | NOT RUN | — |
| G-003 | GOG 2.1.0 | c253d5... | 1.2 кандидат (после исправления) + полный профиль | smoke + 2ч soak | BLOCKED | исходники/план не согласованы |
| G-201 | Steam 2.1.1 (истор.) | c253d5... | baseline 1.1 | — | NOT RUN (версия обновлена до 2.1.5) | — |
| G-202 | Steam 2.1.5 (build 27465765) | требуется актуальный/исправленный UE4SS | любой Lua-мод | загрузка | BLOCKED | текущий `UE4SS.log`: AOB `ProcessLocalScriptFunction` не найден |
| G-301 | GOG 2.1.5 (если выйдет) | актуальный | — | — | BLOCKED | GOG-установка пока 2.1.0 |
| G-401 | GOG/Steam | актуальный | Vortex install/deploy, `enabled.txt` | установка | NOT RUN | — |
| G-402 | GOG/Steam | актуальный | `AutoShadow=0/1`, `ShadowSeconds=3/5`, `Diagnostics=0/1` | матрица конфигов | NOT RUN | — |
| G-403 | GOG/Steam | актуальный | `PDAShadowTest`, `PDAShadowTest5`, `PDAShadowAbort` | команды | NOT RUN | — |
| G-404 | GOG и Steam | актуальный | полный профиль с `NoTutorialTab` и др. | 2ч+ soak | NOT RUN | — |
| G-405 | GOG и Steam | актуальный | backup/restore сохранений/конфигов/`mods.txt`/runtime; сбой/восстановление | чек-лист | NOT RUN | — |
| G-406 | GOG/Steam | актуальный | память/производительность без параллельного рендера | замеры | NOT RUN | — |

> Важно: внешние результаты EXT-01…EXT-07 взяты из read-only отчёта
> ExpSystemRanks (ESR-076) и не являются `GAME-PASS` этого репозитория; они
> используются как исходные данные для PDAR-001 до собственного
> воспроизведения.

## 4. Журнал обновлений матрицы

- 2026-12-22: добавлены OFF-007b (CI на `7648ddb`, run 51113050399) и OFF-009
  (workflow_dispatch run 51113074901, artifact id 17569843991 проверен —
  корень `Stalker2/`, 4 файла).
- 2026-12-22: создана матрица; OFF-001…OFF-007 зафиксированы (OFF-001/005 —
  аудит; OFF-002/003/004/007 — HOST-PASS локально и в CI run 51112413207 на
  `ef1072a`; OFF-006 — BLOCKED: исходники не найдены; OFF-008 — NOT RUN);
  снимок окружения и внешние данные ESR-076 внесены; собственные игровые
  прогоны — NOT RUN/BLOCKED.
