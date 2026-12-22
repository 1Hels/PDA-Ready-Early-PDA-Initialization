# Прогресс работ / Work progress — PDA Ready — Early PDA Initialization

Оценка прогресса — инженерная оценка трудоёмкости по фиксированным блокам, не
измеренные часы, не вероятность безошибочной работы и не разрешение на выпуск.
`BLOCKED`/`NOT RUN`/`SKIPPED` не засчитываются как `PASS`. Зелёный повтор без
нового результата не повышает процент.

**Дата:** 2026-12-22 (итерация 2)
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветки:** `main` — базовая фиксация/отчётность (`4dfb1aa`); `dev/1.2` — рабочая
ветка, текущий **HEAD `b569d62019facf2b2f5768d27a3ecd9c280c4633`**.
**Проверенные SHA и CI:**
- `ef1072aea8b98d5cf3db976357a9e03ab60e5d64` — baseline 1.1, CI run 51112413207 success.
- `7648ddbe76c3a8d25db1ed022128326f631c3f78` — отчётные поля, CI run 51113050399 success.
- `4dfb1aa2b1f3683127f70a227bb7a61fce82cebb` — CI run 51113349728 / 51113356302 success.
- `f726c3c73f396ebbc9e0f83d87770d92e2a4b905` — первая сборка native core, CI run 51121445633 success.
- **`b569d62019facf2b2f5768d27a3ecd9c280c4633`** — исправлены PE-заголовки/чтение
  chunk0; CI push [run 51127721023](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51127721023)
  success (`offline-verify` + `native-build`); workflow_dispatch
  [run 51127876356](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51127876356)
  success (artifacts ASI/UE4SS 1.2 Alpha 1 собраны и проверены).
**Текущий взвешенный прогресс:** **44% (44/100 баллов)**
**Стадия:** 2/7 завершены полностью; этап 3/7 «единое нативное ядро + ASI/UE4SS»
выполнен частично (исходники, сборка, discovery/layout/loader smoke в GOG;
полный теневой сценарий в игре ещё не проверен).
**Рекомендуемый уровень размышлений:** high

## Фиксированные блоки и веса (цель — допуск кандидата 1.2 к боевому тесту и релизу)

| Блок | Вес | Обоснование |
|---|---:|---|
| B1. Управление проектом, репозиторий, нормативная база, CI-каркас | 10 | Новый репозиторий, правила, структура, README/лицензии, quality-документы, CI |
| B2. Аудит baseline 1.1, воспроизведение PDAR-001, инвентаризация исходников/окружения | 10 | Проверка архива/хэшей/PE/Lua, инвентаризация 0.1–1.1, поиск исходников, регистрация дефекта и Issue, план |
| B3. Восстановление/чистовая реализация `PDAWarm.dll`/единого ядра, сборка, профили EXE | 20 | Ключевой нативный компонент; без него нельзя исправить профиль и причину падений |
| B4. Доработка Lua/контракта 1.2 (PDAR-001, устойчивость, команды, конфиг) | 20 | Исправления Lua/контракта и взаимодействия с нативным модулем |
| B5. Офлайн-тесты и CI-верификация (моки UE4SS, native unit-тесты, verifier, package/audit) | 15 | Регрессия без игры; текущий baseline-каркас — часть блока |
| B6. Реальная игровая матрица GOG/Steam + актуальный UE4SS (backup/restore, soak, метрики) | 20 | GAME-PASS и проверка PDAR-001 на реальной игре |
| B7. Релизная упаковка, документация RU/EN, независимая ревизия, prerelease/проверка ассетов | 5 | Финальная поставка и проверка публичных ссылок |
| **Итого** | **100** | |

## Начисленные баллы

| Блок | Вес | Заработано | Основание |
|---|---:|---:|---|
| B1 | 10 | 10 | Репозиторий/структура/документы/quality-каркас (5) + CI-каркас (5), CI green на всех этапах |
| B2 | 10 | 10 | Аудит baseline 1.1, инвентаризация, поиск исходников на диске и GitHub, PDAR-001 + Issue #1, отчёт и план |
| B3 | 20 | 8 | Clean-room `PDANativeCore.dll` + тонкие ASI/UE4SS загрузчики + динамическое discovery без hash-гейта + CI-сборка/verify (PDA-WI-004a, 8); полный теневой сценарий в игре и доводка (PDA-WI-004b, 12) — NOT DONE |
| B4 | 20 | 2 | Тонкий `main.lua` без Lua-логики + перенос конфига/планировщика в ядро (PDA-WI-005a, 2); PDAR-001 root cause/fix, команды, полная валидация (PDA-WI-005b, 18) — NOT DONE |
| B5 | 15 | 10 | Baseline verifier/package/Lua mocks (5, WI-006) + 46 host policy/pattern tests, native CI build, `verify_native_build.py`, 45 Lua tests (5, WI-007a); расширенные negative/state-machine/game-regression тесты (5, WI-007b) — NOT DONE |
| B6 | 20 | 4 | GOG 2.1.0 hidden-desktop smoke **discovery/layout/config/loader** для UE4SS и ASI на CI-артефакте `b569d62` с проверенным восстановлением (4, WI-008a); полный shadow/prewarm, PDAR-001 regression, soak, Steam (16, WI-008b) — NOT DONE |
| B7 | 5 | 0 | NOT STARTED: prerelease/независимая ревизия/одобрение владельца |
| **Итого** | **100** | **44** | **44%** |

