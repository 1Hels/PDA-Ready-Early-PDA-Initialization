# Прогресс работ / Work progress — PDA Ready — Early PDA Initialization

Оценка прогресса — инженерная оценка трудоёмкости по фиксированным блокам, не
измеренные часы, не вероятность безошибочной работы и не разрешение на выпуск.
`BLOCKED`/`NOT RUN`/`SKIPPED` не засчитываются как `PASS`. Зелёный повтор без
нового результата не повышает процент.

**Дата:** 2026-12-24 (итерация 23)
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветки:** `main` — базовая фиксация/отчётность (`b12c729`); `dev/1.2` — рабочая
ветка, актуальный dev-runtime-код **1.2 Alpha 2**
**`cc53fc742aa80017a68f3f98fc503bbba4311280`** (runtime `6626732` + fix
`30c0a61` + fix `cc53fc7`; включает `de3b6ba`, `17a37bf`, `5f875f3`,
`a626406`, `2bf5cd2`, `173ef9f`, `3aca70d`), протокол очереди агентов
`9e1d5ca`, затем отчётные docs-коммиты; `3aca70d` остаётся runtime последнего
опубликованного test candidate.
**Опубликованный исправленный тестовый prerelease:** `v1.2-alpha1-test3-3aca70d`
(annotated tag → `88cc696`; **test candidate, not final release**; GitHub
prerelease id `496143394`; уникальный combo-маркер `PDAReadyComboMarker.pak`
0 Б). Предыдущие `v1.2-alpha1-test-3aca70d` (scripts-установщик терял ядро) и
`v1.2-alpha1-test2-3aca70d` (общий маркер конфликтовал с ESR Bridge) сохранены
как история и заменены test3.
**Проверенные SHA и CI:**
- `ef1072aea8b98d5cf3db976357a9e03ab60e5d64` — baseline 1.1, CI run 51112413207 success.
- `7648ddbe76c3a8d25db1ed022128326f631c3f78` — отчётные поля, CI run 51113050399 success.
- `4dfb1aa2b1f3683127f70a227bb7a61fce82cebb` — CI run 51113349728 / 51113356302 success.
- `f726c3c73f396ebbc9e0f83d87770d92e2a4b905` — первая сборка native core, CI run 51121445633 success.
- `b569d62019facf2b2f5768d27a3ecd9c280c4633` — PE-заголовки/chunk0; CI push
  [51127721023](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51127721023),
  dispatch [51127876356](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51127876356)
  success.
- **`e650438866dc0ca29ed5326e907aafdf578df67a`** — нативная предзагрузка
  `W_PDABookView_C` через reflection+ProcessEvent и исправление `OpenViews`;
  CI push [run 51158200283](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51158200283)
  success; workflow_dispatch
  [run 51158223745](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51158223745)
  success (артефакты ASI/UE4SS 1.2 Alpha 1 проверены).
- **`05e7f44a825e64973f77127a440ec3ef7570cc85`** — правило DeskDive MCP в
  `AGENTS.md`; CI push
  [51165029590](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51165029590)
  success.
- **`17a37bff4d65f9a222513cc0b89f2d5a742f2a29`** — команды
  `PDAShadowTest*`/`PDAShadowAbort` через тонкий UE4SS-мост и экспорты ядра,
  `Diagnostics=1`, политика команд (73 host, 56 Lua); CI push
  [51166987695](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51166987695)
  success; dispatch
  [51167222477](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51167222477)
  success (UE4SS ZIP 32 429 байт `d6500d9f…`, ASI ZIP 30 725 байт `f9171902…`).
- **`de3b6bac83959f87c6193813a20e1402746cd76c`** — устойчивость планировщика
  Tick (PDAR-002); CI push
  [51172263600](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51172263600)
  success; dispatch
  [51172492123](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51172492123)
  success (UE4SS ZIP 32 625 байт `8bf2227b…` artifact 17593929503, ASI ZIP
  30 921 байт `f5ba6bb0…` artifact 17595628066; `PDANativeCore.dll` 59 904
  байт `74940dc6…`).
- **`5f875f3cbcdf7eb380d610fb667d8df7da76de60`** — безопасная диагностика
  жизненного цикла `W_PDABookView_C`/`OpenViews` при `Diagnostics=1`
  (`PDA_DIAG_VIEW`, `PDA_DIAG_OPENVIEWS`, без хранения UObject-ссылок);
  CI push [51294565844](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51294565844)
  success; dispatch [51294821482](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51294821482)
  success (73 host, 56 Lua, native verify PASS; UE4SS ZIP 34 643 байта
  `cd455364…`, ASI ZIP 32 939 байт `b2719e35…`, `PDANativeCore.dll` 65 024
  байта `92e9a312…`).
- **`9e1d5cab8857ee7c1b2761b33b053ac6bb3eaea1`** — протокол меж-агентной
  очереди тестов в `AGENTS.md`/`docs/TESTING.md`; CI
  [51299062174](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51299062174)
  success.
- **`6bc501f1b138ef27c3e8d69c14ef0faa275797dc`** — отчёт/quality итерации 6
  (чистый 2ч+ soak, диагностика видов, очередь агентов); CI
  [51311712856](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51311712856)
  success.
- **`083cd8f`** — первичный независимый D04 AI-отчёт (Muse Ember 1.1, FAIL /
  NEEDS CORRECTION на `5f875f3`), промт ревизора, регистрация PDAR-003…012.
- **`a626406be3fb40aae4ed4415c1c348d951ada1dd`** — исправления D04 (path bounds,
  дедлайн `SH_ACTIVE`, inflight/quarantine, verified-write, безопасные логи,
  граница чанков, строгий Lua-путь, пины Actions); CI push 51330940695 и
  dispatch 51331250305 success (89 host / 59 Lua / verify PASS; UE4SS ZIP
  39 640 Б `8abb8df2…`, ASI ZIP 37 900 Б `dd56fa56…`, `PDANativeCore.dll`
  76 800 Б `193e0505…`); повторная ревизия — PASS WITH CONDITIONS; GOG hidden
  цикл G-106d PASS.
- **`2bf5cd2b0abbbd0d8ce8e51f9be71eb4ded95d1d`** — N-01/N-02, atomics для
  `names_ok`, исправление реального Lua-пути UE4SS (`package.searchpath`),
  отказ от голого имени DLL; CI push 51348160694 и dispatch 51348399448 success
  (89 host / 61 Lua / verify PASS; UE4SS ZIP 39 775 Б `99bdb7c0…`, ASI ZIP
  37 894 Б `0f3e07b4…`, `PDANativeCore.dll` 76 800 Б `d1c74f5f…`); дельта-ревизия
  D04 — PASS WITH CONDITIONS (P0/P1/P2 нет); GOG hidden G-106e PASS, G-106e-neg
  fail-closed PASS; окружение восстановлено.
- **`3aca70ddd99ad750b351f345b2ef7dad11cdd492`** — PDAR-018/019/020 (слоты
  лога под `log_slot_lock` + idle-reuse; строгий абсолютный/dot-free
  Lua-путь + 6 negative-тестов; ASM-проверки SSP трёх TU + PE-верификатор
  33/1/2); CI push 51551636305 / dispatch 51551851855 success (89 host,
  71 Lua, verify PASS; ASI ZIP `6ff0a343…`, UE4SS ZIP `dac89e2e…`, core
  `790a64ab…`); финальная дельта-ревизия Muse Ember 1.1 — PASS WITH
  CONDITIONS; GOG hidden G-108a/b PASS; GOG hidden soak G-108c (owner-approved
  early stop, 4496,1 с) PASS; Steam 2.1.5 visible 15-мин G-202k PASS
  (100-модовый Steam-профиль, ручной ввод владельца); docs-коммиты `e598173`
  (CI 51569984008), `4d8c864` (CI 51577111450), `002242e`
  (CI 51582469295), `c1c6eb6` (CI 51582767560), Issue #1 закрыт 2026-12-24.
- **`v1.2-alpha1-test-3aca70d`** — тестовый prerelease для Vortex:
  runtime-артефакты `3aca70d` (ASI ZIP 32 788 Б `6ff0a343…`, UE4SS ZIP
  35 005 Б `dac89e2e…`), Source ZIP `ca586b10…` (413 323 Б, `git archive`
  `c1c6eb6`), SHA256SUMS, notices; `verify_native_build.py` PASS; GitHub
  prerelease id `496084951` (prerelease=true, test candidate, not final
  release), 5 публичных URL проверены без авторизации (HTTP 200,
  размер/SHA256 совпали); локальные копии + `.url` в Downloads и D storage;
  предыдущая папка `2bf5cd2` не изменялась; стабильный релиз/Nexus не
  публиковались.
**Текущий взвешенный прогресс:** **79% (79/100 баллов)**
**Стадия:** 3/7; полностью завершены 2/7. `PDAR-018/019/020` и `PDAR-001`
закрыты по решению/waiver владельца, B6 20/20. **PDAR-021** (Vortex-упаковка
test1 не разворачивала `PDANativeCore.dll`): исправлена упаковка; test3
`v1.2-alpha1-test3-3aca70d` с уникальным combo-маркером
`PDAReadyComboMarker.pak` (без конфликта с ESR-ZoneRanking-Bridge) опубликован
и проверен по публичным URL, но 2 балла B7 за упаковку/prerelease временно
приостановлены до подтверждения владельцем в GOG; B7 1/5. Незакрытые веса —
B3 15/20, B4 10/20, B5 13/15, B7 1/5; остаётся повторная GOG-проверка
владельца (удалить test1/test2, установить test3) и его вердикт, финальные
ворота и явное одобрение стабильного релиза/Nexus. Стабильный релиз и Nexus не
публиковались; опубликованы только тестовые prerelease (действующий — test3).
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
| B3 | 20 | 15 | Clean-room `PDANativeCore.dll` + тонкие ASI/UE4SS загрузчики + динамическое discovery без hash-гейта + CI-сборка/verify (PDA-WI-004a, 8); нативная предзагрузка класса и полный теневой цикл GOG 3 с на ASI+UE4SS и 5 с на UE4SS на CI-артефакте `e650438`, negative conflict guard и восстановление окружения (PDA-WI-004b, 6/12); +1: устойчивость планировщика Tick (`de3b6ba`, PDAR-002, CI+game G-104d/e); Steam/ASI-полный/остальные negative (5) — NOT DONE |
| B4 | 20 | 10 | Тонкий `main.lua` без Lua-логики + перенос конфига/планировщика в ядро (PDA-WI-005a, 2); +5 (PDA-WI-005b, 5/18): команды `PDAShadowTest*`/`PDAShadowAbort` через нативные экспорты и тонкий UE4SS-мост, `Diagnostics=1`, отказы/abort/one-attempt, game PASS G-104a–e; итерация 6: +3 (WI-005b 8/18): чистый 2ч+ soak PDAR-001 на GOG full-local профиле (`de3b6ba`, G-106a) и безопасная диагностика жизненного цикла `W_PDABookView_C`/`OpenViews` (`5f875f3`, G-106b); PDAR-001 root cause/Steam/исходный 101-модовый профиль/финальная валидация (10) — NOT DONE |
| B5 | 15 | 13 | Baseline verifier/package/Lua mocks (5, WI-006) + 47 host/45 Lua/native CI verify (5, WI-007a); +3 (WI-007b, 3/5): 73 host-проверки (политика команд/abort/отказов), 56 Lua-проверок (мост/API/символы), маркеры verifier, игровой regression/soak harness создан и применён; финализация harness в репо/полная матрица (2) — NOT DONE |
| B6 | 20 | 20 | GOG 2.1.0 hidden-desktop smoke discovery/layout/config/loader ASI+UE4SS (`b569d62`, 4, WI-008a); `AutoShadow=1` `e650438` (3 с ASI+UE4SS, 5 с UE4SS, negative conflict, 5/16, WI-008b); +4 после итерации 4–5: GOG hidden `17a37bf`/`de3b6ba` команды+Diagnostics (G-104a–e), `AutoShadow=1`+Diag на `de3b6ba`, полный локальный профиль 540 с negative 1.1 / positive 1.2 (G-105a/b, PDAR-001 OPEN), выборочная матрица конфигов ASI/UE4SS и `PDA_PREWARM_DEFER` (G-104f–j, полный профиль) и короткие CSV-метрики (частично загрязнены); итерация 6: +3 (WI-008b 12/16) — чистый 2ч+ soak PDAR-001 (`de3b6ba`, G-106a): 7200,5 с, 1360 CSV-сэмплов, 0 ошибок/крашей, `other_stalker_seen=false`, и 30-мин диагностический прогон `5f875f3` (G-106b): 25 открытий, `NEW=1`, `GONE=0`; остаётся 3: Steam ASI/видимый полный цикл, исходный 101-модовый профиль ESR-076, чистые метрики/финальный soak; +1 (итерация 9): полная GOG-hidden 16-комбинационная матрица на `2bf5cd2` — 16/16 PASS, окружения восстановлены; +1 (итерация 10): финальный 2ч+ soak на `2bf5cd2` (G-106o) — 7200,2 с, 1349 CSV-сэмплов, полный цикл в загруженном мире, 0 ошибок/крашей, окружение восстановлено; +1 (итерация 19): Steam 2.1.5 visible 15-мин G-202k PASS на `3aca70d` (100-модовый Steam-профиль владельца с ключевыми модами инцидента, ручной ввод владельца, полный цикл, 0 ошибок, окружение восстановлено) — `PDA-WI-008b` 16/16; `PDAR-001` CLOSED по решению/waiver владельца (исходный GOG 101-профиль/негативный REPRO 1.1 не воспроизводились — ограничение); полная 16-матрица/производительность/Steam ASI — owner waiver, не измерялись |
| B7 | 5 | 1 | Независимая D04-ревизия (Muse Ember 1.1, read-only) проведена; отчёт `5f875f3` FAIL→`a626406` PASS WITH CONDITIONS→`2bf5cd2` PASS WITH CONDITIONS→финальная дельта `173ef9f..3aca70d` PASS WITH CONDITIONS; **отчёты и условия приняты владельцем 2026-12-24: ограниченный waiver P3 PDAR-011/015/016, затем PDAR-018/019/020 CLOSED; PDAR-001 CLOSED по решению/waiver владельца**; CI apt-пакеты запинены, Lua-ветка fallback покрыта тестами (63 Lua PASS, CI 51527179114 success); GOG G-108a/b/c и Steam G-202k PASS; +1 B7. Итерация 20: упаковка/prerelease test1 (`+2 B7`) → итерация 21: **PDAR-021** (Vortex определял UE4SS ZIP как scripts, не разворачивал `PDANativeCore.dll`; G-202l FAIL, не native crash) — эти 2 балла B7 **приостановлены** до подтверждения исправленной установки владельцем; исправленная упаковка (`tools/package_native_vortex.py`, combo-маркер) и новый prerelease `v1.2-alpha1-test2-3aca70d` опубликованы, публичные URL проверены; остаются повторная GOG-проверка владельца/вердикт, финальные ворота и явное одобрение стабильного релиза/Nexus — NOT DONE |
| **Итого** | **100** | **79** | **79%** (инженерная оценка; было 68, ранее 81 до приостановки 2 B7) |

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

### 2026-12-22 — Итерация 3: нативная предзагрузка класса PDA, теневой цикл AutoShadow=1

- **ID задач:** `PDA-WI-004b` (B3, +6 из 12), `PDA-WI-008b` (B6, +5 из 16);
  см. `quality/WORK_ITEMS.md`, отчёт
  `quality/results/2026-12-22-iteration-3-shadow-prewarm.md`.
- **Ожидаемое поведение:** перед `fn(manager,10)` нативно загрузить
  `W_PDABookView_C` (без Lua/UE4SS API), получить валидный вид, вставить его в
  `UIManagerEx.OpenViews` на 3/5 с, восстановить исходный массив и не изменить
  окружение; при любых несоответствиях — fail-closed.
- **Реализовано (`e650438866dc0ca29ed5326e907aafdf578df67a`):**
  - паттерн `FName::FName(const wchar_t*)` с маскированием первых 16 байт
    пролога (hook UE4SS), round-trip проверка FName через `FName::ToString`;
  - поиск UFunction в GUObjectArray, проверка владельца/CDO (template-flags
    через `object_identity_ok`), валидация flags/ParmsSize/ReturnValueOffset/
    имён и размеров параметров;
  - цепочка `ProcessEvent`: `GetAssetRegistry` →
    `GetAssetByObjectPath("/Game/.../W_PDABookView.W_PDABookView_C", false)` →
    `GetAsset(FAssetData)` → проверенный `W_PDABookView_C` → `fn(manager,10)` с
    до 20 повторов по 100 мс;
  - пустой `OpenViews` (`count=0, capacity=0`) — валидный `hud_not_ready`, не
    `invalid_array`; ожидание HUD до 120 с с повтором 250 мс;
  - 47-я host-проверка (`test_policy.c`), маркеры reflection/asset в
    `verify_native_build.py`, обновлён `source/native/README.md`.