## Журнал (append-only)

### 2026-12-22 — Итерация 1: базовая фиксация, аудит, план

- **ID задач:** PDA-WI-001 (5), PDA-WI-002 (5), PDA-WI-003 (10), PDA-WI-006 (5).
- **Результаты:** baseline 1.1 проверен (SHA256 `ab5956d8…`), исходники на диске
  не найдены, PDAR-001 зарегистрирован (+Issue #1), PDAR-минимальный CI и 38
  Lua-тестов зелёные; создан репозиторий и quality-журнал. Баллы: 0 → **25/100**.
  Подробности — `quality/results/2026-12-22-baseline-1.1-audit.md`.

### 2026-12-22 — Итерация 2: решения владельца, единое нативное ядро, CI и GOG smoke

- **ID задач:** PDA-WI-004a (8), PDA-WI-005a (2), PDA-WI-007a (5), PDA-WI-008a (4)
  — см. `quality/WORK_ITEMS.md`. Ожидаемое поведение: единое нативное ядро для
  ASI и UE4SS, динамическое разрешение без привязки к SHA256 EXE, сборка в CI,
  безопасный game-smoke discovery/layout с восстановлением окружения; runtime
  1.1 не изменяется.
- **Поиск исходников на GitHub владельца:** проверены все доступные репозитории
  (включая private), все ветки/теги, рекурсивные деревья, code/commit search,
  gists — исходников `PDAWarm.dll` нет; зафиксировано в `source/README.md`.
  По согласованному P0-1 начат вариант B (clean-room).
- **Реализовано (коммиты `870a01a`, `f726c3c`, `b569d62`):**
  - `source/native/pda_core.c` — `PDANativeCore.dll` 1.2 Alpha 1: динамическое
    разрешение `GameEngine::Tick`, `FName::ToString`, `ProcessEvent` (→
    `GUObjectArray`), `GMalloc`, функции PDA-вида по PE-паттернам; проверка
    layout/кода/владения; сканирование объектов и reflection-поиск свойств
    (`Pawn`, `OpenViews`); планировщик game-thread через временную подмену слота
    vtable Tick с восстановлением; автомат вставки в OpenViews (слот 1,
    count 1→2→1, CAS + verify, fail-closed конфликты); конфиг 3/5/0-1/0-1.
  - Тонкие загрузчики: `PDAReadyASI.asi` (импорт `PDA_StartWithEdition(1)`) и
    `PDABootstrap.dll` (`luaopen_PDABootstrap`, `PDA_StartWithEdition(2)`) +
    `ue4ss_main.lua` (только `require "PDABootstrap"`, без Lua-логики).
  - `source/native/build.sh` (clang/lld, `/nodefaultlib`), `verify_native_build.py`,
    46 host-проверок `tests/test_policy.c`, 45 Lua-проверок, CI job `native-build`.
- **Проверки (точный SHA `b569d62019facf2b2f5768d27a3ecd9c280c4633`):**
  - CI push [51127721023](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51127721023)
    — success (offline-verify, native-build). CI dispatch
    [51127876356](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51127876356)
    — success; артефакты: `PDA-Ready-1.2-Alpha1-UE4SS-stage` (id 17577345487, ZIP
    23 378 байт, SHA256 `8a0f2b8264aaa81871a97f70322ab3696976229e4e399b07e69c3e4ba906cea2`),
    `PDA-Ready-1.2-Alpha1-ASI-stage` (id 17576498561, ZIP 22 296 байт, SHA256
    `73f07569efd944d9d234ebbaddd8dcef6076cf2404c713bfe97307a0bdbb1bf5`).
    Внутри: `PDANativeCore.dll` 40 960 байт SHA256
    `91015f5a81f17f5d363a016c5181afd10c3fc6c7b632e696eee38ee184f37d63`
    (идентичен в обеих редакциях), `PDAReadyASI.asi` 3 072 байт
    `6c29573c…`, `PDABootstrap.dll` 3 584 байт `a9b08dca…`, `main.lua` 388 байт
    `a852cc9e…`, конфиг 162 байта `b6469512…`.
  - `python tools/verify_native_build.py` — PASS (PE x64, экспорты/импорты,
    маркер `PDA Native Core 1.2 Alpha 1`, отсутствие `BCrypt`/hash-гейта,
    точные layout стадий с корнем `Stalker2/`).
  - Host policy tests — 46 проверок, 0 ошибок; Lua tests — 45/45 PASS.
  - Статическая проверка PE-паттернов на реальных EXE (read-only): GOG 2.1.0
    (`TICK=0x68FEEE`, `FNAME=0x1FDCD42`, `PROCESS_EVENT=0x207F260`,
    `GMALLOC=0x9FEB640`, `VIEWFN=0x316BB80`, `GUOBJECTARRAY=0xA0EE900`) и
    Steam 2.1.5 (`0x6A7BCA`, `0x204D520`, `0x212C7B8`,
    `0x9FBE700`, `0x2FC619A`) — уникальные совпадения/цели.
  - **GOG 2.1.0 hidden-desktop UE4SS smoke (AutoShadow=0, CI-артефакт `b569d62`) —
    PASS:** `PDA_ADAPTER=UE4SS`, все RVA разрешены, `PDA_DISCOVERY_OK`,
    `LAYOUT_OBJECT_ARRAY_OK`, `SHADOW_CONFIG auto=false seconds=3 diagnostics=false`,
    `PDA_READY`, `PDA_AUTO_DISABLED`; игра без крашей; восстановление проверено:
    SaveGames не изменены, `S2AE.cfg` hash не изменён, `mods.txt`/`UE4SS.log`
    восстановлены, лишних файлов/процессов нет.
  - **GOG 2.1.0 hidden-desktop ASI smoke (AutoShadow=0, CI-артефакт `b569d62`) —
    PASS:** `PDA_ADAPTER=ASI`, те же RVA, `LAYOUT_OBJECT_ARRAY_OK`,
    `PDA_CONFIG_FILE=PDAShadowConfig.txt`, `PDA_READY`, `PDA_AUTO_DISABLED`;
    окружение восстановлено полностью.
  - **Steam 2.1.5 hidden-desktop smoke:** попытка с временно применённым фиксом
    UE4SS 2.1.5 (Nexus 3405, локальный ZIP SHA256 `f788816b…60e2`) —
    UE4SS не дошёл до загрузки Lua-модов в hidden-desktop (останов на ранней
    инициализации; та же особенность, что зафиксирована в ESR-072 для Steam);
    `PDAReady.log` не создан. Результат: `BLOCKED`/`NOT RUN` для Steam;
    окружение восстановлено (сигнатуры/`mods.txt`/`UE4SS.log` возвращены,
    лишних файлов/процессов нет). Видимый Steam-прогон требует отдельного
    согласования владельца.
- **Не выполнено/блокеры:** полный теневой сценарий (`AutoShadow=1`: вызов
  `fn(manager,10)`, вставка/восстановление OpenViews) в игре не проверялся;
  PDAR-001 не воспроизведён и не исправлен; команды `PDAShadowTest*`/
  `PDAShadowAbort` не возвращены; Steam 2.1.5 game-проверка заблокирована
  hidden-desktop/UE4SS (нужен видимый прогон/иная схема); независимая
  security-ревизия — `SKIPPED до новых распоряжений владельца`.
- **Баллы:** было 25/100 → стало **44/100 (+19)**: B3 +8, B4 +2, B5 +5, B6 +4.
- **Следующая контрольная точка:** контролируемый GOG-прогон `AutoShadow=1` на
  одноразовом сохранении с резервной копией (проверить `PDA_PREWARM_OK`,
  `SHADOW_ACTIVE`, `SHADOW_RESTORED`, отсутствие конфликтов/крашей), исправления
  по логу, затем негативный/позитивный контроль PDAR-001 и Steam-матрица.

## Что не засчитано

- Полный функциональный теневой сценарий в игре и PDAR-001 regression — NOT RUN
  (0 баллов B3-2/B4-2/B6-2).
- Steam 2.1.5 реальный прогон — BLOCKED hidden-desktop/UE4SS (0 баллов).
- Команды консоли 1.2 — NOT RESTORED.
- Независимая security-ревизия — SKIPPED (входит в B7, не засчитана).
- Стабильный релиз/Nexus/prerelease — NOT PUBLISHED (только внутренние CI
  artifacts; публичный релиз 1.2 не выпускался).