- **Причины/наблюдения:** UE4SS-хук в прологе `FName::FName` (первые 14 байт);
  CDO/template-flags `0x31` у `AssetRegistryHelpers`/`AssetRegistryImpl`;
  `GetAsset` для blueprint-ассета возвращал null, рабочий путь — generated class
  `_C` (как в 1.1); пустой TArray нельзя считать повреждённым; в hidden-desktop
  без ввода HUD/OpenViews не регистрируется (ядро fail-closed ждёт/таймаутит),
  harness подаёт `P,P,Esc,Esc` до старта окна; удержание ввода в окне дало
  `SHADOW_CONFLICT_DURING_WINDOW_EXIT_GAME`/`PDA_CONFLICT_DISABLED` (guard
  сработал, игра жива, окружение восстановлено).
- **Проверки (точный SHA `e650438`):**
  - CI push [51158200283](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51158200283) —
    success (`offline-verify`: Lua 45/45; `native-build`: host 47/47, clang/lld,
    verify PASS). Dispatch
    [51158223745](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51158223745) —
    success; артефакты: UE4SS ZIP 29 745 байт SHA256
    `e02e72337730ec42ecae4706ef13be4d9f05a90f5859b64bd14110ad6ea7dbb7`, ASI ZIP
    28 663 байт SHA256
    `7de42988d96f25d6f2a3b5b09cd8c8ae8b71929e01135b22765ed05c49bd5393`;
    `PDANativeCore.dll` 54 272 байт SHA256
    `8ba895fae358513e82901463e55a94f5b0d47df4f122e98855cff4801cec94c4`
    (одинаков в ASI/UE4SS); стадии с корнем `Stalker2/`.
  - Статическая проверка FName-паттерна (read-only): GOG 2.1.0 `0x1FDBD2E`,
    Steam 2.1.5 `0x204C670`, по одному уникальному совпадению; runtime
    round-trip `FName -> ToString` для 7 имён/пути — PASS.
  - GOG 2.1.0 hidden-desktop, CI-артефакт `e650438`, реальная игра:
    - UE4SS `AutoShadow=1, ShadowSeconds=3` — **PASS**: `PDA_ASSET_REGISTRY_OK`,
      `PDA_ASSET_PATH_OK`, `PDA_ASSET_LOADED`, `CALL_RETURN` (non-null),
      `PDA_PREWARM_OK`, `SHADOW_BEGIN_3000MS`, `SHADOW_MODE_BACKGROUND`,
      `SHADOW_OPEN_MEMBER`, `PDA_SHADOW_ACTIVE`, `SHADOW_RESTORED reason=closed`,
      `PDA_SHADOW_DONE`; окружение восстановлено (`Leftovers=[]`, `GameAlive=false`).
    - ASI `AutoShadow=1, ShadowSeconds=3` — **PASS**: та же цепочка,
      `PDA_ADAPTER=ASI`, `PDA_CONFIG_FILE=PDAShadowConfig.txt`; восстановлено.
    - UE4SS `AutoShadow=1, ShadowSeconds=5` — **PASS** (чистый прогон после
      остановки ввода до окна): `SHADOW_BEGIN_5000MS` → `PDA_SHADOW_ACTIVE` →
      `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; восстановлено.
    - Негативный ввод во время 5-секундного окна — **PASS (fail-closed)**:
      `SHADOW_CONFLICT_DURING_WINDOW_EXIT_GAME`, `PDA_CONFLICT_DISABLED`, без
      дальнейших записей; восстановлено.
    - Hidden-desktop без ввода — `OpenViews` пуст >120 с, `PDA_SHADOW_DEFER
      hud_not_ready` → `PDA_SHADOW_TIMEOUT` без записи; для скрытого harness
      нужна имитация ввода (как в прежних soak-прогонах).
  - Локальные копии проверенных ZIP и `.url`-ярлыки:
    `Downloads/PDA-Ready-1.2-Alpha1-e650438/` (внутренние CI-артефакты, не релиз).
- **Не выполнено/блокеры:** PDAR-001 negative/positive regression (`NOT RUN`,
  OPEN/P1), команды `PDAShadowTest*`/`PDAShadowAbort` (`NOT RUN`), Steam 2.1.5
  (`BLOCKED` hidden-desktop/UE4SS, нужен видимый прогон/решение владельца),
  soak 2ч+ и метрики, `Diagnostics=1`/полная матрица `AutoShadow=0/1`,
  `ShadowSeconds=3/5` на всех комбинациях, независимая security-ревизия
  (`SKIPPED до новых распоряжений владельца`), релиз/Nexus не публиковались.
- **Баллы:** было 44/100 → стало **55/100 (+11)**: B3 +6 (14/20), B6 +5 (9/20).
- **Следующая контрольная точка:** зелёный CI отчётного docs-коммита с
  обновлённым `verify_native_build.py`; затем PDAR-001 regression, возврат
  команд 1.2, soak/метрики, Steam-прогон по согласованию.

### 2026-12-23 — Итерация 4: DeskDive, команды, Diagnostics=1, устойчивость планировщика, PDAR-001

- **ID задач:** `PDA-WI-004b` (+1), `PDA-WI-005b` (+5), `PDA-WI-007b` (+3),
  `PDA-WI-008b` (+3); подтверждение/учёт — `quality/WORK_ITEMS.md`, отчёт
  `quality/results/2026-12-23-iteration-4-deskdive-commands-diagnostics.md`.
- **Ожидаемое поведение:** видимые игровые проверки — через DeskDive MCP
  (правило в `AGENTS.md`); команды 1.2 `PDAShadowTest`/`PDAShadowTest5`/
  `PDAShadowAbort` возвращены без Lua-логики автомата; `Diagnostics=1` даёт
  периодические `PDA_DIAG`; транзиентный отказ планировщика не приводит к
  ложному отказу prewarm; окружение после каждого теста восстанавливается.
- **Реализовано:**
  - `05e7f44` — раздел DeskDive MCP в `AGENTS.md` (CI 51165029590 success).
  - `17a37bf` — экспорты `PDA_LuaShadowTest3/5`/`PDA_LuaShadowAbort` без Lua
    API, тонкий мост `ue4ss_main.lua` через `package.loadlib` +
    `RegisterConsoleCommandHandler`; политика команд в `pda_policy.*`; ручной
    запуск 3/5 с при `AutoShadow=0`, abort `prewindow`/`active`
    (`SHADOW_RESTORED reason=manual_abort`), `controller_used`, `SHADOW_ABORT_IDLE`;
    `PDA_DIAG` раз в 5 с; 73 host / 56 Lua; маркеры verifier.
  - `de3b6ba` — PDAR-002: `find_tick_slot` без `code_page` break, 5 попыток
    поиска, `schedule_job=-1` для отказа планировщика, `PDA_PREWARM_DEFER
    schedule_reject`/повтор до 30 с; диагностика `PDA_TICK_SLOT_REJECT count/last`.
- **DeskDive:** видимый прогон GOG 2.1.0/UE4SS на `e650438` стартовал и дошёл до
  `PDA_READY`/`PDA_REFLECTION_NAMES_OK`, но DeskDive ушёл в `paused`
  (`physical_takeover`); пауза не обходилась, игра остановлена, окружение
  восстановлено. Это ограничение видимого теста, не PASS.
- **Проверки (GOG 2.1.0, UE4SS 3.0.1 Beta #0, hidden-desktop):**
  - `17a37bf` (UE4SS ZIP 32 429 байт `d6500d9f…`): G-104a `AutoShadow=0,
    Diagnostics=1`, `PDAShadowTest` 3 с — PASS (`SHADOW_QUEUED seconds=3` →
    `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` → `SHADOW_RESTORED reason=closed` →
    `PDA_SHADOW_DONE`, `PDA_DIAG` 21); G-104b `PDAShadowTest5`+`PDAShadowAbort`
    — PASS (`SHADOW_BEGIN_5000MS`, `SHADOW_ABORT_REQUESTED`,
    `SHADOW_RESTORED reason=manual_abort`, `PDA_SHADOW_ABORTED`,
    `controller_used`, `SHADOW_ABORT_IDLE`, `PDA_DIAG` 32); G-104c
    `AutoShadow=1, Diagnostics=1` — PASS (`PDA_DIAG` 26).
  - `17a37bf` G-104c2 — FAIL/REPRO PDAR-002 (`PDA_TICK_SLOT_REJECT` →
    `PDA_PREWARM_REJECT`, цикл не запущен); Issue #2 создан/закрыт после
    проверки фикса.
  - `de3b6ba` (UE4SS ZIP 32 625 байт `8bf2227b…`): G-104d `AutoShadow=1,
    ShadowSeconds=3, Diagnostics=1` + `PDAShadowTest`/`PDAShadowAbort` после
    цикла — PASS (`PDA_PREWARM_OK`, `SHADOW_BEGIN_3000MS`, `SHADOW_RESTORED
    reason=closed`, `PDA_SHADOW_DONE`, `controller_used`, `SHADOW_ABORT_IDLE`,
    `PDA_DIAG` 29); G-104e `AutoShadow=0`, `PDAShadowTest5`+`PDAShadowAbort` —
    PASS (`PDA_PREWARM_OK`, `SHADOW_BEGIN_5000MS`, `SHADOW_ABORT_REQUESTED`,
    `SHADOW_RESTORED reason=manual_abort`, `PDA_SHADOW_ABORTED`,
    `controller_used`, `SHADOW_ABORT_IDLE`, `PDA_DIAG` 35); 0 ошибок Lua/AOB,
    во всех прогонах окружение восстановлено (`Leftovers=[]`, `GameAlive=false`).
  - **PDAR-001:** G-105a baseline 1.1 (полный локальный 13-модовый профиль с
    `NoTutorialTab`, 540 с) — survived без ошибок Lua/UE4SS/CrashContext, 1 цикл
    `SHADOW_CLOSED_RESTORED`; внешний REPRO ESR-076 на этом профиле не
    воспроизведён. G-105b `de3b6ba` (тот же профиль, `Diagnostics=1`, 540 с) —
    PASS: 540,1 с, процесс жив; `PDA_READY`→`PDA_PREWARM_OK`→`SHADOW_BEGIN_3000MS`→`PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`; `PDA_DIAG` 102; 0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`; 0 новых CrashContext; два транзиентных `PDA_TICK_SLOT_REJECT count=0 last=255` в `SHADOW_WAIT_START` пережиты повтором (следующий повтор через 250 мс нашёл слот); окружение восстановлено. Это короткий 540-секундный позитивный контроль, не 2ч+ soak. PDAR-001 остаётся OPEN/P1; 2ч+ soak, Steam и исходный
    101-модовый профиль не выполнены.
- **Баллы:** было 55/100 → стало **67/100 (+12)**: B3 +1, B4 +5, B5 +3, B6 +3;
  веса не менялись.
- **Блокеры/не засчитано:** 2ч+ soak/полные метрики/производительность,
  Steam 2.1.5 (hidden-desktop/UE4SS + нужен видимый прогон), полная матрица
  `AutoShadow=0/1 × ShadowSeconds=3/5 × Diagnostics=0/1` (ASI/UE4SS),
  независимая security-ревизия — `SKIPPED до новых распоряжений владельца`,
  релиз/Nexus/prerelease не публиковались. DeskDive видимые проверки требуют
  сеанса без `physical_takeover`.

### 2026-12-23 — Итерация 5: матрица ASI/UE4SS на `de3b6ba`, подтверждение `PDA_PREWARM_DEFER`, блокер 2ч soak

- **ID задач:** `PDA-WI-008b` (+1, B6 9/16); подтверждение `PDA-WI-004b`/
  `PDA-WI-005b`; отчёт
  `quality/results/2026-12-23-iteration-5-matrix-resilience.md`.
- **Указание владельца:** DeskDive сегодня не использовать; проверки — старой
  скрытой схемой через скрипты. Runtime-код не изменялся (`de3b6ba`).
- **Проверки (GOG 2.1.0, UE4SS 3.0.1 Beta #0, hidden-desktop, артефакты
  `de3b6ba`, полный локальный 13-модовый профиль):**
  - G-104f UE4SS `AutoShadow=1, ShadowSeconds=5, Diagnostics=0`: **PASS**;
    `AUTO_QUEUED` → `PDA_TICK_SLOT_REJECT count=0 last=255` →
    **`PDA_PREWARM_DEFER schedule_reject`** → `PDA_PREWARM_OK` →
    `SHADOW_BEGIN_5000MS` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED
    reason=closed` → `PDA_SHADOW_DONE`; `PDA_DIAG` 0, 0 ошибок; 174,2 с.
    Это первое игровое подтверждение именно ветки исправления PDAR-002.
  - G-104g ASI `AutoShadow=1, ShadowSeconds=5, Diagnostics=1`: **PASS**
    (`PDA_ADAPTER=ASI`, `PDA_DIAG` 23, цикл closed, 0 ошибок; 119,7 с).
  - G-104h ASI `AutoShadow=1, ShadowSeconds=3, Diagnostics=0`: **PASS**
    (`PDA_ADAPTER=ASI`, `PDA_DIAG` 0, 11 транзиентных `PDA_TICK_SLOT_REJECT`
    пережиты повтором, 0 `PDA_PREWARM_REJECT`; 167,3 с).
  - G-104i UE4SS и G-104j ASI `AutoShadow=0, ShadowSeconds=5, Diagnostics=1`
    (30 с после `PDA_READY`): **PASS (no-write smoke)** — `PDA_AUTO_DISABLED`,
    `PDA_PREWARM_OK=0`, `PDA_SHADOW_ACTIVE=0`, `PDA_DIAG` 7, 0 ошибок.
  - Во всех прогонах окружение восстановлено (`*Restored=true`,
    `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`); внешняя проверка
    после серии: 0 GOG-процессов, тестовых файлов/бэкапов нет, сохранения
    45 файлов/149 053 983 байта и 3/6 677 байт, `UE4SS.log` 112 663,
    `PDA-Shadow-1.1-RC1.log` 102 046. В summary матричного harness поле
    `GameAlive=true` было ложноположительным (гонка/остаточная запись CIM).
  - `other_stalker_seen=true` из-за параллельного `Stalker2-Win64-Shipping.exe`
    другой установки (`...-vanila for codex`, другой `UserDir`): метрики
    памяти/производительности G-104f/g/h/j помечены загрязнёнными/INVALID.
- **2ч+ soak:** NOT RUN — на 02:25 работал чужой Stalker2 (~8 ГБ private),
  свободной RAM было ~5,25 ГБ из 31,7 ГБ; запуск второго полного профиля
  одновременно нарушил бы чистоту метрик и создал риск OOM. G-105b 540 с
  остаётся в силе, но 7200 с не заменяет.
- **Матрица:** покрыты выборочно UE4SS `3/1`, `5/0`, `0/5/1` и ASI `5/1`,
  `3/0`, `0/5/1`; не все 16 комбинаций и не все сочетания `AutoShadow=0`.
- **Баллы:** 67/100 → **68/100 (+1)**: B6 +1 (WI-008b 9/16); веса не менялись.

### 2026-12-23 — Итерация 6: чистый 2ч+ soak, диагностика жизненного цикла КПК и очередь агентов

- **ID задач:** `PDA-WI-005b` (+3, B4 8/18), `PDA-WI-008b` (+3, B6 12/16);
  подтверждение `PDA-WI-004b`/`PDA-WI-007b`; отчёт
  `quality/results/2026-12-23-iteration-6-soak-and-view-lifecycle.md`.
- **Ожидаемое поведение:** длительная (≥2 ч) сессия GOG 2.1.0 с полным локальным
  13-модовым профилем без падений/Lua-ошибок/утечек; при `Diagnostics=1`
  безопасно (без удержания UObject-ссылок) фиксировать появление/исчезновение
  экземпляров `W_PDABookView_C` и состав `UIManagerEx.OpenViews`, чтобы
  определить, когда игра пересоздаёт КПК; меж-агентные запуски игры — строго
  через общий `turn.lock`.
- **Реализовано (`5f875f3`):** в `source/native/pda_core.c` при `Diagnostics=1`
  отслеживаются `CT_PDAVIEW` (`index:serial`) и `OpenViews`; пишутся
  `PDA_DIAG_VIEW event=NEW|OPEN|CLOSE|GONE id=… t_s=…` и
  `PDA_DIAG_OPENVIEWS count=… cap=… ids=… t_s=…` только при изменении состава;
  UObject-ссылки не сохраняются; при `Diagnostics=0` строк нет; логика теневого
  окна не менялась. Обновлены `source/native/README.md`, маркеры
  `tools/verify_native_build.py`; CI push 51294565844 и dispatch 51294821482 —
  success (73 host, 56 Lua, verify PASS); артефакты UE4SS ZIP 34 643 байта
  `cd455364…`, ASI ZIP 32 939 байт `b2719e35…`, `PDANativeCore.dll` 65 024
  байта `92e9a312…` (локально `Downloads/PDA-Ready-1.2-Alpha1-5f875f3/`).
- **Координация:** `9e1d5ca` закрепил в `AGENTS.md`/`docs/TESTING.md` протокол
  меж-агентной очереди `C:\Users\РусланПК\Documents\Stalker2-TestTurn\`
  (`TurnQueue.ps1`, `turn.lock`, `status.json`); все 9 игровых скриптов
  используют `Enter-Stalker2TestTurn`/`Exit-Stalker2TestTurn`; CI 51299062174
  success. DeskDive в итерации не использовался по указанию владельца.
- **Проверки (GOG 2.1.0, UE4SS 3.0.1 Beta #0, hidden-desktop):**
  - **G-106a (2ч+ soak, `de3b6ba`, UE4SS ZIP `8bf2227b…`): PASS.** Полный
    локальный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=1,
    ShadowSeconds=3, Diagnostics=1`: 7200,5 с после `PDA_READY` (7228,8 с
    всего), процесс жив; `PDA_READY`→`PDA_PREWARM_OK`→3
    `PDA_REFLECT_FUNCTION`→`PDA_CONTEXT_STABLE`→`SHADOW_BEGIN_3000MS`→
    `PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`; 1
    транзиентный `PDA_TICK_SLOT_REJECT count=0 last=255` пережит повтором, 0
    `PDA_PREWARM_REJECT`/конфликтов/таймаутов; `PDA_DIAG` 1432; `UE4SS.log`
    132 079 байт, 0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/
    `lua_pcall`/AOB/`ACCESS_VIOLATION`; 0 новых каталогов `Crashes`
    (перемещён только штатный `CrashReportClient.ini`); `other_stalker_seen=false`.
    CSV: 1360 сэмплов; private после загрузки 14 551 МБ (303 с) → 14 493 (601) →
    14 500 (1201) → 14 502 (2401) → 14 666 (3602) → 14 701 (4805) → 14 833
    (6002) → 14 906 (7200) МБ, пик 15 859; WS пик 17 504, финал 11 132 МБ;
    threads 189, handles 9105 (hidden idle, не производительность). Окружение
    восстановлено (`*Restored=true`, `RuntimeClean=true`, `Leftovers=[]`,
    `GameAlive=false`).
  - **G-106b (30 мин, `5f875f3`, UE4SS ZIP `cd455364…`, `AutoShadow=0,
    Diagnostics=1`, полный профиль): PASS (наблюдение).** 1800,4 с после ready;
    `PDA_AUTO_DISABLED`, 0 prewarm/shadow, `PDA_DIAG` 358; 0 ошибок Lua/AOB,
    0 новых каталогов `Crashes`; 26 циклов P-зондов (52 нажатия), первые 3
    нажатия пришлись на раннюю загрузку/HUD и не дали переходов; 49 переходов
    (25 `OPEN`, 24 `CLOSE`), **`NEW=1`, `GONE=0`**; `OpenViews` 55 строк
    (начальный снимок + 54 изменения), HUD-id не менялся; все 25 открытий
    использовали один и тот же экземпляр `W_PDABookView_C` (t=132…1788 с);
    окружение восстановлено. Ограничение: не проверялся длительный простой/GC
    без открытий, и первые зонды стартовали до готовности HUD/КПК.
- **PDAR-001:** остаётся OPEN/P1. Чистый 2ч+ soak GOG 2.1.0 на полном локальном
  профиле впервые выполнен; не закрыт из-за Steam 2.1.5, исходного
  101-модового профиля ESR-076, отсутствия REPRO на собственном негативном
  контроле 1.1 и выполнения soak на `de3b6ba` (диагностический `5f875f3`
  проверен 30 мин).
- **Баллы:** 68/100 → **74/100 (+6)**: B4 +3 (`PDA-WI-005b` 8/18), B6 +3
  (`PDA-WI-008b` 12/16); веса не менялись.
- **Следующая контрольная точка:** диагностический прогон с длительным
  простоем без открытий КПК (проверка пересоздания после GC/времени), Steam
  2.1.5 по решению владельца, завершение 16-комбинационной матрицы и финальный
  soak на финальном SHA.

### 2026-12-23 — Итерация 7: длительный простой 900 с и повторное открытие КПК

- **ID задач:** `PDA-WI-005b`, `PDA-WI-008b` (дополнительное доказательство;
  баллы не начислялись, 74/100 без изменения); отчёт
  `quality/results/2026-12-23-iteration-7-long-idle-view-lifecycle.md`.
- **Сценарий:** GOG 2.1.0, UE4SS 3.0.1, hidden-desktop, полный локальный
  13-модовый профиль + `PDALifecycleProbe`, `5f875f3` (UE4SS ZIP `cd455364…`),
  `AutoShadow=0, Diagnostics=1`, эксклюзивный `turn.lock`; wake
  `P,P,Esc,Esc`; 4 цикла открытия/закрытия КПК, 900,5 с без ввода, затем
  повторное открытие.
- **Результаты:** до простоя 4 цикла (4 OPEN/4 CLOSE, t_s=266…342) — один
  экземпляр `W_PDABookView_C`, `NEW=1`, `GONE=0`; во время 900,5 с простоя
  событий `W_PDABookView_C` нет (один кратковременный другой объект
  `OpenViews` на t_s=927→931, не КПК); после простоя тот же экземпляр снова
  открыт (`OPEN` t_s=1310) — пересоздания виджета нет. 0 ошибок Lua/AOB,
  0 новых каталогов `Crashes`, `other_stalker_seen=false`; 271 CSV-сэмпл;
  `PDA_DIAG` 282; окружение восстановлено (`*Restored=true`, `Leftovers=[]`).
- **Ограничения/открытые вопросы:** (1) предварительный запуск harness
  `…-134254` завершился `probe_fail` до готовности контроллера (3 нажатия P не
  дали вида; 168,1 с) — ошибка harness, исправлена ожиданием `live=1` и запасом
  попыток; (2) в рабочем прогоне `…-134722` после простоя закрытие КПК не
  подтвердилось за 5 нажатий P (~100 с), в конце зафиксировано `live=0
  stable=0`, harness завершился `phase=probe_fail` на 1438,5 с и восстановил
  окружение; причина (hidden-desktop ввод против занятости сканера/смены
  контекста) не локализована, это ограничение прогона, не подтверждённый
  дефект ESR-мода. (3) Смена карты/контекста не проверялась.
- **Баллы:** без изменения (74/100): новых ворот допуска не закрыто; PDAR-001
  остаётся OPEN/P1; Steam и исходный 101-модовый профиль не выполнены.

### 2026-12-23 — Итерация 8: независимая D04-ревизия, исправления безопасности, GOG-цикл `2bf5cd2` и видимый Steam (частично)

- **ID задач:** `PDA-WI-005b`, `PDA-WI-007b`, `PDA-WI-008b`, `PDA-WI-009`
  (D04-ревизия выполнена; баллы не начислялись, 74/100 без изменения); отчёт
  `quality/results/2026-12-23-iteration-8-d04-review-fixes-and-steam-visible.md`.
- **Новые артефакты/CI:** `a626406` — push 51330940695, dispatch 51331250305
  (89 host, 59 Lua, verify PASS; UE4SS ZIP 39 640 Б `8abb8df2…`, ASI ZIP
  37 900 Б `dd56fa56…`, `PDANativeCore.dll` 76 800 Б `193e0505…`);
  `2bf5cd2` — push 51348160694, dispatch 51348399448 (89 host, 61 Lua, verify
  PASS; UE4SS ZIP 39 775 Б `99bdb7c0…`, ASI ZIP 37 894 Б `0f3e07b4…`,
  `PDANativeCore.dll` 76 800 Б `d1c74f5f…`, `main.lua` 3 188 Б `2d7290d5…`).
  Локальные копии: `Downloads/PDA-Ready-1.2-Alpha1-a626406/` и
  `Downloads/PDA-Ready-1.2-Alpha1-2bf5cd2/`.
- **Независимая D04-ревизия (Muse Ember 1.1, read-only):**
  `5f875f3` — FAIL/NEEDS CORRECTION (P2 ×3 D04-01/02/03, P3 ×7, P0/P1 нет;
  `quality/results/2026-12-23-D04-ai-security-review.md`); `a626406` —
  PASS WITH CONDITIONS (P2 исправлены; N-01…N-03 P3;
  `...-a626406.md`); дельта `a626406..2bf5cd2` — PASS WITH CONDITIONS
  (N-01/N-02 fixed, N-03 частично, Lua fallback fixed; новых P0/P1/P2 нет;
  `...-2bf5cd2.md`). Отчёты закоммичены; PDAR-003…016 обновлены/добавлены,
  PDAR-017 (реальный регресс Lua-моста, Issue #3) зарегистрирован.
  D04 не закрыт и балл не начислен до принятия отчёта/условий владельцем.
- **GOG hidden-desktop:** G-106d (`a626406`, полный локальный профиль,
  `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`) — PASS, `cycle_done`,
  170,2 с (от ready 149,1 с), `PDA_PREWARM_OK`→`SHADOW_BEGIN_3000MS`→
  `PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`,
  1 транзиентный `PDA_TICK_SLOT_REJECT` пережит, 0 ошибок; `ue4ss_bridge_lines`
  пуст (регресс PDAR-017). G-106f (harness без wake) — `cycle_timeout` 300 с,
  ошибка harness, не продукт. G-106e-neg (`2bf5cd2`, старый wake-harness с
  лишними клавишами после prewarm) — fail-closed
  `SHADOW_CONFLICT_DURING_WINDOW_EXIT_GAME`/`PDA_CONFLICT_DISABLED`, окружение
  восстановлено. G-106e (`2bf5cd2`, wake-only harness) — **PASS**, `cycle_done`,
  174,3 с (от ready 153,7 с), 9 wake-раундов, `PDA_PREWARM_OK=1`→
  `SHADOW_BEGIN_3000MS`→`SHADOW_MODE_BACKGROUND`→`PDA_SHADOW_ACTIVE`→
  `SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`; `tick_slot_reject=0`,
  `conflict=0`, `timeout=0`, `PDA_DIAG` 30; три строки
  `[PDA] Native console command bridged` в реальном `UE4SS.log`; 0 ошибок
  Lua/AOB/`ACCESS_VIOLATION`; 33 CSV-сэмпла (private 14 646,1/пик 15 826,2 МБ;
  WS 20 333,0/пик 20 713,7 МБ); `other_stalker_seen=false`; окружение
  восстановлено (`*Restored=true`, `RuntimeClean=true`, `Leftovers=[]`).
- **Видимый Steam 2.1.5/DeskDive (G-202c) — PARTIAL/BLOCKED (не PASS):**
  временный фикс сигнатур 2.1.5 применён (затем восстановлен исходный),
  ядро дошло до `PDA_READY`, 3 `PDA_REFLECT_FUNCTION`, `PDA_CONTEXT_STABLE`,
  `PDA_PREWARM_OK`, но аргумент `-UserDir` был передан Steam двумя токенами
  (ошибка harness), игра осталась на титульном экране и HUD не появился;
  ядро корректно `PDA_SHADOW_DEFER hud_not_ready`→`PDA_SHADOW_TIMEOUT`;
  выявлен PDAR-017 (исправлен `2bf5cd2`, подтверждён G-106e); DeskDive-сессия
  переведена оператором в `paused` (`cause=operator`), локальный Confirm не
  обходился; процесс остановлен по таймауту 15 мин; окружение восстановлено
  (`RuntimeClean=true`, runtime/мод удалены, `UE4SS.log` 373 560 Б
  `626aaae8…`, `mods.txt` `ad2a4fd4…`, `S2AE.cfg` `bb0ec92e…`, `S2AE.log`
  `a0b281e1…`, сигнатуры исходные, `Saved` 219/219 файлов совпали с исходным
  манифестом; DeskDive MCP остановлен, `turn.lock` свободен). Нужен чистый
  видимый повтор с корректным `-UserDir` и локальным управлением.
- **Прямое выполнение команд в реальном UE4SS (G-106h, `2bf5cd2`):** PASS.
  G-106g — первый запуск старого harness без wake до prewarm: `timeout`
  (ошибка harness, не продукт), окружение восстановлено. G-106h
  (`pda_commands_test_auto_commands_20261223-171057`, изолированный профиль +
  `PDATestDriver`, GOG hidden): полный авто-цикл PASS; `PDATestOut.txt`:
  `DRIVER_LOADED`, `EXEC|PDAShadowTest`→`OK|...`→`DONE|...|ok=true|err=nil`,
  `EXEC|PDAShadowAbort`→`OK|...`→`DONE|...|ok=true|err=nil`; ядро
  `SHADOW_REFUSE controller_used`→`SHADOW_ABORT_IDLE`; 3 строки
  `Native console command bridged`, 0 ошибок Lua/AOB; окружение восстановлено,
  `turn.lock` освобождён. **PDAR-017 CLOSED, Issue #3 закрыт.**
- **Видимый Steam 2.1.5/DeskDive G-202d (`2bf5cd2`,
  `pda_steam_visible2_UE4SS_a1_s3_d1_20261223-171430`) — PARTIAL/BLOCKED (не
  PASS):** `-UserDir` передан одним аргументом; ядро `PDA_READY`, 3
  `PDA_REFLECT_FUNCTION`, 3 строки `Native console command bridged` (PDAR-017
  исправлен и в Steam), `PDA_CONTEXT_STABLE`, `AUTO_QUEUED`, `PDA_PREWARM_OK`;
  из-за ~5 мин на титульном экране без ввода — корректный fail-closed
  `PDA_SHADOW_DEFER hud_not_ready` → `PDA_SHADOW_TIMEOUT`; после `P` через
  DeskDive мир/HUD загрузились, но автопопытка уже была израсходована; полный
  теневой цикл не выполнен. Остановка после `DeskDive session_stop` + `stop`;
  окружение восстановлено (`EnvRestored=true`, 219/219 файлов манифеста,
  `RuntimeClean=true`, `Leftovers=[]`, оригинальные логи/сигнатуры). Нужен
  чистый повтор с prompt-нажатием сразу после старта.
- **Видимый Steam 2.1.5 / G-202e (`2bf5cd2`,
  `pda_steam_visible2_UE4SS_a1_s3_d1_20261223-172538`) — PASS (видимый цикл
  UE4SS):** `-UserDir` одним аргументом; `PDA_READY`, 3 `PDA_REFLECT_FUNCTION`,
  3 строки `Native console command bridged`, `PDA_CONTEXT_STABLE`, `AUTO_QUEUED`,
  `PDA_PREWARM_OK 378327:130988`; во время загрузки `PDA_SHADOW_DEFER
  hud_not_ready`, после загрузки мира/HUD (`live=1`, `PDA_DIAG_OPENVIEWS count=1
  cap=2 ids=293293:83164 t_s=151`) — `SHADOW_BEGIN_3000MS` →
  **`SHADOW_MODE_FOREGROUND`** → `SHADOW_OPEN_MEMBER` → `PDA_SHADOW_ACTIVE` →
  `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; 0 конфликтов/таймаутов;
  `UE4SS.log`: `ProcessLocalScriptFunction address` найден, 0 AOB/`Ref was not
  function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/`ACCESS_VIOLATION`;
  видимое одиночное `P` через DeskDive; `DeskDive session_stop` + остановка
  своего MCP `4276` до `stop`-файла; `EnvRestored=true`,
  `SavedOriginalUnchanged=true`, `RuntimeClean=true`, `Leftovers=[]` на момент
  cleanup; `turn.lock` освобождён 17:30:10. Временный фикс сигнатур 2.1.5
  восстановлен. Остаются Steam ASI, исходный 101-модовый профиль ESR-076,
  полная 16-комбинационная матрица и финальный soak. Примечание: после нашего
  cleanup (17:30:25) другой агент запустил Steam `Stalker2.exe` без `-UserDir`
  вне нашего слота — нужна последующая сверка/восстановление оригиналов из
  `workdir\backup` после его завершения.
- **Баллы:** **74/100 без изменения** (+0): D04-ревизия проведена, но отчёт и
  условия ещё не приняты владельцем; Steam ASI/101-профиль/полная матрица/
  финальный soak не закрыты; веса не менялись.
- **Блокеры/следующий шаг:** PDAR-001 OPEN/P1; Steam 2.1.5 полный видимый цикл,
  исходный 101-модовый профиль, полная 16-комбинационная матрица, финальный soak
  на `2bf5cd2`; D04 — принятие отчёта/условий владельцем (N-03 лог-лок,
  stack-protector waiver, traversal-ветка Lua fallback); Issue #3 — прямая
  проверка команды в реальном UE4SS.

## Что не засчитано

- PDAR-001 остаётся OPEN/P1: выполнен чистый 2ч+ soak GOG full-local профиля
  (`de3b6ba`, G-106a), но не выполнены Steam 2.1.5, исходный 101-модовый
  профиль ESR-076, воспроизведение/подтверждение root cause и финальная
  валидация на финальном SHA; соответствующие 10 баллов B4 и 4 балла B6
  не начислены.
- Steam 2.1.5 реальный прогон — BLOCKED hidden-desktop/UE4SS (0 баллов).
- Полная 16-комбинационная матрица конфигов/ASI, исходный 101-модовый профиль,
  чистые метрики производительности без параллельного рендера и финальный
  soak на финальном SHA — NOT RUN (остающиеся 2 балла B5, 4 балла B6).
- Независимая security-ревизия — SKIPPED до новых распоряжений владельца
  (входит в B7, не засчитана).
- Стабильный релиз/Nexus/prerelease — NOT PUBLISHED (только внутренние CI
  artifacts; публичный релиз 1.2 не выпускался).
- Пост-простойное закрытие КПК/`live=0` в G-106c и проверка смены
  карты/контекста — NOT VERIFIED; требуют отдельного короткого контроля и не
  засчитаны как PASS.

### Актуально на итерацию 8 (2026-12-23)

- **D04-ревизия:** проведена (Muse Ember 1.1) и повторно проверена на `a626406`
  и `2bf5cd2` (PASS WITH CONDITIONS; P0/P1/P2 нет), отчёты сохранены. Балл B7
  **не начислен**: требуется явное принятие отчёта/условий владельцем (N-03
  лог-лок P3, stack-protector waiver, traversal-ветка Lua fallback P3).
- **PDAR-001:** остаётся OPEN/P1; выполнены GOG 2ч+ soak (`de3b6ba`, G-106a),
  короткие чистые GOG-циклы `a626406`/`2bf5cd2` (G-106d/e) и видимый цикл Steam
  2.1.5/UE4SS `AutoShadow=1` (`2bf5cd2`, G-202e), но не выполнены Steam ASI,
  исходный 101-модовый профиль ESR-076, REPRO на негативном контроле 1.1 и
  soak на финальном `2bf5cd2`.
- **Steam 2.1.5:** G-202b — BLOCKED hidden-desktop; G-202c/G-202d — PARTIAL;
  **G-202e — видимый цикл AutoShadow=1 (UE4SS) PASS** с временным фиксом
  сигнатур 2.1.5 (исходный восстановлен), 0 ошибок Lua/AOB; остаются Steam ASI,
  исходный 101-модовый профиль, финальный soak и сверка/восстановление
  Steam-оригиналов после чужого запуска 17:30:25.
- **Остальные ворота:** полная 16-комбинационная матрица, Steam ASI/UE4SS soak,
  чистые метрики производительности, пост-простойное закрытие/смена контекста
  G-106c и финальный soak на `2bf5cd2` — NOT RUN/BLOCKED.
- **Внешний блокер на 17:40:** чужой `Stalker2.exe` PID 35500 / Shipping PID
  11796 (запущен 17:30:25 в Steam-установке без `-UserDir`, вне нашего слота;
  `OpenCode-ESR-Bridge`/`D:\ESR-ZBR-Test\zk_steam_ue4ss`) и чужой DeskDive MCP
  PID 32552 живы при `status.json=idle`; по регламенту чужие процессы не
  убиваются и игра не запускается. Наши Steam-оригиналы сохранены в backup
  G-202e (`...172538\backup`); сверка/восстановление и Steam ASI/остальные
  прогоны — после завершения чужого процесса и получения `turn.lock`.
  Подробности — `quality/results/2026-12-23-iteration-8-d04-review-fixes-and-steam-visible.md`.
- **TurnQueue v2 (19:20–19:55):** harness переведены на v2; приватный DeskDive
  требует изолированного HOME из-за `runtime.lock` общего MCP (слот-smoke PASS);
  Steam Saved-манифест восстановлен 219/219; видимый Steam ASI — G-202f
  (ошибка фокуса, env restored) и G-202g (фокус получен, core/prewarm есть,
  HUD/мир не подтверждены, `PDA_SHADOW_TIMEOUT`, env restored) — **PARTIAL/
  BLOCKED, не PASS**. Подробности — раздел 6 отчёта итерации 8.
- **Релиз/Nexus/prerelease:** не публиковались; только внутренние CI-артефакты и
  локальные проверенные копии `Downloads/PDA-Ready-1.2-Alpha1-2bf5cd2/` (перенесены в
  `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-2bf5cd2\`).
  Текущий взвешенный прогресс — **75/100 (75%)**; стадия 3/7, полностью
  завершены 2/7.

### 2026-12-24 — Итерация 9: полная 16-комбинационная матрица `2bf5cd2` (GOG hidden)

- **ID задач:** `PDA-WI-008b` (+1 балл B6: 13/16; итого **75/100**).
- **Матрица:** GOG 2.1.0 hidden-desktop, точный SHA `2bf5cd2b0abbbd0d8ce8e51f9be71eb4ded95d1d`;
  16/16 комбинаций PASS: ASI/UE4SS × `AutoShadow=1/0` × `ShadowSeconds=3/5` × `Diagnostics=0/1`.
  - `AutoShadow=0`: 8/8 no-write smoke (`PDA_AUTO_DISABLED`, prewarm=0/shadow=0), 37,7–47,2 с,
    `other_stalker_seen=false`, 0 ошибок Lua/AOB, окружения восстановлены.
  - `AutoShadow=1`: 8/8 `cycle_done` (`PDA_PREWARM_OK`→`SHADOW_BEGIN`→`PDA_SHADOW_ACTIVE`→
    `SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`): ASI 3/1 164 с; ASI 3/0 166,5 с;
    ASI 5/1 160,1 с; ASI 5/0 115,1 с; UE4SS 3/1 174,3 с (G-106e); UE4SS 3/0 113,0 с;
    UE4SS 5/0 119,2 с; UE4SS 5/1 116,6 с; все с восстановлением окружения.
  - **Harness wake-ввод:** первые попытки `ASI 5/0`/`UE4SS 3/0` завершались fail-closed
    `PDA_SHADOW_DEFER` (`real_pda_open`/`other_view`) → `PDA_SHADOW_TIMEOUT` при wake
    клавишами `P`/`Esc`/`Enter`; после перехода на `-WakeEnter` (одиночный `Space`) все
    повторы PASS. Все неудачные попытки сохранены, не зачтены, окружение восстановлено.
- **Баллы:** +1 B6 (`PDA-WI-008b` 12→13, итого 74→75/100); веса не менялись; D04/Steam
  ASI/101-профиль/финальный soak/PDAR-001 остаются открытыми; релиз не публиковался.
- **Доказательства:** workdirs `pda_matrix_*_20261223-*`/`20261224-*`, `quality/TEST_MATRIX.md`
  §3.3, `quality/results/2026-12-23-iteration-8-d04-review-fixes-and-steam-visible.md`
  (раздел 7).
- **2026-12-24, Steam ASI visible (G-202h, `…034729`): PASS.** Приватный DeskDive
  (изолированный HOME), `-AutoFocus`, `key p` после S2AE auto-load; видимый цикл
  `PDA_READY`→3 reflection→`PDA_CONTEXT_STABLE`→`AUTO_QUEUED`→`PDA_PREWARM_OK`→
  `PDA_SHADOW_DEFER hud_not_ready`→`SHADOW_BEGIN_3000MS`→`SHADOW_MODE_FOREGROUND`→
  `SHADOW_OPEN_MEMBER`→`PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→
  `PDA_SHADOW_DONE`; `Phase=success`, `EnvRestored=true`, `SavedOriginalUnchanged=true`,
  `RuntimeClean=true`, `Leftovers=[]`, `Errors=[]`. +1 B6 (`PDA-WI-008b` 13→14/16;
  B6 17→18/20), итого **76/100 (76%)**. Вместе с G-202e (UE4SS) оба загрузчика
  Steam 2.1.5 подтверждены видимыми циклами `AutoShadow=1`. Остаются: G-106c
  пост-простойный контроль/смена контекста, исходный 101-модовый профиль ESR-076,
  финальный soak/чистые метрики `2bf5cd2`, принятие D04 владельцем, PDAR-001 OPEN/P1.

### 2026-12-24 — Итерация 10: G-106n и финальный 2ч+ soak `2bf5cd2` (G-106o)

- **ID задач:** `PDA-WI-008b` (+1 балл B6: 15/16; B6 19/20; итого **77/100 (77%)**);
  `PDA-WI-005b`/`PDA-WI-008b` — дополнительное доказательство G-106n без баллов.
- **G-106n (короткий пост-простойный контроль):** GOG 2.1.0 hidden-desktop,
  UE4SS 3.0.1 Beta #0, `2bf5cd2`, полный локальный 13-модовый профиль +
  `PDALifecycleProbe`, `AutoShadow=0, ShadowSeconds=3, Diagnostics=1`, 2 цикла
  до + 240,3 с простоя + 2 цикла после (`workdir pda_diagidle_UE4SS_a0_s3_d1_20261224-041553`):
  `Phase=completed`, 840,1 с (от ready 818,3 с), `PDA_DIAG_VIEW OPEN/CLOSE` 4/4,
  `NEW=1`, `GONE=0`, после простоя `OPEN` t_s=790 (5-я P-попытка), `CLOSE`
  t_s=797/818, `post_context_stable=true` (`live=1 stable=11`), `PDA_DIAG`
  163, 159 CSV-сэмплов, 0 ошибок Lua/AOB/CrashContext, `other_stalker_seen=false`,
  окружение восстановлено. Ограничение harness: первый wake до готовности S2AE
  не загрузил мир; wake `P,P,Esc,Esc` повторён вручную, первый зонд закрыл
  оставшийся реальный КПК, затем чистые циклы. Предшествующий запуск 04:04:20
  остановлен до готовности UI (не зачтён; окружение восстановлено). Баллы не
  начислялись (дополнительный контроль закрытия/контекста).
- **G-106o (финальный 2ч+ soak на точном SHA):** GOG 2.1.0 hidden-desktop,
  UE4SS 3.0.1 Beta #0, `2bf5cd2`, полный локальный 13-модовый профиль +
  `PDALifecycleProbe`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, 7200 с
  после `PDA_READY` (`workdir pda_soak2_UE4SS_a1_s3_d1_20261224-062304`):
  - **PASS:** 7200,2 с после ready (7223,1 с всего), процесс жив; мир реально
    загружен (`world_loaded=true`, FJSTART player found/page built), HUD разбужен
    одним `Space` (`hud_wake_rounds=1`), цикл в мире: `PDA_PREWARM_OK` →
    `SHADOW_BEGIN_3000MS` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed`
    → `PDA_SHADOW_DONE`; `shadow_done_after_world=true`; 1 транзиентный
    `PDA_TICK_SLOT_REJECT count=0 last=255` пережит; 0 `PDA_PREWARM_REJECT`,
    конфликтов, таймаутов.
  - `PDA_DIAG` 1432; `UE4SS.log` 133 350 Б, 0 `Ref was not function`/
    `SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`;
    0 новых каталогов `Crashes`; `other_stalker_seen=false`; 1349 CSV-сэмплов.
  - Память после загрузки (fromReady ≥180 с, 1310 сэмплов): private
    14 470,8→14 901,6 МБ (мин 14 462,9/пик 15 142,8), WS 20 116,3→18 286,2 МБ
    (мин 18 234,3/пик 20 134,0), 190–193 threads/9077–9184 handles; по всему
    прогону пик private 15 781,8 / WS 20 986,6 МБ; признаков утечки/крашей нет.
  - 5 кратковременных `OPENVIEWS count=2` с другим объектом (id `430442:147577`)
    без `PDA_DIAG_VIEW` OPEN/CLOSE и без конфликтов; FMTX 119 heartbeat: 118
    `source game` + 1 стартовый `source none`, все 119 `PDA closed`.
  - Окружение: при cleanup манифест сохранений отличался и **восстановлен из
    pre-test backup**; итог `GOGSavesRestored/SaveCfgUnchanged/S2AeRestored/
    ModsTxtRestored/UeLogRestored/PdaLogRemoved/RuntimeClean=true`,
    `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`.
  - Неудачные harness-попытки сохранены, не зачтены: `…043537` (без HUD wake
    после загрузки — корректный `PDA_SHADOW_DEFER hud_not_ready` →
    `PDA_TICK_SLOT_REJECT` → `PDA_SHADOW_TIMEOUT`, не продукт); `…044029`
    (короткий cycle-контроль PASS 109,4 с после HUD wake, `world_loaded=true`,
    `shadow_done_after_world=true`); `…044247` (ошибка PowerShell чтения лога
    на 4987,7 с / 83 мин, 938 CSV; окружение восстановлено); `…061314`
    (`ready_timeout` 300 с из-за read-sharing при `File.ReadAllText`; окружение
    восстановлено). После замены чтения на FileStream с `FileShare.ReadWrite`
    финальный прогон завершён штатно.
- **Баллы:** +1 B6 (`PDA-WI-008b` 14→15/16; B6 18→19/20), итого **77/100 (77%)**;
  веса не менялись. Остаются: исходный 101-модовый профиль ESR-076 (внешний
  материал/владелец), принятие D04 отчёта/условий владельцем, Steam hidden/
  полная матрица/soak при необходимости, PDAR-001 OPEN/P1; B7 — 0; релиз/Nexus/
  prerelease не публиковались.
- **Доказательства:** `quality/results/2026-12-24-iteration-10-postidle-and-final-soak.md`,
  `quality/TEST_MATRIX.md` G-106n/G-106o, workdirs `pda_diagidle_UE4SS_a0_s3_d1_20261224-041553`
  и `pda_soak2_UE4SS_a1_s3_d1_20261224-062304`; артефакты в
  `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-2bf5cd2\`.

### 2026-12-24 — Итерация 11: принятие D04 владельцем, ограниченный waiver, CI-hardening и Lua-тест

- **ID задач:** `PDA-WI-009` (B7 +1 балл: 1/5; итого **78/100 (78%)**);
  `PDA-WI-007b` (дополнительно +2 Lua-проверки, без изменения баллов).
- **Решение владельца (2026-12-24):** принят письменный отчёт D04 и условия
  ревизора для внутреннего кандидата Alpha 1.2; выдан **ограниченный waiver**
  по остаточным P3 `PDAR-011` (stack protector), `PDAR-015` (лог-лок по
  фрагментам), `PDAR-016` (Lua fallback) на время внутреннего тестирования.
  Waiver не является разрешением на публичный релиз и не распространяется
  автоматически на будущие сборки; записи реестра сохранены; для стабильного
  релиза каждый пункт должен быть исправлен либо отдельно подтверждён.
  Runtime-код и артефакты `2bf5cd2` не изменялись, уже полученные игровые
  доказательства остаются привязанными к тому же SHA.
- **Выполненные не-runtime улучшения (CI/тесты):**
  - `.github/workflows/ci.yml`: все job переведены на `ubuntu-24.04`;
    удалены расплывчатые `apt-get install clang lld llvm zip unzip file`;
    закреплены точные версии пакетов:
    `lua5.4=5.4.6-3build2`, `liblua5.4-0=5.4.6-3build2`,
    `lld=1:18.0-59~exp2`, `lld-18=1:18.1.3-1ubuntu1`; используется
    предустановленный в образе `clang` и закреплённый `lld`/`lld-link`.
  - `tests/lua/run_tests.lua`: добавлены 2 проверки ветки нестандартного
    bootstrap-пути Lua fallback (путь остаётся привязан к разрешённому
    `PDABootstrap.dll`, без голого имени DLL; вызов экспорта через fallback
    подтверждён): **63 Lua passed, 0 failed** (было 61).
  - Промежуточные CI-раны `51526577188` и `51526891493` (неверная версия
    `lld-18`/отсутствие symlink `lld-link` при удалении meta-пакета) сохранены
    как неудачные попытки; после фиксации пинов CI успешен:
    [run 51527179114](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51527179114)
    на `c2625d1b68adfca8c2f7133d70d5d9b9e6150069` — success: **89 host,
    63 Lua, native build/verify PASS**.
- **Баллы:** +1 B7 (`PDA-WI-009` 0→1/5; всего **77→78/100**), веса не менялись;
  стадия 3/7, полностью завершены 2/7. B7 остаётся PARTIAL: релизная упаковка,
  документация RU/EN, prerelease и явное одобрение владельца не выполнены.
- **Блокеры/остаток:** PDAR-001 остаётся **OPEN/P1** (исходный 101-модовый
  профиль ESR-076, собственный REPRO 1.1/root cause); Steam hidden/полная
  матрица/Steam soak — NOT RUN/BLOCKED; публичный релиз/Issue закрытие не
  выполнялись. Отчёт:
  `quality/results/2026-12-24-iteration-11-d04-owner-acceptance-waivers-and-ci-hardening.md`.

### 2026-12-24 — Итерация 12: документация RU/EN и G-106p (900 с простоя, закрытие остатка G-106c)

- **ID задач:** `PDA-WI-009` (документация RU/EN; без изменения баллов),
  `PDA-WI-008b` (дополнительное доказательство G-106p, без баллов).
- **G-106p — PASS** (GOG 2.1.0 hidden-desktop, UE4SS 3.0.1, `2bf5cd2`,
  полный локальный 13-модовый профиль + `PDALifecycleProbe`,
  `AutoShadow=0, ShadowSeconds=3, Diagnostics=1`, 2 цикла до + 900,4 с
  простоя + 2 цикла после; workdir
  `pda_diagidle_UE4SS_a0_s3_d1_20261224-100505`):
  - `Phase=completed`, 1145,1 с (от ready 1120,0 с), мир загружен, wake-раундов
    8, UI_READY от ready 126,2 с;
  - после 900,4 с простоя тот же экземпляр `406818:143213` открыт (`OPEN`
    t_s=1090) и закрыт (`CLOSE` 1098; повторно `OPEN` 1111/`CLOSE` 1120);
    `NEW=1`, `GONE=0`, `PDA_DIAG_VIEW OPEN/CLOSE=5/5`,
    `post_context_stable=true` (последний `PDA_DIAG state=0 scan=1 live=1
    stable=239`);
  - `PDA_DIAG` 223, 215 CSV-сэмплов, 0 ошибок Lua/AOB/CrashContext,
    `other_stalker_seen=false`; окружение восстановлено (`*Restored=true`,
    `PdaLogRemoved=true`, `RuntimeClean=true`, `Leftovers=[]`,
    `CleanupErrors=[]`, `GameAlive=false`);
  - остаток G-106c по пост-простойному закрытию/контексту закрыт; неудачные
    попытки harness (`…095129`, `…095537`, `…100003`) остановлены до зондов
    из-за неверного wake/порога UI, не зачтены, окружение восстановлено.
- **Документация RU/EN:** обновлены `README.md`, `CHANGELOG.md`,
  `docs/TESTING.md` под текущий статус внутреннего кандидата 1.2 Alpha 1
  (обе редакции ASI/UE4SS, установка, конфиги, `PDAReady.log`, ограничения,
  D04-решение); docs-коммит `554a934` CI push
  [51529831323](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51529831323)
  — success.
- **Баллы:** без изменений — **78/100 (78%)**; веса не менялись; стадия 3/7,
  полностью завершены 2/7. `PDAR-001` остаётся **OPEN/P1**; B7 1/5; релизные
  ворота, prerelease и явное одобрение владельца впереди; публичный
  релиз/Nexus/prerelease не выполнялись.
- **Доказательства:** `quality/TEST_MATRIX.md` G-106p, `quality/DEFECT_REGISTER.md`
  наблюдение G-106p, `quality/results/2026-12-24-iteration-12-docs-and-long-idle-close.md`.

### 2026-12-24 — Итерация 13: исправление остаточных P3 D04 в исходниках нового dev-SHA

- **ID задач:** `PDA-WI-009` (B7; D04-остаток `PDAR-011/015/016`, без новых
  баллов), `PDA-WI-007b` (B5; Lua/host-проверки, без новых баллов).
- **Новый dev-SHA:** **`173ef9fb3a48edf0baf119f88a006dbf49e0a79b`** (коммиты
  `994e4a5` — логи и Lua, `a9b7de7` — stack protector, `173ef9f` — случайная
  cookie на модуль). Это **dev-исходники**, а не замена проверенного
  runtime-артефакта `2bf5cd2`; его SHA256, артефакты и игровые
  доказательства не менялись.
- **Что исправлено:**
  - **PDAR-015:** логирование собирает строку в per-thread слоте (16×1024 Б)
    и пишет завершённую строку одним `WriteFile` под `log_lock`; фрагменты
    worker/game/loader-потоков не могут перемешиваться, лок не удерживается
    между call-site'ами; `names_ok` уже атомарный в `2bf5cd2`.
  - **PDAR-016:** `ue4ss_main.lua` принимает только каноническую раскладку
    `...\ue4ss\Mods\<mod>\Scripts` (для absolute source и
    `package.searchpath`), отклоняет любые `..`-компоненты и неканонические
    пути, traversal-fallback удалён, голое имя DLL невозможно; добавлены 4
    negative Lua-проверки вместо 2 fallback-проверок (**65 Lua passed,
    0 failed** в CI).
  - **PDAR-011:** включён `-fstack-protector-strong`; `win_support.s`
    предоставляет self-contained `__security_cookie` и
    `__security_check_cookie` (Win64 fastcall, fail-fast `int 0x29` с кодом 2
    при несовпадении); `pda_security.c` инициализирует случайную cookie
    каждого модуля при `DLL_PROCESS_ATTACH` (время/pid/tid/QPC/стек/адрес,
    mixing); `DllMain` всех DLL помечен `no_stack_protector`, файл
    инициализации собирается с `-fno-stack-protector`; `build.sh` проверяет
    по ассемблеру `pda_core.c`, что clang вставил обращения к cookie/check.
- **CI/артефакты:**
  - push 51540573270 (`994e4a5`), 51541002104 (`a9b7de7`), 51541357061
    (`173ef9f`) — success; dispatch 51541657978 (`173ef9f`) — success;
  - на `173ef9f`: **89 host, 65 Lua, `NATIVE BUILD OK`,
    `NATIVE BUILD VERIFY: PASS`**; Offline verify/package/hygiene — success;
  - Actions artifacts: ASI 33 107 Б SHA256
    `d96775feebc0a29e7bf4fea4ff0874627edc682843c301fbe36b9b6d43877916`
    (artifact 17749668562), UE4SS 35 208 Б SHA256
    `9707a6c6180b4be3d7feb5cc0025d66d9e4fb5a9af2e3b65afd9d156319df882`
    (artifact 17750075910), корень `Stalker2/`;
  - stage: `PDANativeCore.dll` 61 440 Б
    `53e20d4ae53c4a42ea06a6051963e21b7d95bfa5bd532036f03317425b519d14`
    (одинаков в ASI/UE4SS), `PDAReadyASI.asi` 4 096 Б
    `f2aa6ea0bc6a9b14fabd08113ba0a8620f535184ae81bca8d62f80d3e46caa70`,
    `PDABootstrap.dll` 4 608 Б
    `f1f1ea849c1e61e229aa79b37ee634296d703aed812673ba9618ff2bdcfc84a3`,
    `main.lua` 3 714 Б
    `3f447e48254a9c0b625aa0f8fe366ecd93fae029efa5921079172c844b91fb02`.
- **Windows host-load smoke (не игра):** изолированные временные копии
  артефактов `173ef9f`, Python 3.15 ctypes: ядро загрузилось, статус
  `0→1→3` (fail-closed вне игры), `PDAReady.log` с 3 стартовыми строками;
  `PDAReadyASI.asi` — `PDA_ADAPTER=ASI`, worker/лог, процесс жив;
  `PDABootstrap.dll` загрузился; событий Application Error/WER для python
  нет; игра/сохранения/логи игры не затрагивались. Это только host-load
  проверка, не GAME-PASS.
- **Баллы:** без изменений — **78/100 (78%)**; веса не менялись; стадия 3/7,
  полностью завершены 2/7. `PDAR-011/015/016` — **FIXED-SOURCE; HOST-PASS;
  не CLOSED** до независимой D04-дельта-ревизии нового SHA и игровой
  проверки. `PDAR-001` остаётся **OPEN/P1** (101-модовый профиль ESR-076,
  собственный REPRO/root cause 1.1); B7 1/5; релизная упаковка/prerelease/
  явное одобрение владельца — впереди; публичный релиз/Nexus/prerelease не
  выполнялись.
- **Доказательства:** `quality/DEFECT_REGISTER.md` (обновление итерации 13),
  `quality/TEST_MATRIX.md` OFF-023/OFF-024, `quality/results/2026-12-24-iteration-13-d04-p3-source-fixes.md`,
  CI 51541357061/51541657978, `source/native/README.md`.

### 2026-12-24 — Итерация 14: игровое подтверждение dev-SHA `173ef9f` в GOG hidden (UE4SS и ASI)

- **ID задач:** `PDA-WI-009` (D04-остаток P3; без новых баллов),
  `PDA-WI-008b` (дополнительное игровое доказательство нового dev-SHA; без
  баллов).
- **G-107a — PASS (GAME-PASS для сценария):** GOG 2.1.0 hidden-desktop,
  UE4SS 3.0.1 Beta #0, dev-артефакт `173ef9f` (UE4SS artifact ZIP SHA256
  `9707a6c6180b4be3d7feb5cc0025d66d9e4fb5a9af2e3b65afd9d156319df882`),
  полный локальный 13-модовый профиль + `PDALifecycleProbe`,
  `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-WakeEnter` (Space),
  mode cycle; workdir `pda_matrix_UE4SS_a1_s3_d1_20261224-111739`:
  - `cycle_done`, 124,5 с (ready 20,7 с, fromReady 103,8 с,
    `keys_rounds=6`); `PDAReady.log` 62 строки, все `CRLF`
    (`BareLF=0`, `NUL=0`);
  - полный цикл `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` →
    `SHADOW_MODE_BACKGROUND` → `SHADOW_OPEN_MEMBER` → `PDA_SHADOW_ACTIVE` →
    `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `PDA_DIAG` 21,
    `PDA_DIAG_OPENVIEWS` 2, 0 reject/timeout/conflict/исключений;
  - `UE4SS.log`: 3 строки `[PDA] Native console command bridged`
    (`PDAShadowTest/Test5/Abort`), 0 `Ref was not function`/
    `SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`;
  - сохранения изменились и восстановлены из pre-test backup
    (`GOGSavesRestored=true`), `SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/
    UeLogRestored/PdaLogRemoved/RuntimeClean=true`, `Leftovers=[]`,
    `CleanupErrors=[]`, `GameAlive=false`, `other_stalker_seen=false`; 24 CSV
    (private 14 875 / пик 15 975,8 МБ; WS 20 184,9 / пик 21 125,2 МБ;
    hidden, не производительность).
  - Это игровое подтверждение `PDAR-015` (атомарные строки лога),
    `PDAR-016` (канонический Lua-путь в реальном UE4SS) и `PDAR-011`
    (SSP/cookie в реальном GOG) для UE4SS/GOG-сценария; **не закрывает**
    пункты без независимой D04-дельта-ревизии нового SHA.
- **G-107a-fail — FAIL harness (не продукт):** попытка
  `pda_matrix_UE4SS_a1_s3_d1_20261224-111621` на том же артефакте:
  `PDA_READY` 35,1 с, 3 `PDA_REFLECT_FUNCTION`, 3 строки моста, 26 строк
  лога, 0 ошибок; harness без `-WakeEnter` упал на `PostKey`
  (`System.Object[]` вместо int) до загрузки мира; не зачтена, окружение
  полностью восстановлено (`*Restored=true`, `PdaLogRemoved=true`,
  `RuntimeClean=true`, `Leftovers=[]`, `GameAlive=false`, `CleanupErrors`
  содержит только ошибку harness).
- **G-107b — PASS (GAME-PASS для сценария, ASI/GOG hidden):** GOG 2.1.0
  hidden-desktop, штатный ASI-загрузчик GOG (`dsound.dll`, Ultimate ASI
  Loader x64), artifact ASI ZIP SHA256
  `d96775feebc0a29e7bf4fea4ff0874627edc682843c301fbe36b9b6d43877916`,
  полный локальный 13-модовый профиль, `AutoShadow=1, ShadowSeconds=3,
  Diagnostics=1`, `-WakeEnter` (Space), mode cycle; workdir
  `pda_matrix_ASI_a1_s3_d1_20261224-112950`:
  `cycle_done`, 130,8 с (ready 23,5 с, fromReady 107,3 с, 7 wake-раундов);
  `PDAReady.log` 64 строки все `CRLF` (`BareLF=0`, `NUL=0`),
  `PDA_ADAPTER=ASI`, `PDA_DISCOVERY_OK`, 3 `PDA_REFLECT_FUNCTION`,
  `PDA_CONTEXT_STABLE`, `AUTO_QUEUED`, `PDA_PREWARM_OK` →
  `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_BACKGROUND` → `SHADOW_OPEN_MEMBER` →
  `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`;
  `PDA_DIAG` 22, `PDA_DIAG_OPENVIEWS` 2, 0 reject/timeout/conflict/
  исключений; ошибок `UE4SS.log` 0 (ASI-мост команд не используется,
  `bridge_lines=[]` ожидаемо); сохранения изменились и восстановлены
  (`GOGSavesRestored=true`), `SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/
  UeLogRestored/PdaLogRemoved/RuntimeClean=true`, `Leftovers=[]`,
  `CleanupErrors=[]`, `GameAlive=false`, `other_stalker_seen=false`; 25 CSV
  (private 14 917,7 / пик 15 961,5 МБ; WS 18 831,9 / пик 19 773 МБ).
  Это игровое подтверждение `PDAR-015`/`PDAR-011` для ASI/GOG-сценария;
  **не закрывает** пункты без независимой D04-дельта-ревизии.
- **Баллы/статус:** без изменений — **78/100 (78%)**; `PDAR-001` остаётся
  **OPEN/P1**; `PDAR-011/015/016` — FIXED-SOURCE + GOG hidden UE4SS/ASI
  сценарии PASS, не CLOSED до независимой D04-дельта-ревизии; Steam/soak
  нового SHA, B7-релизные ворота и публичный релиз/Nexus/prerelease — NOT
  DONE; `2bf5cd2` и его доказательства не менялись.
- **Доказательства:** `quality/TEST_MATRIX.md` G-107a/G-107b/G-107a-fail,
  `quality/DEFECT_REGISTER.md` наблюдение G-107a/G-107b, workdirs
  `pda_matrix_UE4SS_a1_s3_d1_20261224-111739` и
  `pda_matrix_ASI_a1_s3_d1_20261224-112950`,
  `quality/results/2026-12-24-iteration-14-gog-new-sha-cycles.md`.

### 2026-12-24 — Итерация 15: независимая D04-дельта-ревизия `173ef9f` (Muse Ember 1.1)

- **ID задач:** `PDA-WI-009` (B7; D04-остаток P3; без новых баллов).
- **Ревизия:** Muse Ember 1.1 (отдельная модель/агент, read-only) проверила
  `2bf5cd2..173ef9f` при неизменном runtime-SHA `173ef9f`; отчёт
  `quality/results/2026-12-24-D04-ai-security-review-173ef9f-delta.md`.
- **Вердикт:** **PASS WITH CONDITIONS**; новых P0/P1/P2 нет. `PDAR-015`,
  `PDAR-016`, `PDAR-011` исправлены в объёме дельты (source + CI/host +
  GOG hidden G-107a/G-107b), **не CLOSED** до принятия отчёта владельцем;
  ограниченный waiver `2bf5cd2` не распространяется автоматически на новый
  SHA. Остаточные P3-наблюдения R-04/R-05/R-06 зарегистрированы как
  **PDAR-018/PDAR-019/PDAR-020** (OPEN; исправить или waiver до стабильного
  релиза). Внешние ворота: Steam 2.1.5 на `173ef9f`, 2ч+ soak/полная
  матрица нового SHA, производительность/память вне hidden-idle; `PDAR-001`
  остаётся **OPEN/P1**. Ревизия не заменяет игру и не разрешает релиз.
- **Баллы:** без изменений — **78/100 (78%)**; веса прежние; стадия 3/7,
  полностью завершены 2/7; B7 1/5; публичный релиз/Nexus/prerelease не
  одобрялись и не выпускались.
- **Доказательства:** `quality/DEFECT_REGISTER.md` (D04-дельта + история),
  `quality/TEST_MATRIX.md` OFF-025, `quality/results/2026-12-24-D04-ai-security-review-173ef9f-delta.md`.

### 2026-12-24 — Итерация 16: `PDAR-018/019/020`, финальная ревизия Muse Ember 1.1 и GOG G-108a/G-108b

- **ID задач:** `PDA-WI-009` (B7; без новых баллов), `PDA-WI-008b`
  (дополнительное игровое доказательство `3aca70d`; без баллов).
- **Решение владельца 2026-12-24:** отчёт Muse Ember 1.1 по `173ef9f`
  принят; `PDAR-011/015/016` переведены в **CLOSED**; согласован план
  исправить `PDAR-018/019/020`, провести финальную ревизию и игровые
  проверки.
- **Исправления `3aca70d`:** слоты лога под `log_slot_lock` с
  переиспользованием idle-слотов (`len==0`, сброс `tid`/`len`); Lua —
  абсолютный drive/UNC-путь, запрет `.`/`..` по полному пути, отказ
  абсолютного некорректного source без fallback, +6 Lua negative-тестов
  (71 Lua в CI); SSP — ASM-проверки для `pda_core.c`/`pda_asi_loader.c`/
  `pda_ue4ss_loader.c` + негативная проверка `pda_security.c`, верификатор
  находит guard и считает прямые `call` в `.text` всех трёх PE (core=33,
  ASI=1, bootstrap=2).
- **CI:** push run 51551636305 (`3aca70d`) — success: 89 host, 71 Lua,
  `NATIVE BUILD VERIFY: PASS`; dispatch 51551851855 — success, artifacts ASI
  32 788 Б `6ff0a343…`, UE4SS 35 005 Б `dac89e2e…`, core 60 928 Б
  `790a64ab…` (одинаков). Windows host-load smoke `3aca70d` — PASS
  (core/ASI/bootstrap без fastfail; не игра).
- **Финальная ревизия Muse Ember 1.1 (`173ef9f..3aca70d`, read-only):**
  **PASS WITH CONDITIONS**; новых P0/P1/P2/блокирующих P3 нет;
  `PDAR-018/019/020` FIXED в объёме дельты; ревизор сверил артефакты,
  `main.lua == HEAD`, SSP 33/1/2; закрытие `PDAR-018/019/020` — после
  принятия отчёта владельцем. Отчёт:
  `quality/results/2026-12-24-D04-ai-security-review-3aca70d-delta.md`.
- **GOG hidden G-108a (UE4SS) — PASS:** 125,5 с (ready 34,5 с, fromReady
  91,0 с, 5 wake-раундов), `PDAReady.log` 62 строки все CRLF, полный цикл
  через 1 транзиентный `PDA_TICK_SLOT_REJECT`/`PDA_PREWARM_DEFER` пережит;
  `PDA_DIAG` 18, `OPENVIEWS` 2, 3 строки моста, 0 ошибок; сохранения и
  окружение восстановлены; workdir
  `pda_matrix_UE4SS_a1_s3_d1_20261224-121041`.
- **GOG hidden G-108b (ASI) — PASS:** 138,5 с (ready 24,0 с, fromReady
  114,6 с, 7 wake-раундов), `PDAReady.log` 65 строк (harness `lines=64`)
  все CRLF, `PDA_ADAPTER=ASI`, `PDA_DIAG` 22, `OPENVIEWS` 2, 0 ошибок;
  сохранения и окружение восстановлены; workdir
  `pda_matrix_ASI_a1_s3_d1_20261224-122121`.
- **Баллы:** без изменений — **78/100 (78%)**; веса прежние; стадия 3/7,
  полностью завершены 2/7; B7 1/5. `PDAR-018/019/020` ожидают принятия
  финального отчёта владельцем; `PDAR-001` остаётся **OPEN/P1**; внешние
  ворота `3aca70d`: Steam 2.1.5 (UE4SS/ASI), 2ч+ soak/полная матрица,
  память/производительность вне hidden-idle; релиз не одобрен.
- **Доказательства:** `quality/TEST_MATRIX.md` OFF-026/G-108a/G-108b,
  `quality/DEFECT_REGISTER.md` (решение владельца + финальная дельта),
  `quality/results/2026-12-24-D04-ai-security-review-3aca70d-delta.md`,
  `quality/results/2026-12-24-iteration-16-final-p3-and-gog-cycles.md`.

### 2026-12-24 — Итерация 17: GOG hidden soak `3aca70d` с owner-approved early stop

- **ID задач:** `PDA-WI-008b` / `PDA-WI-009` (дополнительное soak-доказательство
  `3aca70d`; без новых баллов).
- **G-108c — PASS (owner-approved early-stop soak):** GOG 2.1.0 hidden,
  UE4SS 3.0.1 Beta #0, artifact UE4SS `3aca70d` SHA256 `dac89e2e…`, полный
  локальный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=1,
  ShadowSeconds=3, Diagnostics=1`, лимит 7200 с; по решению владельца —
  досрочная остановка после ≥30 мин при отсутствии тенденций утечки/
  деградации. Workdir `pda_soak2_UE4SS_a1_s3_d1_20261224-123659`:
  `Phase=owner_early_stop`, **4496,1 с от ready** (~74,9 мин; всего
  4530,9 с; полные 7200 с не выдержаны); 848 CSV-сэмплов; `PDAReady.log`
  942 строки все CRLF (`BareLF=0`, `NUL=0`), 0 ошибок/`PDA_*REJECT`/
  timeout/conflict; `PDA_DIAG` 895, tail `state=0 scan=1 live=1 stable=452`;
  `UE4SS.log` 129 752 Б, 3 строки моста, 0 `Ref was not function`/
  `SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`;
  полный теневой цикл после загрузки мира; private 14 572→14 956 МБ
  (блочные средние 10–30 мин 14 534→14 586; 65–75 мин 14 883→14 901;
  пик загрузки 15 783 МБ), WS 20 323→14 103 МБ, threads 190–191, handles
  9075–9086; сохранения/окружение восстановлены (`GOGSavesRestored/
  SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/UeLogRestored/PdaLogRemoved/
  RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`,
  `other_stalker_seen=false`, `crash_dirs=0`).
- **Примечание harness:** вспомогательный монитор не снял снимок на 30-й
  минуте (ошибка разбора даты/поиска живого лога вне workdir), поэтому
  проверка выполнена вручную на ~74-й минуте; после неё создан
  `owner_early_stop.flag`, harness штатно остановил игру и восстановил
  окружение. Это ограничение harness, не продукта. Полные 7200 с формально
  не выдержаны — owner-approved early stop, не полный 2ч soak.
- **Баллы/статус:** без изменений — **78/100 (78%)**; веса прежние; стадия
  3/7, завершены 2/7; B7 1/5; `PDAR-001` **OPEN/P1**; `PDAR-018/019/020`
  ждут принятия финального отчёта владельцем; Steam 2.1.5/полная матрица/
  производительность на `3aca70d` — NOT RUN; релиз не одобрен.
- **Доказательства:** `quality/TEST_MATRIX.md` G-108c, `quality/DEFECT_REGISTER.md`
  наблюдение G-108c, `quality/results/2026-12-24-iteration-17-gog-soak-3aca70d-early-stop.md`,
  workdir `pda_soak2_UE4SS_a1_s3_d1_20261224-123659`.

### 2026-12-24 — Итерация 18: Steam 2.1.5 visible 15-мин попытки `3aca70d` (полный цикл не выполнен)

- **ID задач:** `PDA-WI-009` / `PDA-WI-008b` (без новых баллов).
- **Решение владельца по soak:** G-108c early stop (4496,1 с от ready без
  тенденций утечки/деградации) считается выполнением 2ч-вопроса.
- **G-202i/G-202j — Steam 2.1.5 visible UE4SS, artifact `3aca70d`
  (`dac89e2e…`), текущий Steam-профиль (~100 Vortex-источников / 13
  UE4SS-модов), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, 15 мин:**
  - G-202i: P отправлен harness до splash, игра осталась на титульном
    экране, Phase `timeout` 913,7 с; продукт без ошибок;
  - G-202j: ручной `key p` после splash (14:19:39), экран загрузки/совет
    №77, затем к 14:22:53 снова титульный экран; мир/HUD не загрузились
    (`FMTX` 0/169 cells live), полный теневой цикл не выполнен; мод
    fail-closed: `PDA_READY`, 3 `PDA_REFLECT_FUNCTION`, 3 строки моста,
    `PDA_CONTEXT_STABLE`, `PDA_PREWARM_OK`, `PDA_SHADOW_DEFER hud_not_ready`
    → `PDA_SHADOW_TIMEOUT`; 0 ошибок Lua/AOB/reflection/ACCESS;
  - окружение/сохранения/логи восстановлены (`SavedOriginalUnchanged=true`,
    `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `Errors=[]`,
    `EnvRestored=true`); Steam runtime/`mods.txt` чистые, `Stalker2*` 0,
    очередь `idle`.
- **Статусы:** условие «если всё ок» не выполнено; Steam полный цикл,
  матрица, производительность и `PDAR-001` остаются открытыми; требуется
  решение владельца — принять ограниченный fail-closed smoke как waiver или
  диагностировать загрузку текущего 100-модового Steam-профиля/сохранения.
  `PDAR-018/019/020` ждут принятия финального отчёта Muse Ember 1.1.
  **Баллы:** без изменений — **78/100 (78%)**; стадия 3/7, завершены 2/7;
  B7 1/5; релиз не одобрен.
- **Доказательства:** `quality/TEST_MATRIX.md` G-202i/G-202j,
  `quality/DEFECT_REGISTER.md` наблюдение G-202i/j,
  `quality/results/2026-12-24-iteration-18-steam-visible-15min-attempts.md`.

### 2026-12-24 — Итерация 19: Steam 2.1.5 visible 15-мин PASS (G-202k), закрытие PDAR-018/019/020 и PDAR-001, owner waiver

- **ID задач:** `PDA-WI-008b` (B6, +1), `PDA-WI-009` (B7, без изменений).
- **G-202k — PASS (GAME-PASS для сценария):** Steam 2.1.5 visible, UE4SS,
  artifact `3aca70d` UE4SS ZIP SHA256 `dac89e2e…`, текущий Steam-профиль
  владельца (~100 Vortex-источников / 13 UE4SS-модов, включая
  `NoTutorialTab`, `RIP`, `ZoneMessages`, `ZoneRanking`, `DLFR`,
  `FactionMatrix`, `FJStart`, `FraktionsBeitrittNative`,
  `iDekMoreQuickSlots`, `InventoryTabs`, `ExpSystemRanks 2.6.1`,
  `ESRZoneRankingBridge`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`,
  max 15 мин, workdir `pda_steam_visible2_UE4SS_a1_s3_d1_20261224-144844`.
  Владелец сам нажал клавишу (harness `keys=0`), `Phase=success`, elapsed
  904,0 с, цикл завершён на 203,3 с; `PDAReady.log` 18 281 Б, 241 строка все
  CRLF (`BareLF=0`, `NUL=0`); `PDA_REFLECTION_NAMES_OK=1`, 3
  `PDA_REFLECT_FUNCTION`, 3 `PDA_CONTEXT_STABLE`, `AUTO_QUEUED=1`,
  `PDA_PREWARM_OK=1`, `SHADOW_BEGIN_3000MS=1`,
  `SHADOW_MODE_FOREGROUND=1`, `PDA_SHADOW_ACTIVE=1`,
  `SHADOW_RESTORED reason=closed=1`, `PDA_SHADOW_DONE=1`; `PDA_DIAG` 174,
  2 записи `PDA_DIAG_OPENVIEWS` (`count=1 cap=2`); 15 транзиентных
  `PDA_TICK_SLOT_REJECT count=0 last=255` пережиты, 0
  `PDA_PREWARM_REJECT`/`PDA_SHADOW_TIMEOUT`/conflict/exception. `UE4SS.log`
  119 614 Б: 3 строки моста, 0 `Ref was not function`/`SNAPSHOT_ERROR`/
  ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`/`Fatal`; `FJSTART
  player found=1`, `page 'My Faction' built=1`; `FMTX` heartbeat 156/169
  cells live `source game` до конца. Окружение восстановлено
  (`SavedOriginalUnchanged=true`, `RuntimeClean=true`, `Leftovers=[]`,
  `CleanupErrors=[]`, `Errors=[]`, `EnvRestored=true`); Steam
  runtime/`mods.txt` чистые, `Stalker2*` 0, очередь `idle`; GOG-установка не
  затрагивалась. G-202i/G-202j сохранены как неудачные harness-попытки.
- **Решение владельца 2026-12-24:** условное «если всё ок считаем
  выполненным» — после успешного G-202k оставшиеся пункты считаются
  выполненными; G-108c early stop (4496,1 с) считается выполнением
  2ч-вопроса. `PDAR-018/019/020` CLOSED (отчёт Muse Ember 1.1 по
  `173ef9f..3aca70d` принят; исправления в объёме дельты подтверждены);
  `PDAR-001` CLOSED по решению/waiver владельца (положительный Steam-цикл на
  100-модовом профиле; ограничение: исходный GOG 101-профиль ESR-076 и
  собственный негативный REPRO 1.1/root cause не воспроизводились).
  Owner waiver: полная 16-матрица, производительность/память вне hidden-idle
  и Steam ASI на `3aca70d` отдельно не измерялись/не перезапускались; как
  измеренные не заявляются.
- **Баллы/статус:** +1 B6 (`PDA-WI-008b` 15→16/16 DONE, B6 19→20/20); итог
  **79/100 (79%)**; веса не менялись; стадия 3/7, завершены 2/7; B7 1/5 —
  релизная упаковка RU/EN, prerelease/публичные URL, финальные ворота и
  явное одобрение владельца NOT DONE; публичный релиз/Nexus/prerelease не
  выпускались.
- **Доказательства:** `quality/TEST_MATRIX.md` G-202k,
  `quality/DEFECT_REGISTER.md` раздел «Решения владельца 2026-12-24»,
  `quality/ACCEPTANCE.md`,
  `quality/results/2026-12-24-iteration-19-steam-visible-success-and-owner-waiver.md`,
  workdir `pda_steam_visible2_UE4SS_a1_s3_d1_20261224-144844`.

### 2026-12-24 — Итерация 20: предрелизная сборка 1.2 Alpha 1 для Vortex, GitHub prerelease и публичные URL

- **ID задачи:** `PDA-WI-009` (B7, +2); runtime-код не менялся (`3aca70d`).
- **Основание:** владелец поручил сделать предрелизную сборку для Vortex для
  проверки на GOG 10–15 минут и вердикта; это разрешение на test candidate /
  prerelease, не на стабильный релиз или Nexus.
- **Сборка:** свежие CI-артефакты `3aca70d` (dispatch 51551851855: ASI id
  `17753946841` 32 788 Б `6ff0a343…`; UE4SS id `17754152537` 35 005 Б
  `dac89e2e…`) проверены `verify_native_build.py` — PASS (PE32+ x64,
  экспорты/импорт, SSP 33/1/2, ядро `790a64ab…` 60 928 Б одинаково в
  ASI/UE4SS, layout root `Stalker2/` only, `enabled.txt` пустой, тонкий
  Lua-мост, конфиг по умолчанию). Source ZIP = `git archive` `c1c6eb6`:
  88 записей, 413 323 Б `ca586b10…`, notices `eb552c81…`; runtime-исходники
  `3aca70d..HEAD` не изменялись. Ассеты: `PDA-Ready-1.2-Alpha1-ASI-test.zip`
  (32 788 Б `6ff0a343…`), `PDA-Ready-1.2-Alpha1-UE4SS-test.zip` (35 005 Б
  `dac89e2e…`), `PDA-Ready-1.2-Alpha1-Source-3aca70d.zip` (413 323 Б
  `ca586b10…`), `SHA256SUMS.txt` (398 Б `094d5b3f…`), `THIRD_PARTY_NOTICES.md`
  (1 687 Б `eb552c81…`).
- **Публикация:** annotated tag `v1.2-alpha1-test-3aca70d` (`12240d2d…` →
  `c1c6eb6`; tag commit CI 51582767560 success); GitHub Release id
  `496084951`, `prerelease=true`, `draft=false`, название «PDA Ready 1.2 Alpha 1
  — TEST CANDIDATE (build 3aca70d) — NOT FINAL RELEASE», RU/EN notes; 5
  ассетов загружены; все публичные URL проверены без авторизации — HTTP 200,
  размеры/SHA256 совпали; страница релиза HTTP 200. Ссылка:
  https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha1-test-3aca70d
- **Локальные копии:** `C:\Users\РусланПК\Downloads\PDA-Ready-1.2-Alpha1-test-3aca70d\`
  и `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-test-3aca70d\`
  (ассеты из публичных URL + README RU/EN + `.url`-ярлыки; SHA256SUMS
  проверены); папка `PDA-Ready-1.2-Alpha1-2bf5cd2` не изменялась.
- **Баллы/статус:** +2 B7 (`PDA-WI-009` 1→3/5); итог **81/100 (81%)**; веса
  не менялись; стадия 3/7, завершены 2/7; B6 20/20. Стабильный релиз и Nexus
  не публиковались; остаются игровая проверка владельца на GOG 10–15 минут и
  вердикт, финальные ворота и явное одобрение стабильного релиза/Nexus.
- **Доказательства:** `quality/TEST_MATRIX.md` OFF-027/OFF-028,
  `quality/ACCEPTANCE.md`, `quality/WORK_ITEMS.md`, GitHub Release
  `v1.2-alpha1-test-3aca70d`, локальные/D-копии,
  `quality/results/2026-12-24-iteration-20-prerelease-v1.2-alpha1-test-3aca70d.md`.

### 2026-12-24 — Итерация 21: PDAR-021 (Vortex test1 не разворачивал ядро), исправление упаковки и test2

- **ID задачи:** `PDA-WI-009` (B7; 2 балла упаковки/prerelease приостановлены:
  81→79/100); runtime-код не менялся (`3aca70d`).
- **Сообщение владельца/логи:** 3 GOG-теста prerelease
  `v1.2-alpha1-test-3aca70d` (UE4SS, Vortex) — вкладки КПК грузились только
  после открытия; `PDAReady.log` 39 Б `PDA_BOOTSTRAP_FAILURE UE4SS CORE_LOAD`;
  `UE4SS.log`: 3× `Native command symbol missing` + `Native bootstrap invoked`;
  Vortex определил ZIP как `stalker2heartofchornobyl-scripts` (`instructions=3`,
  `added=3`) и не развернул `PDANativeCore.dll`. Зарегистрированы **PDAR-021**,
  GitHub Issue #4 и **G-202l — FAIL (упаковка/Vortex, не native crash)**.
- **Исправление:** `tools/package_native_vortex.py` добавляет пустой
  `Stalker2/Binaries/Win64/VortexComboMarker.pak` (0 Б) и явные directory
  entries, проверяет условия combo-установщика Vortex (`.lua`/`Binaries`+`.pak`+
  `Stalker2`). Опубликован новый prerelease `v1.2-alpha1-test2-3aca70d`
  (tag `93fc1303…` → commit `13cfc63`, CI 51588188659 success; release id
  `496108852`, `prerelease=true`, «TEST CANDIDATE 2 — NOT FINAL RELEASE»):
  ASI ZIP 32 295 Б `33d1f4ae…`, UE4SS ZIP 35 133 Б `9f18f26f…`, Source ZIP
  430 475 Б `3e7efaa2…`, SHA256SUMS 400 Б `d6d79072…`, notices `eb552c81…`;
  все 5 публичных URL проверены без авторизации (HTTP 200/размер/SHA256),
  страница релиза HTTP 200. Локальные/D-копии + `.url`:
  `Downloads\PDA-Ready-1.2-Alpha1-test2-3aca70d` и
  `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-test2-3aca70d`;
  test1 и его папки сохранены без изменений.
- **Цель мода (зафиксировано):** ранний prewarm вида `W_PDABookView`/виджетов
  до первого открытия КПК, чтобы убрать/сократить задержку первого открытия;
  без новых вкладок/контента, без изменения баланса/сохранений, fail-closed.
- **Баллы/статус:** 79/100 (79%); B7 1/5 (2 балла упаковки/prerelease
  приостановлены до подтверждения владельцем); стадия 3/7, завершены 2/7;
  `PDAR-021` — FIXED-PACKAGING, не CLOSED; стабильный релиз/Nexus не
  публиковались. Остаётся: удалить/отключить test1 в Vortex, установить test2
  (UE4SS/ASI), GOG-тест 10–15 минут, проверить `PDA_DISCOVERY_BEGIN` →
  `PDA_DISCOVERY_OK` → `PDA_READY`/`PDA_PREWARM_OK` без `CORE_LOAD`.
- **Доказательства:** `quality/TEST_MATRIX.md` OFF-029/G-202l,
  `quality/DEFECT_REGISTER.md` PDAR-021, Issue #4,
  `quality/results/2026-12-24-iteration-21-pdar-021-vortex-packaging-fix-test2.md`,
  GitHub Release `v1.2-alpha1-test2-3aca70d`.

### 2026-12-24 — Итерация 22: уникальный combo-маркер `PDAReadyComboMarker.pak` (test3), без конфликта с ESR Bridge

- **ID задачи:** `PDA-WI-009` (B7; без изменения баллов — 79/100, 2 балла B7
  остаются приостановленными до подтверждения владельцем); runtime `3aca70d`
  не менялся.
- **Основание:** владелец увидел безобидный конфликт `VortexComboMarker.pak`
  между test2 и ESR-ZoneRanking-Bridge и попросил уникальное имя маркера по
  названию мода.
- **Изменение:** `tools/package_native_vortex.py` теперь добавляет пустой
  уникальный `Stalker2/Binaries/Win64/PDAReadyComboMarker.pak` (0 Б); общий
  `VortexComboMarker.pak` в test3 отсутствует; условия combo-установщика
  выполнены; runtime-файлы/хэши `3aca70d` не менялись.
- **Публикация:** test3 `v1.2-alpha1-test3-3aca70d` (tag `2c046f37…` →
  commit `88cc696`, CI 51593017312 success; release id `496143394`,
  `prerelease=true`, «TEST CANDIDATE 3 … NOT FINAL RELEASE», заменяет test1 и
  test2): ASI ZIP 32 299 Б `4527d62e…`, UE4SS ZIP 35 137 Б `bd6e2d9f…`,
  Source ZIP 441 214 Б `334331cd…`, SHA256SUMS 400 Б `361c419c…`, notices
  `eb552c81…`; все 5 публичных URL проверены без авторизации (HTTP 200/
  размер/SHA256). Локальные/D-копии + `.url`:
  `Downloads\PDA-Ready-1.2-Alpha1-test3-3aca70d` и
  `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-test3-3aca70d`;
  test1/test2 и их папки сохранены.
- **Наблюдение по Vortex:** test2 ранее установился правильно как
  `stalker2heartofchornobyl-ue4sscombo` (`instructions=6`) и развернул
  `PDANativeCore.dll` в GOG; test3 заменяет его ради устранения лишнего
  конфликта правила.
- **Статус/баллы:** 79/100 (79%) без изменений; B7 1/5; стадия 3/7,
  завершены 2/7; `PDAR-021` не CLOSED до проверки владельцем; стабильный
  релиз/Nexus не публиковались. Остаётся: удалить/отключить test1/test2,
  установить test3 (UE4SS/ASI), GOG-тест 10–15 минут и проверка
  `PDA_DISCOVERY_BEGIN` → `PDA_DISCOVERY_OK` → `PDA_READY`/`PDA_PREWARM_OK`.
- **Доказательства:** `quality/TEST_MATRIX.md` OFF-030,
  `quality/DEFECT_REGISTER.md` PDAR-021, Issue #4,
  `quality/results/2026-12-24-iteration-22-unique-combo-marker-test3.md`,
  GitHub Release `v1.2-alpha1-test3-3aca70d`.

### 2026-12-24 — Итерация 23: 1.2 Alpha 2 (dev) — PDAR-022/023/026 исправлены в исходниках и CI, PDAR-024/025 зарегистрированы

- **ID задачи:** `PDA-WI-009` (B7, без изменения баллов — 79/100; B7 1/5,
  2 балла упаковки/prerelease приостановлены), `PDA-WI-007b` (B5, host-тесты
  108; без баллов до игровых проверок).
- **Основание:** поручение владельца «приступай к разработке следующей версии
  мода» после замеров памяти/GC (КПК открыт/закрыт) и анализа GOG-логов;
  зарегистрированы PDAR-022..025 до изменения runtime (коммит `6169e65`,
  Issues #5–#8); затем по GOG hidden прогону Alpha 2 зарегистрирован
  **PDAR-026** (Issue #9, P1, скан сбрасывался при росте `GUObjectArray`).
- **Runtime-изменения (1.2 Alpha 2):** остановка полного скана `GUObjectArray`
  после `stable_passes>=4` при `Diagnostics=0` с лёгкой проверкой bindings раз
  в ~500 мс (`PDA_CONTEXT_LOST`, перезапуск скана); при `Diagnostics=1`
  медленный диагностический монитор + `PDA_PERF event=...`; auto-skip
  `AUTO_SKIP existing_pda`/`PDA_SHADOW_SKIP real_open` (паритет
  `shadowSeenRealOpen` 1.1, PDAR-023); `pda_worker_sleep_ms` 5/25/20/20/50 мс;
  `pda_scan_registry_compatible` — append-only рост `num` при неизменных
  chunks, уменьшение/смена chunks fail-closed (PDAR-026); маркер `1.2 Alpha 2`;
  `verify_native_build.py`/CI/доки обновлены. Коммиты `6626732`, `30c0a61`,
  `cc53fc7`.
- **CI/отрицательные результаты:** первый push CI run `51607739252` на
  `6626732` — FAIL host-теста pacing (`SH_CONFLICT` ожидался 50 мс, политика
  возвращала 20 мс; 1/101); исправлено `30c0a61`; push CI run `51607913163`
  на `30c0a61d681a6da80ba26352c847ede5183dd437` — **success** (101 host,
  71 Lua, native build/verify PASS); dispatch run `51608200459` — success
  (ASI stage 33 881 Б `66f3ced6…`, UE4SS 36 098 Б `fd8b3757…`, core 63 488 Б
  `28cdb51b…`, SSP 35/1/2); Windows host-load smoke PASS без игры.
- **GOG hidden Alpha 2 (~100-модовый профиль):** попытка 1 на `30c0a61` —
  **FAIL/REPRO PDAR-026** (`cycle_timeout` 360,4 с, 337,9 с от ready; мир/HUD
  работали, `PDA_DIAG live=0 stable=0` 68 сэмплов; 0 ошибок/крашей, окружение
  и test3 восстановлены). После `cc53fc7` (append-only рост `GUObjectArray`,
  108 host): CI push `51611611562` success; dispatch `51611757583` success
  (ASI stage 33 886 Б `56a8c364…`, UE4SS 36 103 Б `f8ec5118…`, core 63 488 Б
  `6aeaf91f…`, SSP 35/1/2, verify PASS). Попытка 2 (`cc53fc7`, G-202n) —
  **PARTIAL**: `PDA_CONTEXT_STABLE since_ready_ms=58219`, `PDA_PREWARM_OK`,
  `PDA_PERF prewarm ms=187` (PDAR-026 fix подтверждён); полный цикл не
  завершён из-за `PDA_SHADOW_TIMEOUT` (harness остановил WakeEnter Space после
  `PDA_PREWARM_OK`, HUD/`OpenViews` не готовы, 23× `PDA_TICK_SLOT_REJECT`),
  0 ошибок/крашей, окружение/test3 восстановлены. Harness wake-loop исправлен
  (Space до `SHADOW_BEGIN`/`DONE`/timeout). Попытка 3 (**G-202o**) —
  **PASS (`cycle_done`)**: 93,9 с (70,5 от ready), `PDA_CONTEXT_STABLE`
  `since_ready_ms=65078`, `PDA_PREWARM_OK 386085:132899`
  (`PDA_PERF prewarm ms=110`), `SHADOW_BEGIN_3000MS`/`SHADOW_MODE_BACKGROUND`/
  `PDA_SHADOW_ACTIVE`, 1 транзиентный `PDA_TICK_SLOT_REJECT`,
  `SHADOW_RESTORED reason=closed` (`PDA_PERF shadow_end ms=3094`),
  `PDA_SHADOW_DONE`; `PDA_DIAG` 14 (timeout/conflict 0), metrics 18
  (WS max 21 259 МБ, private max 15 105 МБ), 0 ошибок Lua/AOB/ACCESS/Crash;
  FMTX/FJ добавили вкладки/построили страницы в теневом окне; сохранения/
  S2AE/mods/UE4SS.log/test3 восстановлены (`PreExistingRestored=true`,
  `RuntimeClean=true`, `GameAlive=false`). Это GAME-PASS только базового
  hidden-цикла Alpha 2. Целевой **G-202p** (`cc53fc7`, `-OpenPdaOnHud`, тот же
  ~100-модовый профиль, D1) — **PASS (`skip_done`)**: P нажат после HUD до
  prewarm, `PDA_CONTEXT_STABLE` (`since_ready_ms=62203`),
  `PDA_DIAG_OPENVIEWS count=2 cap=2` (HUD+реальный КПК),
  `AUTO_SKIP existing_pda controller=284828:82261`; `prewarm_ok=0`,
  `SHADOW_*`/conflict/timeout отсутствуют, 0 ошибок Lua/AOB/ACCESS/Crash,
  окружение/test3 восстановлены (`PreExistingRestored=true`), elapsed 91,0 с
  (64,5 от ready), workdir `...20261224-185235`. PDAR-023 — GAME-PASS ветки
  `AUTO_SKIP existing_pda`; ветка `PDA_SHADOW_SKIP real_open` в prewindow
  отдельно не упражнялась. Целевой **G-202q** (`cc53fc7`, `Diagnostics=0`,
  `-IdleAfterDoneSec 20`, тот же ~100-модовый профиль) — **PASS
  (`cycle_done_idle`)**: 107,6 с (84,1 от ready); полный цикл `PDA_CONTEXT_STABLE`
  → `PDA_PREWARM_OK` → `SHADOW_*` → `PDA_SHADOW_DONE`, затем 20 с idle:
  процесс жив, `PDA_CONTEXT_LOST`=0, 0 ошибок/конфликтов/timeout,
  `PDA_DIAG`=0/`PDA_PERF`=0 (D0), 0 Lua/AOB/ACCESS/Crash, metrics 17 (WS max
  21 763 МБ, private max 15 136 МБ), окружение/test3 восстановлены
  (`PreExistingRestored=true`, `GameAlive=false`), workdir
  `...20261224-185428`; оговорка: D0-лог не содержит `scan=0`, отдельный CPU
  worker не измерялся. **G-202r** (`cc53fc7`, GOG hidden ASI, `PDA_ADAPTER=ASI`,
  D1) — **PASS `cycle_done`**: 104,4 с (80,4 от ready), context stable
  74,7 с, prewarm 235 мс, shadow 3000 мс, tick reject=0, conflict/timeout=0,
  0 ошибок, `PDA_DIAG` 16, metrics 20 (WS max 20 872 МБ, private max 14 928 МБ),
  окружение/test3 восстановлены (`PreExistingRestored=true`). Steam Alpha 2 —
  NOT RUN (ASI GOG hidden PASS, Steam — NOT RUN);
- **Игровые проверки/статусы:** ASI GOG hidden G-202r PASS; Steam Alpha 2 — NOT RUN; **D04-дельта-ревизия
  Alpha 2 (`3aca70d..cc53fc7`, OFF-034) выполнена Qwen4 Max (отдельная
  модель/вендор; Muse Ember 1.1 недоступна в регионе) — PASS WITH CONDITIONS,
  новых P0/P1/P2 нет; P3 R-07/R-08/R-09 зарегистрированы как
  PDAR-027/028/029 (OPEN), условия — принятие владельцем и целевые сценарии
  (D0+смена мира, `PDA_SHADOW_SKIP real_open` prewindow, respawn, GOG ASI);
  ревизия не разрешает релиз.** `PDAR-022/023/026` — FIXED-SOURCE +
  HOST-PASS/CI + GAME-PASS соответствующих сценариев/ветки, не CLOSED до
  принятия владельцем; `PDAR-024` OPEN/BLOCKED; `PDAR-025` OPEN/наблюдение;
  `PDAR-021` не CLOSED (логи test3 подтверждают работу ядра, нужно
  подтверждение владельца). Стабильный релиз/Nexus/prerelease Alpha 2 не
  публиковались.
- **Баллы/статус:** 79/100 (79%) без изменений; веса не менялись; стадия 3/7,
  завершены 2/7; B7 1/5.
- **Доказательства:** `quality/TEST_MATRIX.md` OFF-031/OFF-032/OFF-033/OFF-034,
  G-202m/G-202n/G-202o/G-202p/G-202q, `quality/DEFECT_REGISTER.md`
  PDAR-022..029, Issues #5–#9,
  `quality/results/2026-12-24-iteration-23-alpha2-idle-scan-real-open.md`,
  `quality/results/2026-12-24-D04-ai-security-review-alpha2-cc53fc7.md`,
  GitHub Actions runs 51607739252 / 51607913163 / 51608200459 / 51611611562 /
  51611757583.

### 2026-12-24 — Решение владельца (Alpha 2): D04 принят для внутреннего теста, PDAR-021 CLOSED, прогресс 81/100

- **Решение владельца:** согласился с рекомендацией: принять D04-дельта-ревизию
  Alpha 2 для внутреннего тестирования с условиями; закрыть **PDAR-021**
  (Issue #4, comment 8039214567; test3 подтверждён логами + владельцем); PDAR-024,
  PDAR-025 и P3 PDAR-027/028/029 оставить условиями/ограничениями до
  стабильного релиза; после оставшихся доступных hidden-проверок подготовить
  тестовый prerelease Alpha 2 (не stable/Nexus) для видимого теста.
- **Баллы/статус:** восстановлены 2 приостановленных балла B7 (`PDA-WI-009`
  1→3/5) — **81/100 (81%)** (было 79); веса не менялись; стадия 3/7
  (завершены 2/7); Alpha 2 остаётся dev-кандидатом, стабильный релиз/Nexus
  не одобрены; PDAR-022/023/026 не CLOSED; условия до stable —
  PDAR-024/025/027/028/029, целевые сценарии (D0+смена мира,
  `PDA_SHADOW_SKIP real_open` prewindow, respawn/смена контроллера),
  Steam/внешние ворота.
- **Доказательства:** `quality/DEFECT_REGISTER.md` (решение владельца,
  PDAR-021 CLOSED, PDAR-027..029), Issue #4 closed, `quality/WORK_ITEMS.md`,
  `quality/ACCEPTANCE.md`.

### 2026-12-24 — Итерация 24: тестовый prerelease Alpha 2 test1 (`cc53fc7`)

- **Публикация:** annotated tag `v1.2-alpha2-test1-cc53fc7` → commit
  `bb1022c` (CI push 51623858338 success); GitHub Release id `496349027`,
  `prerelease=true`, `draft=false`, «PDA Ready 1.2 Alpha 2 — TEST CANDIDATE 1
  (build cc53fc7) — NOT FINAL RELEASE»:
  https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha2-test1-cc53fc7
- **Ассеты:** ASI ZIP 33 409 Б `099e8f33…`; UE4SS ZIP 36 247 Б `616f75ba…`;
  Source ZIP 506 270 Б `5f0a3a08…`; SHA256SUMS 399 Б `e559f538…`; notices
  1 687 Б `eb552c81…`; все 5 публичных URL без авторизации HTTP 200, размеры/
  SHA256 совпали с локальными/CI; release page HTTP 200. Локальные/D-копии:
  `Downloads\PDA-Ready-1.2-Alpha2-test1-cc53fc7\` и
  `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha2-test1-cc53fc7\`
  (12 файлов, `.url`, README, SHA256SUMS, notices); старые test1/test2/test3
  сохранены.
- **GOG hidden перед выпуском:** G-202p PASS (`AUTO_SKIP existing_pda`),
  G-202q PASS (`Diagnostics=0` + 20 с idle), G-202r PASS (ASI `cycle_done`);
  G-202s INVALID/harness timing miss (`PDA_SHADOW_SKIP real_open` prewindow не
  упражнялась, нужен видимый/ручной сценарий); 0 product-ошибок.
- **Баллы/статус:** 81/100 (81%) без изменений (B7 3/5; +2 B7 восстановлены
  ранее после PDAR-021 CLOSED); веса не менялись; стадия 3/7 (2/7);
  Alpha 2 test1 — тестовый prerelease, не stable/Nexus; ожидается видимый тест
  владельца GOG/Steam; PDAR-022/023/026, PDAR-024/025, PDAR-027..029 остаются
  открытыми условиями/до принятия.
- **Доказательства:** `quality/results/2026-12-24-iteration-24-alpha2-test1-prerelease-cc53fc7.md`,
  `quality/TEST_MATRIX.md` OFF-035/G-202p/q/r/s, GitHub Release
  `v1.2-alpha2-test1-cc53fc7`, локальные/D-копии.

## Обновление итерации 25 (2026-12-25): dev 1.2 Alpha 3, PDAR-027/028/029 исправлены в исходниках + CI

- **Runtime:** `643ab12b4a162cb4b02a0197a86400f172246dbe` (`643ab12`, маркер
  `1.2 Alpha 3`) — PDAR-027 (OpenViews-only auto-skip, удалён
  `scan.pda_any_seen`), PDAR-028 (раздельные per-thread кэши `OpenViews`),
  PDAR-029 (пустой combo-маркер в CI-стадиях и приём маркера упаковщиком).
- **CI/артефакты:** push `51683141653` success (108 host, 71 Lua, native
  verify PASS); dispatch `51683248984` success; ASI stage ZIP 34 080 Б
  `ca6ad6ea…`, UE4SS stage ZIP 36 297 Б `ebcda2c1…`; после извлечения
  `Stalker2/` + пустой `PDAReadyComboMarker.pak` 0 Б; core 63 488 Б
  `57eb3501…` одинаков в ASI/UE4SS. Это внутренние CI-зеркала, не релиз.
- **PDAR-027/028/029:** FIXED-SOURCE + HOST-PASS/CI, **не CLOSED** до
  независимой D04-дельта-ревизии/принятия и целевых игровых сценариев
  (027 — respawn/смена контроллера; 028 — смена мира; 029 — принятие).
- **PDAR-030 / A/B:** hidden baseline 1.1 G-204a/a2 — prewarm 25,1–27,0 с
  (не быстрее Alpha 2 ~22–24 с), shadow `SHADOW_DEFER_HUD_NOT_READY`;
  видимая попытка G-204v — INVALID/BLOCKED (DeskDive host conflict/paused,
  не продукт), окружение восстановлено. Видимый A/B остаётся заблокированным
  внешним DeskDive/видимым тестом.
- **Баллы/статус:** без изменений — **81/100 (81%)**, B7 3/5, стадия 3/7
  (2/7 завершены); веса не менялись; новый prerelease не публиковался;
  последний публичный тест-кандидат — Alpha 2 test1 `cc53fc7`; stable/Nexus
  не одобрены. Отчёт:
  `quality/results/2026-12-25-iteration-25-alpha3-dev-p3-fixes.md`.
## Дополнение итерации 25 (2026-12-25): G-205b — базовый hidden-цикл Alpha 3 PASS
- `643ab12` (CI artifact UE4SS stage `ebcda2c1…`, core `57eb3501…`), GOG 2.1.0
  hidden, UE4SS 3.0.1, ~100 модов, D1: `G-205a` — hidden HUD не поднялся
  (`hud_not_ready`→timeout; 0 ошибок, окружение восстановлено; не product FAIL);
  `G-205b` (workdir `pda_matrix_UE4SS_a1_s3_d1_20261225-022203`) — **PASS
  `cycle_done`** 208,6 с: `PDA Native Core 1.2 Alpha 3`, context stable
  64 469 мс, prewarm 390 мс, shadow 3 с (`reason=closed`, `shadow_end ms=3734`),
  tick reject/conflict/timeout=0, 0 ошибок Lua/AOB/ACCESS/Crash; FMTX/FJ
  строили страницы в теневом окне; runtime/сейвы восстановлены.
- Это только базовый hidden-цикл; целевые сценарии Alpha 3, Steam/ASI, soak,
  производительность и видимый A/B PDAR-030 — NOT RUN/BLOCKED. PDAR-027/028/
  029/031/032/033 не CLOSED; D04 Alpha 3 + addendum ожидают принятия
  владельцем; Alpha 3 не публиковался; баллы 81/100 без изменений. Отчёт:
  `quality/results/2026-12-25-alpha3-hidden-smoke-g205.md`.
## Решение владельца 2026-12-25: приняты D04 Alpha 3 + addendum (внутреннее тестирование)

- Владелец: «принимаю D04 Alpha 3/addendum, продолжай». D04 Alpha 3
  (`cc53fc7..643ab12`, PASS WITH CONDITIONS) и addendum (`643ab12..64b5c01`,
  PASS WITH CONDITIONS, N-01/N-02 FIXED) приняты для внутреннего тестирования
  с условиями; раскрытое ограничение независимости принято.
- **PDAR-031 — CLOSED**, **PDAR-033 — CLOSED** (критерии выполнены).
  **PDAR-027/028/029/032**, PDAR-030, PDAR-024/025 остаются открытыми
  условиями/целями; PDAR-022/023/026 не CLOSED; Alpha 3 (`643ab12`) не
  опубликован; последний публичный тест-кандидат — Alpha 2 test1 `cc53fc7`;
  стабильный релиз/Nexus не одобрены.
- **Баллы:** 81/100 (81%) без изменений; B7 3/5; стадия 3/7 (2/7).
  Продолжение — доступные проверки Alpha 3 (включая базовый hidden ASI smoke и
  D0-idle), затем целевые сценарии/ворота.
## Дополнение итерации 26 (2026-12-25): Alpha 3 ASI/D0 hidden PASS
- **G-206a PASS** ASI hidden `cycle_done` (109,6 с; `PDA Native Core 1.2 Alpha 3`,
  `PDA_ADAPTER=ASI`, prewarm 172 мс, shadow closed 3047 мс, 1 транзиентный tick
  reject пережит, 0 конфликтов/timeout/ошибок Lua/AOB/ACCESS/Crash; runtime/
  сейвы восстановлены).
- **G-206b PASS** UE4SS D0 + 20 с idle `cycle_done_idle` (113,5 с; D0 config,
  `PDA_DIAG`=0/`PDA_PERF`=0, shadow closed/done, 1 транзиентный tick reject,
  `PDA_CONTEXT_LOST`=0 за idle, 0 ошибок; runtime/сейвы восстановлены).
- Alpha 3 не публиковался; PDAR-027/028/029/032, PDAR-030, PDAR-024/025 остаются
  условиями; целевые сценарии/Steam/soak/perf/видимый A/B NOT RUN/BLOCKED;
  баллы 81/100 без изменений. Отчёт:
  `quality/results/2026-12-25-iteration-26-alpha3-hidden-checks.md`.
## Дополнение итерации 27 (2026-12-25): тестовый prerelease Alpha 3 test1 (`643ab12`), баллы без изменений (81/100)

- Опубликован тестовый GitHub prerelease **`v1.2-alpha3-test1-643ab12`**
  (test candidate, not final release; release id `497177399`, prerelease=true,
  draft=false, annotated tag → `09337217cd3da1d4c246d7689d9f6f4924cc03eb`;
  runtime `643ab12`; CI push `51761658761` success на `0933721`). Заменяет для
  тестирования Alpha 2 test1 `cc53fc7`; старые релизы/копии не изменялись.
- Ассеты (все 5 публичных URL проверены без авторизации: HTTP 200/размер/
  SHA256): ASI ZIP 33 388 Б `335c80ed…`, UE4SS ZIP 36 226 Б `d731355c…`,
  Source ZIP 567 839 Б `e4e59d9d…` (101 запись, notices), SHA256SUMS 399 Б
  `015a3f9b…`, notices 1 687 Б `eb552c81…`; runtime-корень только `Stalker2/`,
  пустой combo-маркер `PDAReadyComboMarker.pak` 0 Б, core 63 488 Б
  `57eb3501…bec1ab` одинаков; локальные/D-копии 12 файлов + `.url`.
- **Статусы дефектов и баллы не менялись:** PDAR-031/033 CLOSED;
  PDAR-027/028/029/032 не CLOSED; PDAR-030 OPEN; PDAR-024/025 OPEN/BLOCKED;
  PDAR-022/023/026 не CLOSED; **81/100 (81%)**, B7 3/5, стадия 3/7 (2/7).
- Остаются: видимый тест владельца GOG/Steam и видимый A/B PDAR-030 (DeskDive
  paused/host conflict), целевые игровые сценарии Alpha 3, Steam/внешние
  ворота, soak/perf; stable/Nexus не одобрены. Отчёт:
  `quality/results/2026-12-25-iteration-27-alpha3-test1-prerelease.md`.
## Дополнение итерации 28 (2026-12-25): целевые видимые/скрытые проверки Alpha 3 (`643ab12`), матрица 16/16; soak выполняется

- **Видимые целевые (GOG, приватный DeskDive/held-key, TurnQueue v2, восстановление runtime/сейвов):**
  - **G-207c Alpha 3 UE4SS visible** — PASS цикла/КПК: READY 29,2 с,
    context stable 58,8 с от ready, prewarm 156 мс, shadow begin 88,4 с,
    `SHADOW_RESTORED reason=closed` ms=3110, `PDA_SHADOW_DONE`; 0 tick
    reject/ошибок; FMTX/FJ `display reused - no rebuild`.
  - **G-207d Alpha 2 test1 visible** — PASS цикла/КПК (14 транзиентных
    `PDA_TICK_SLOT_REJECT`, shadow_end 4359 мс, 0 ошибок); **G-207b baseline
    1.1 visible с wake** — PASS цикла/КПК (57,7 с от ready, shadow 3,0 с,
    FMTX/FJ reuse); **G-207a baseline 1.1 без wake** — crash
    `EXCEPTION_ACCESS_VIOLATION` в модуле UE4SS на стартовом экране
    (наблюдение для PDAR-001, не Alpha 3); **G-207e Alpha 3 ASI visible** —
    PASS цикла/КПК (shadow_end 3000 мс, 1 tick reject).
  - **G-208f Alpha 3 UE4SS visible prewindow** — **PASS
    `PDA_SHADOW_SKIP real_open`**: реальный КПК открыт во время prewarm,
    `SHADOW_BEGIN/ACTIVE/DONE`=0, `auto_skip`=0, 0 ошибок/конфликтов/timeout;
    G-208c/d — PASS `AUTO_SKIP existing_pda`; G-208a/b/e сохранены как
    INVALID/harness-попытки (не product FAIL).
  - **G-209b UE4SS D0 worldchange** — PASS: загрузка сохранения →
    `PDA_CONTEXT_LOST`, новый контроллер в том же `manager=37716:1609`
    (284828:82261→191204:219591), `prewarm_ok=2`, `shadow_done=2`, 13
    транзиентных tick reject, 0 ошибок; **G-209c ASI D0 worldchange** — PASS
    (контроллер 191433:219692, prewarm 70662:278027, 1 tick reject, 0 ошибок);
    G-209a — INVALID (диалог подтверждения не был подтверждён harness).
  - **G-210a Steam 2.1.5 ASI visible** — PASS видимого цикла (динамические RVA,
    prewarm ms=203, shadow_end 3063 мс, 0 ошибок, `EnvRestored=true`,
    `SavedOriginalUnchanged=true`); без приватного DeskDive (held-key wake).
- **G-211a–p: матрица 16/16 PASS (GOG hidden ~100 модов, опубликованный
  test1 artifact `643ab12`):** 8/8 `AutoShadow=1` полный цикл (ASI/UE4SS ×
  S3/S5 × D0/D1; `cycle_done`, prewarm=1, shadow 3/5 закрыт/done, tick reject
  0–2, 1 `PDA_PREWARM_DEFER schedule_reject` пережит, conflict/timeout/ошибки=0)
  и 8/8 `AutoShadow=0` no-write (`completed`, `PDA_AUTO_DISABLED`,
  prewarm/shadow=0, 0 ошибок); все окружения восстановлены.
- **Статусы:** PDAR-022/023/027 — FIXED/HOST-PASS/CI + GAME-PASS целевых
  сценариев, но **не CLOSED** до решения владельца/Issue; PDAR-030 остаётся
  OPEN (single-cycle A/B не показал регрессии Alpha 3; нужен длительный
  видимый тест/вердикт); PDAR-024/025/PDAR-001 OPEN; PDAR-022/023/026/027/028/
  029/032 не CLOSED; stable/Nexus не одобрены.
- **2ч+ soak Alpha 3 (G-212a, UE4SS A1 S3 D1 hidden):** запущен; **NOT DONE**
  до завершения/анализа; баллы не начисляются до результата.
- **Баллы:** 81/100 (81%) без изменений; B7 3/5; стадия 3/7 (2/7); веса не
  менялись. Отчёт: `quality/results/2026-12-25-iteration-28-alpha3-visible-targeted.md`.
## Дополнение итерации 28 (2026-12-25): завершён 2ч+ soak Alpha 3 (`643ab12`), G-212a PASS

- **G-212a PASS** (`pda_matrix_UE4SS_a1_s3_d1_20261225-160222`): GOG 2.1.0
  hidden, ~100 модов, UE4SS 3.0.1, Alpha 3 test1 artifact `643ab12`,
  `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `DurationSec=7230`:
  `Phase=completed`, elapsed **7260,6 с (2:01:00,6)**, from_ready
  **7230,5 с**, процесс жив, `other_stalker_seen=false`; цикл
  `PDA_READY→CONTEXT_STABLE→AUTO_QUEUED→PREWARM_OK→SHADOW_BEGIN_3000→
  SHADOW_ACTIVE→SHADOW_RESTORED closed→SHADOW_DONE`=1; `PDA_CONTEXT_LOST`=0,
  tick reject=0, conflict/timeout=0, prewarm_reject=0, `PDA_DIAG`=1438,
  `PDAReady.log` 1484 строки/133 823 Б, `UE4SS_new.log` 1689 строк/134 776 Б,
  0 ошибок Lua/AOB/reflection/ACCESS/Crash, `crash_dirs=0`.
- **Память/потоки (CSV 1363; steady-state ready>=180 с, n=1323):** private
  13 406,6→13 810,4 МБ (min 13 345,2/max 14 078,3/mean 13 598,0; 30-мин
  mean 13 402,5→13 513,8→13 601,3→13 850,2→13 818,6 — плато, без
  монотонной утечки), WS 18 953,4→12 040,2 МБ (min 11 599,8/max 18 980,5;
  общий пик 20 979,2), threads 190→193, handles 9142→9071; CPU процесса
  delta 26 388,3 с за 7260 с (≈3,63 ядра, весь процесс, не изолированный мод).
- **Окружение:** все флаги восстановления true, `Leftovers=[]`,
  `CleanupErrors=[]`, `GameAlive=false`; GOG runtime восстановлен на Alpha 2
  test1 (`PDANativeCore.dll` `6aeaf91f…`). Ограничения: hidden, D1 (не
  отдельный D0-тест idle-скана), FPS не измерялся; отдельный death-respawn
  PDAR-027 не выполнялся.
- **Баллы:** **81/100 (81%) без изменений**; B7 3/5; стадия 3/7 (2/7); веса
  не менялись. Статусы: PDAR-022/023/027 — GAME-PASS целевых сценариев, но не
  CLOSED (Issue/решение владельца); PDAR-030, PDAR-024/025, PDAR-001 OPEN;
  PDAR-028/029/032 не CLOSED; stable/Nexus не одобрены. Отчёт:
  `quality/results/2026-12-25-iteration-28-alpha3-visible-targeted.md`.
## Обновление итерации 29 (2026-12-25): PDAR-022/023 CLOSED после проверки критериев

- **PDAR-022 (Issue #5) — CLOSED:** критерии проверены по Alpha 3 `643ab12`:
  исправление/CI green; D0 idle 20 с (G-202q, G-206b), D0+смена мира/
  контроллера (G-209b/c), soak 7260,6 с (G-212a), матрица 16/16 (G-211a–p),
  0 ошибок/конфликтов/timeout. Ограничение: `scan=0`/CPU worker в D0
  отдельно не измерялись; остановка подтверждена кодом/host-тестами и
  поведением без потерь контекста. Issue #5 закрыт с evidence-комментарием.
- **PDAR-023 (Issue #6) — CLOSED:** GOG visible целевые ветки
  `PDA_SHADOW_SKIP real_open` (G-208f) и `AUTO_SKIP existing_pda` (G-208c/d,
  G-202p) PASS; Steam 2.1.5 ASI visible цикл G-210a PASS; 0 late shadow/
  конфликтов/timeout/ошибок. Ограничение: Steam prewindow отдельно не
  запускался (общее ядро). Issue #6 закрыт с evidence-комментарием.
- **Баллы 81/100 (81%) без изменений**; B7 3/5; стадия 3/7 (2/7); веса не
  менялись. Runtime `643ab12`, prerelease `v1.2-alpha3-test1-643ab12` без
  изменений; PDAR-027/028/029/032 не CLOSED; PDAR-030/024/025/001 OPEN;
  stable/Nexus не одобрены. Следующие проверки: death-respawn Alpha 3,
  Steam UE4SS Alpha 3, FPS/visible A/B 1.1 vs Alpha 3, ревизия остальных
  условий.