# Пооперационный учёт работ / Work items — PDA Ready — Early PDA Initialization

Дата: 2026-12-24 (итерация 22). Связанные документы: `quality/WORK_PROGRESS.md`,
`quality/TEST_MATRIX.md`, `quality/DEFECT_REGISTER.md`,
`quality/results/2026-12-24-iteration-11-d04-owner-acceptance-waivers-and-ci-hardening.md`,
`quality/results/2026-12-24-iteration-10-postidle-and-final-soak.md`,
`quality/results/2026-12-23-iteration-6-soak-and-view-lifecycle.md`,
`quality/results/2026-12-23-iteration-7-long-idle-view-lifecycle.md`,
`quality/results/2026-12-23-iteration-8-d04-review-fixes-and-steam-visible.md`.

| ID | Блок | Вес (баллы) | Заработано | Статус | Описание/цель | Доказательство | Критерий завершения | Ответственный |
|---|---|---:|---:|---|---|---|---|---|
| PDA-WI-001 | B1 | 5 | 5 | DONE | Создать репозиторий, структуру, AGENTS.md, README/CHANGELOG/notices, quality-каркас, baseline 1.1 | Коммит `ef1072a`, тег `baseline-1.1` | Репозиторий создан, файлы доступны | AI-разработчик |
| PDA-WI-002 | B1 | 5 | 5 | DONE | Настроить CI (baseline verify, package layout, Lua mocks, hygiene, native-build, package artifact) | CI run 51112413207, 51127721023, 51127876356 — success | CI зелёный на точных SHA | AI-разработчик |
| PDA-WI-003 | B2 | 10 | 10 | DONE | Аудит baseline 1.1, инвентаризация 0.1–1.1, поиск исходников (диск + GitHub), PDAR-001 + Issue #1, план | `quality/results/2026-12-22-baseline-1.1-audit.md`, `source/README.md`, Issue #1 | Отчёт сохранён, Issue создан, план предложен | AI-разработчик |
| PDA-WI-004a | B3 | 8 | 8 | DONE | Clean-room единое нативное ядро `PDANativeCore.dll`, тонкие загрузчики ASI/UE4SS, динамическое discovery без hash-гейта, сборка/verify в CI | `source/native/*`, коммит `b569d62`, CI 51127721023/51127876356, `verify_native_build.py` PASS, GOG discovery/layout smoke PASS (ASI+UE4SS) | Сборка/верификация/динамическое discovery подтверждены офлайн и в GOG smoke | AI-разработчик |
| PDA-WI-004b | B3 | 12 | 7 | PARTIAL | Довести/подтвердить полный теневой сценарий ядра в игре (prewarm `fn(manager,10)`, OpenViews insert/restore, 3/5с окно, отмены, конфликты) на GOG и Steam | Коммит `e650438`; CI 51158200283/51158223745; `quality/results/2026-12-22-iteration-3-shadow-prewarm.md`: GOG hidden-desktop CI-артефакт `e650438`, AutoShadow=1 3 с ASI+UE4SS, 5 с UE4SS, negative conflict guard; + `de3b6ba` (PDAR-002): устойчивость планировщика Tick, CI 51172263600/51172492123; GOG hidden-desktop `de3b6ba` G-104d (AutoShadow=1, 3 с, Diagnostics=1, цикл closed), G-104e (AutoShadow=0, ручной 5 с + abort), G-104f (полный профиль, UE4SS 5 с: `PDA_TICK_SLOT_REJECT` → `PDA_PREWARM_DEFER schedule_reject` → `PDA_PREWARM_OK` → цикл closed), G-104g/h (ASI 5 с diag1, 3 с diag0) PASS | Полный цикл PASS в реальной игре обеих редакций + negative controls + Steam; зачтена подтверждённая часть GOG (7/12), Steam/полная матрица/остальные negative — нет | AI-разработчик |
| PDA-WI-005a | B4 | 2 | 2 | DONE | Тонкий `main.lua` без Lua-логики, перенос конфига/планировщика в нативное ядро | `source/native/ue4ss_main.lua`, 45 Lua-тестов PASS, GOG UE4SS smoke `PDA_ADAPTER=UE4SS` | Lua-обёртка только вызывает `PDABootstrap`; ядро само читает конфиг | AI-разработчик |
| PDA-WI-005b | B4 | 18 | 8 | PARTIAL | PDAR-001 root cause + исправление/подтверждение; вернуть команды `PDAShadowTest*`/`PDAShadowAbort`; устойчивость/UX/логи; полная валидация | Коммит `17a37bf`: экспорты `PDA_LuaShadowTest3/5`/`PDA_LuaShadowAbort` (без Lua API), тонкий мост `ue4ss_main.lua`, политика команд/отказов/abort, `Diagnostics=1` (`PDA_DIAG` 5 с), 73 host + 56 Lua, CI 51166987695/51167222477; `de3b6ba`: PDAR-002 fix, CI 51172263600/51172492123; GOG hidden-desktop G-104a–e (17a37bf/de3b6ba) PASS: `PDAShadowTest` 3 с, `PDAShadowTest5`+`PDAShadowAbort`, `controller_used`, `SHADOW_ABORT_IDLE`; G-104f–j: `PDA_PREWARM_DEFER`→`PDA_PREWARM_OK`, ASI `5/1`/`3/0`, no-write `AutoShadow=0, Diagnostics=1`; PDAR-001 G-105a/b 540 с (negative survived без REPRO, positive PASS короткого soak); Issue #2 закрыт. Итерация 6: `5f875f3` — безопасная диагностика жизненного цикла `W_PDABookView_C` и `OpenViews` (`PDA_DIAG_VIEW`/`PDA_DIAG_OPENVIEWS`, без UObject-ссылок), CI 51294565844/51294821482; G-106a — чистый 2ч+ soak PDAR-001 на полном локальном профиле `de3b6ba` PASS (7200,5 с); G-106b — 30 мин диагностики `5f875f3` (`AutoShadow=0, Diagnostics=1`): 25 открытий, `NEW=1`, `GONE=0`, один экземпляр КПК переиспользован; итерация 7: G-106c (дополнительно, без баллов) — после 900,5 с простоя тот же экземпляр открыт повторно (`OPEN` t_s=1310, `NEW=1`/`GONE=0`), пересоздания виджета нет; пост-простойное закрытие не подтверждено (`probe_fail`, `live=0` в хвосте, окружение восстановлено) | Команды/Diagnostics/устойчивость/2ч+ soak GOG подтверждены; PDAR-001 root cause/Steam/исходный 101-модовый профиль/финальная валидация (10) — NOT DONE | AI-разработчик |
| PDA-WI-006 | B5 | 5 | 5 | DONE | Baseline verifier/package/Lua mocks (1.1) | Локально + CI 51112413207 | Проверки зелёные на точном SHA | AI-разработчик |
| PDA-WI-007a | B5 | 5 | 5 | DONE | Native host policy/pattern tests, `verify_native_build.py`, CI native-build clang/lld, Lua thin tests | CI 51127721023; CI 51158200283/51158223745 на `e650438`; итерация 4: 73 host/56 Lua на 17a37bf/de3b6ba (CI 51166987695, 51172263600) | Проверки зелёные на точном SHA | AI-разработчик |
| PDA-WI-007b | B5 | 5 | 3 | PARTIAL | Расширенные negative/state-machine тесты ядра и игровой regression harness | `17a37bf`: +26 host-проверок политики команд (73/73) и +11 Lua-проверок моста/API/символов (56/56), маркеры verifier (`PDA_PREWARM_DEFER`, `PDA_TICK_SLOT_REJECT count=`); тестовый драйвер команд + `pda_commands_test.ps1`/`pda_pdar001_run.ps1`/`pda_matrix_run.ps1` (временные, локально) применены в G-104a–j/G-105a/b; CI 51166987695/51172263600 | Расширенные тесты/маркеры и harness применены (3/5); финализация harness в репозитории и полная negative-матрица (2) — NOT DONE | AI-разработчик |
| PDA-WI-008a | B6 | 4 | 4 | DONE | GOG 2.1.0 hidden-desktop smoke discovery/layout/config/loader для UE4SS и ASI на CI-артефакте `b569d62` с backup/restore | `quality/results/2026-12-22-iteration-2-native-core-and-ue4ss-215.md`; сохранение/восстановление SaveGames/S2AE/модов; leftovers нет | Оба загрузчика стартуют в GOG, discovery/layout PASS, окружение восстановлено | AI-разработчик |
| PDA-WI-008b | B6 | 16 | 16 | DONE | Полная реальная матрица: AutoShadow=1 prewarm+shadow, PDAR-001 negative/positive, soak 2ч+, GOG/Steam ASI+UE4SS, backup/restore, метрики | Коммит `e650438` (G-103a–d), `de3b6ba` (G-104d/e/f–j), `17a37bf` (G-104a–c): GOG hidden команды/Diagnostics, `AutoShadow=1`+Diag 3/5 с, ручной 5 с+abort, ASI `5/1` и `3/0`, `PDA_PREWARM_DEFER`→`PDA_PREWARM_OK`, `AutoShadow=0` no-write smoke UE4SS/ASI, восстановление окружения; G-105a/b полный локальный 13-модовый профиль 540 с negative 1.1/positive 1.2 + CSV метрики; отчёты iteration 4 и 5. Итерация 6: G-106a — чистый 2ч+ soak GOG 2.1.0 hidden-desktop на полном 13-модовом профиле, `de3b6ba`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`: 7200,5 с после ready, процесс жив, цикл closed PASS, 1 транзиентный `PDA_TICK_SLOT_REJECT` пережит, 0 `PDA_PREWARM_REJECT`, 0 ошибок Lua/AOB, 0 новых CrashContext, `other_stalker_seen=false`, 1360 CSV-сэмплов (private после загрузки 14,55→14,91 ГБ, пик 15,86; WS пик 17,50, финал 11,12 ГБ; 189 threads/9105 handles), окружение восстановлено; G-106b — 30-мин диагностический прогон `5f875f3` (`AutoShadow=0, Diagnostics=1`, полный профиль): 25 открытий КПК, `NEW=1`, `GONE=0`, один экземпляр `W_PDABookView_C` переиспользован, 0 ошибок, окружение восстановлено; отчёт iteration 6. Итерация 7 (дополнительно, без баллов): G-106c — 900,5 с простоя без ввода, событий `W_PDABookView_C` нет, после простоя тот же экземпляр снова открыт (`OPEN` t_s=1310), `NEW=1`/`GONE=0`; пост-простойное закрытие не завершено (5 попыток, `probe_fail`, `live=0` в хвосте), 0 ошибок Lua/AOB, окружение восстановлено (`Leftovers=[]`) | Все требуемые строки `quality/TEST_MATRIX.md` GAME-PASS на точном SHA; зачтено 15/16: итерация 6 — 12/16 (GOG 2ч+ soak и view-lifecycle диагностика; ранее 9); +1 итерация 9 (полная GOG-hidden 16-комбинационная матрица `2bf5cd2` 16/16 PASS, workdirs 2026-12-23/24); +1 Steam ASI visible PASS (G-202h, `…034729`); +1 итерация 10 (финальный 2ч+ soak `2bf5cd2` G-106o, 7200,2 с, 1349 CSV, мир загружен, цикл closed, 0 ошибок); G-106n short post-idle PASS (без баллов). Итерация 17: G-108c (owner-approved early stop soak, 4496,1 с от ready, 0 ошибок, окружение восстановлено). Итерация 19: G-202k — **Steam 2.1.5 visible 15-мин PASS** на `3aca70d` (100-модовый Steam-профиль владельца с ключевыми модами инцидента, ручной ввод владельца, полный цикл, 0 ошибок, окружение восстановлено); `PDAR-001` CLOSED по решению/waiver владельца (исходный GOG 101-профиль ESR-076 и негативный REPRO 1.1/root cause не воспроизводились — ограничение зафиксировано). Owner waiver: полная 16-матрица/производительность/Steam ASI отдельно не измерялись | Все требуемые строки `quality/TEST_MATRIX.md` GAME-PASS на точном SHA + решение владельца 2026-12-24 (PDAR-001 CLOSED, owner waiver по 101-профилю/матрице/производительности/Steam ASI) — 16/16, DONE | Владелец + AI-разработчик |
| PDA-WI-009 | B7 | 5 | 1 | PARTIAL | Релизная упаковка 1.2 (Vortex ZIP + Source ZIP), документация RU/EN, независимая security-ревизия/waiver, prerelease + проверка публичных URL, локальные копии + `.url` | D04-ревизия (Muse Ember 1.1) проведена; отчёт и условия приняты владельцем 2026-12-24; выдан ограниченный waiver P3 PDAR-011/015/016 для внутреннего Alpha 1.2. CI-пакеты запинены, добавлены 2 Lua-проверки fallback-ветки (63 Lua PASS, 89 host, native verify PASS); CI run 51527179114 на `c2625d1` success; runtime/артефакты `2bf5cd2` не менялись; `3aca70d`: PDAR-018/019/020 исправлены, финальная дельта Muse Ember 1.1 `173ef9f..3aca70d` PASS WITH CONDITIONS принята владельцем, PDAR-018/019/020 CLOSED; GOG G-108a/b и G-108c (owner early stop) PASS; Steam G-202k (15 мин, `3aca70d`) PASS; PDAR-001 CLOSED по решению/waiver владельца; owner waiver по полной матрице/производительности/Steam ASI. Итерация 20: предрелизная сборка для Vortex — ассеты `PDA-Ready-1.2-Alpha1-ASI-test.zip` 32 788 Б `6ff0a343…`, `PDA-Ready-1.2-Alpha1-UE4SS-test.zip` 35 005 Б `dac89e2e…`, `PDA-Ready-1.2-Alpha1-Source-3aca70d.zip` 413 323 Б `ca586b10…`, `SHA256SUMS.txt`, `THIRD_PARTY_NOTICES.md`; `verify_native_build.py` PASS; GitHub prerelease `v1.2-alpha1-test-3aca70d` (release id 496084951, `prerelease=true`, «TEST CANDIDATE — NOT FINAL RELEASE»); все 5 публичных URL проверены без авторизации (HTTP 200, размер/SHA256 совпали); локальные копии + `.url` в Downloads и D storage, прежняя папка `2bf5cd2` не изменялась. **Итерация 21:** 3 GOG-теста владельца на test1 выявили **PDAR-021** (Vortex выбрал `stalker2heartofchornobyl-scripts`, не развернул `PDANativeCore.dll`; `PDA_BOOTSTRAP_FAILURE UE4SS CORE_LOAD`; G-202l FAIL, не native crash); добавлен `tools/package_native_vortex.py` (пустой `VortexComboMarker.pak` + directory entries), опубликован новый prerelease `v1.2-alpha1-test2-3aca70d` (release id 496108852, ASI 32 295 Б `33d1f4ae…`, UE4SS 35 133 Б `9f18f26f…`, Source 430 475 Б `3e7efaa2…`, SHA256SUMS/notices), все 5 публичных URL проверены HTTP 200/размер/SHA256; локальные/D-копии test2 + `.url`; test1 сохранён; **2 балла B7 за упаковку/prerelease приостановлены до подтверждения владельцем**. Итерация 22: combo-маркер переименован в уникальный `PDAReadyComboMarker.pak` (0 Б) без конфликта с ESR-ZoneRanking-Bridge; опубликован test3 `v1.2-alpha1-test3-3aca70d` (release id 496143394, ASI 32 299 Б `4527d62e…`, UE4SS 35 137 Б `bd6e2d9f…`, Source 441 214 Б `334331cd…`), публичные URL проверены HTTP 200/размер/SHA256; локальные/D-копии test3; test1/test2 сохранены | Выполнено 1/5 B7 (D04-дельта/закрытия); 2 балла упаковки/prerelease приостановлены из-за PDAR-021; исправленный test3 опубликован (уникальный маркер) и публичные URL проверены, но нужны удаление test1/test2 в Vortex, установка test3 и повторная GOG-проверка владельца с `PDA_READY`/`PDA_PREWARM_OK`; затем — восстановление 2 баллов B7, финальные ворота и явное одобрение стабильного релиза/Nexus — NOT DONE (стабильный релиз/Nexus не публиковались) | Владелец + AI-разработчик |
| **Итого** | | **100** | **79** | | | | | |

## Легенда и разделение статусов

- **Разработка:** WI-001, WI-002, WI-003, WI-004a, WI-005a, WI-006, WI-007a,
  WI-008a, WI-008b выполнены; WI-004b, WI-005b, WI-007b, WI-009 частично
  выполнены (7/12, 8/18, 3/5 и 1/5 соответственно); WI-008b закрыт решением
  владельца 2026-12-24 (16/16), WI-009 — первый prerelease test1 заменён
  исправленным `v1.2-alpha1-test2-3aca70d` из-за PDAR-021 (2 балла B7
  упаковки/prerelease приостановлены), ожидается повторная GOG-проверка
  владельца/вердикт и финальные ворота.
- **Подготовка тестов:** офлайн/CI-каркас, native-build, политика команд и
  мост Lua, а также скрытый harness (команды/soak/метрики/диагностика видов)
  созданы и применены; протокол меж-агентной очереди закреплён (`9e1d5ca`);
  финализация harness в репозитории и полная матрица ещё не завершены.
- **HOST-PASS:** baseline verifier/package, Lua-моки (56), host policy tests
  (73), native build/verify с маркерами команд/диагностики/планировщика/видов
  (`5f875f3`, CI 51294565844/51294821482), статическая проверка паттернов
  GOG 2.1.0/Steam 2.1.5 (включая FName ctor).
- **GAME-PASS:** GOG 2.1.0 hidden-desktop discovery/layout/config/loader smoke
  (UE4SS и ASI, CI-артефакт `b569d62`); GOG hidden-desktop `AutoShadow=1` 3 с
  ASI+UE4SS и 5 с UE4SS на CI-артефакте `e650438`; GOG hidden-desktop команды
  1.2 и `Diagnostics=1` на CI-артефактах `17a37bf` и `de3b6ba` (G-104a–e);
  `G-104f–j` (de3b6ba, полный профиль): UE4SS `5/0` с `PDA_PREWARM_DEFER`→
  `PDA_PREWARM_OK`, ASI `5/1` и `3/0`, no-write smoke `AutoShadow=0,
  Diagnostics=1` для UE4SS/ASI; G-105a/b — короткий 540 с full-profile
  negative (survived без REPRO ESR-076) / positive (PASS); G-106a — чистый 2ч+
  soak GOG 2.1.0 hidden-desktop на полном 13-модовом профиле (`de3b6ba`,
  `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`): 7200,5 с, цикл closed,
  1360 CSV-сэмплов, 0 ошибок/крашей, окружение восстановлено; G-106b — 30-мин
  диагностический прогон `5f875f3` (25 открытий КПК, `NEW=1`, `GONE=0`, один
  экземпляр). PDAR-001 остаётся OPEN/P1: Steam и исходный 101-модовый профиль
  не проверены.
- **Внешние блокеры:** Steam 2.1.5 hidden-desktop/UE4SS не доходит до
  Lua-модов (нужен видимый Steam-прогон по согласованию; DeskDive-сеанс после
  `physical_takeover` требует участия/решения владельца); полная 16-комбинационная
  матрица и чистые метрики производительности не выполнены; независимая
  security-ревизия не назначена (SKIPPED до новых распоряжений владельца).
  Прежние загрязнения метрик G-104f/g/h/j устранены протоколом очереди; G-106a
  выполнен без чужих Stalker2 (`other_stalker_seen=false`).

## Обновление итерации 8 (2026-12-23) — пооперационно, баллы без изменения

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-005b | B4 | 18 | 8 | PARTIAL | `a626406`/`2bf5cd2`: D04-исправления, реальный Lua-путь UE4SS через `package.searchpath`, 89 host/61 Lua, CI 51330940695/51331250305 и 51348160694/51348399448 success; GOG hidden G-106e PASS с тремя строками моста; **G-106h — PDAR-017 CLOSED (Issue #3): прямое выполнение `PDAShadowTest`/`PDAShadowAbort` в реальном UE4SS `DONE ok=true|err=nil`, `SHADOW_REFUSE controller_used`/`SHADOW_ABORT_IDLE`**. Баллы не начислены: D04-отчёт/условия не приняты владельцем; PDAR-001 root cause/101-профиль/Steam/финальная валидация впереди | принятие D04 владельцем; Steam/101-профиль/финальный soak |
| PDA-WI-007b | B5 | 5 | 3 | PARTIAL | Расширены host-тесты до 89 и Lua до 61 (path bounds, scheduler deadline/quarantine, Lua logical path/package.cpath); `verify_native_build.py` PASS в CI; отчёт `2026-12-23-D04-ai-security-review*.md` | финализация полного harness/negative-матрицы в репозитории (2) |
| PDA-WI-008b | B6 | 16 | 12 | PARTIAL | GOG: G-106d (`a626406`) PASS, G-106e (`2bf5cd2`) PASS, G-106e-neg fail-closed PASS, G-106f/G-106g — ошибки harness (не продукт), G-106h — прямой вызов команд через реальный UE4SS PASS; **Steam 2.1.5: G-202e (`2bf5cd2`, видимый, `-UserDir` одним аргументом, DeskDive) — PASS для цикла `AutoShadow=1` UE4SS: `SHADOW_MODE_FOREGROUND`, 0 ошибок Lua/AOB, временный фикс сигнатур восстановлен, окружение восстановлено на момент cleanup**; G-202c/G-202d — исторические PARTIAL/BLOCKED | Steam ASI, исходный 101-модовый профиль ESR-076, полная 16-комбинационная матрица/чистые метрики, финальный soak и сверка после чужого запуска (4) |
| PDA-WI-009 | B7 | 5 | 0 | IN PROGRESS (NOT STARTED по баллам) | Независимая D04-ревизия Muse Ember 1.1 проведена: `5f875f3` FAIL → `a626406` PASS WITH CONDITIONS → `2bf5cd2` дельта PASS WITH CONDITIONS; отчёты в `quality/results/`; P0/P1/P2 нет, остаточные P3 PDAR-011/015/016. Балл не начислен до принятия владельцем | принятие отчёта/условий D04 владельцем; релизные ворота, явное одобрение, упаковка/публикация только после них |
| **Итого** | | **100** | **74** | **74%** | +0 баллов; веса не менялись | релиз не одобрен и не публиковался |

## Обновление итерации 9 (2026-12-24): полная GOG-hidden матрица `2bf5cd2` 16/16 PASS

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-008b | B6 | 16 | 13 | PARTIAL | GOG hidden matrix `2bf5cd2`: 8/8 `AutoShadow=0` smokes PASS + 8/8 `AutoShadow=1` cycles PASS (`ASI 1/3/1, 1/3/0, 1/5/0, 1/5/1`; `UE4SS 1/3/1, 1/3/0, 1/5/0, 1/5/1`); все с восстановлением окружения; harness wake fix (`-WakeEnter` → Space; P/Esc/Enter оставляли реальный КПК/`other_view`, fail-closed timeout); +1 балл B6 | Steam ASI visible (G-202f/g PARTIAL/BLOCKED), исходный 101-модовый профиль ESR-076, чистые метрики/финальный soak (3) |
| **Итого** | | **100** | **75** | **75%** | +1 B6 (WI-008b 13/16); D04/Steam/101/soak открыты | релиз не одобрен и не публиковался |

## Обновление 2026-12-24: Steam ASI visible PASS (G-202h)

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-008b | B6 | 16 | 14 | PARTIAL | Steam 2.1.5 visible ASI AutoShadow=1 PASS (`…034729`): приватный DeskDive, `-AutoFocus`, `key p` после S2AE auto-load; `SHADOW_MODE_FOREGROUND`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`; `EnvRestored=true`, `SavedOriginalUnchanged=true`, `RuntimeClean=true`, `Leftovers=[]`, `Errors=[]`; вместе с G-202e UE4SS оба загрузчика Steam подтверждены; +1 B6 (13→14/16) | исходный 101-модовый профиль ESR-076, финальный soak/чистые метрики `2bf5cd2`, G-106c (2) |
| **Итого** | | **100** | **76** | **76%** | +1 B6; D04/Steam/101/soak открыты | релиз не одобрен и не публиковался |

## Изменения объёма/весов

- 2026-12-22 (итерация 1): первичная фиксация блоков и весов (100 баллов).
- 2026-12-22 (итерация 2): веса блоков B1–B7 **не менялись** (10/10/20/20/15/20/5);
  для прозрачности операции внутри B3/B4/B5/B6 разделены на подоперации a/b без
  изменения суммарных весов блоков.
- 2026-12-22 (итерация 3): веса не менялись; частично начислено 6/12 по
  `PDA-WI-004b` и 5/16 по `PDA-WI-008b` за подтверждённый реальной игрой
  GOG-объём (CI-артефакт `e650438`); оставшиеся критерии (Steam, PDAR-001,
  soak/метрики, остальные negative/config/команды) не засчитаны.
- 2026-12-23 (итерация 4): веса не менялись; +12 (55→67): B3 +1 (`de3b6ba`,
  PDAR-002 устойчивость планировщика), B4 +5 (`17a37bf`: команды/Diagnostics/
  мост/политика + game G-104a–e), B5 +3 (73 host/56 Lua/маркеры/harness),
  B6 +3 (GOG hidden `17a37bf`/`de3b6ba` команды+Diagnostics, короткий 540 с
  full-profile negative/positive, CSV-метрики); 2ч+ soak, Steam, полная
  матрица и независимая ревизия не засчитаны.
- 2026-12-23 (итерация 5, старая схема скриптов без DeskDive): веса не
  менялись; +1 (67→68): B6 +1 (`PDA-WI-008b` 9/16) за дополнительные
  конфигурации ASI/UE4SS на `de3b6ba` и игровое подтверждение
  `PDA_PREWARM_DEFER`→`PDA_PREWARM_OK` на полном профиле; 2ч soak (блокер:
  параллельный Stalker2/мало RAM), Steam, полная матрица и независимая
  ревизия не засчитаны.
- 2026-12-23 (итерация 6): веса не менялись; +6 (68→74): B4 +3
  (`PDA-WI-005b` 8/18) за чистый 2ч+ soak PDAR-001 на GOG full-local профиле
  (`de3b6ba`, G-106a) и безопасную диагностику жизненного цикла КПК
  (`5f875f3`, G-106b); B6 +3 (`PDA-WI-008b` 12/16) за тот же чистый 2ч+ soak с
  метриками и 30-мин диагностический прогон `5f875f3`; не засчитаны Steam 2.1.5,
  исходный 101-модовый профиль, полная 16-комбинационная матрица/чистая
  производительность, независимая security-ревизия и релиз (итого остаётся
  26 баллов).
- 2026-12-23 (итерация 7): веса и баллы **не менялись** (74/100, +0); G-106c
  (900,5 с простоя, `5f875f3`, полный профиль) подтвердил переиспользование
  того же экземпляра `W_PDABookView_C` после простоя (`NEW=1`, `GONE=0`), но
  пост-простойное закрытие не завершено (`probe_fail`, `live=0` в хвосте,
  окружение восстановлено); предварительный запуск harness `…-134254` — ошибка
  harness до готовности контроллера (не дефект продукта). Баллы не начислены,
  так как новых критериев допуска не закрыто; открыты пост-простойный
  контроль/смена контекста, Steam, исходный профиль и полная матрица.
- 2026-12-23 (итерация 8): веса и баллы не менялись (74/100, +0). Независимая
  D04-ревизия (Muse Ember 1.1) проведена; исправления `a626406`/`2bf5cd2`
  пересмотрены (PASS WITH CONDITIONS, P0/P1/P2 нет), остаточные P3 PDAR-011/015/016;
  D04 не принят владельцем — балл B7 не начислен. GOG hidden G-106d/G-106e PASS,
  G-106e-neg fail-closed PASS, G-106f ошибка harness; видимый Steam G-202c —
  PARTIAL/BLOCKED (ошибка аргумента `-UserDir`, DeskDive `paused оператором`),
  выявлен и исправлен PDAR-017 (реальный Lua-путь UE4SS, Issue #3) с
  подтверждением в G-106e. Окружение Steam/GOG восстановлено; отчёт итерации 8
  сохранён.
- 2026-12-24 (итерации 9–10): веса не менялись; +2 B6 (74→76: матрица 16/16 и Steam ASI visible; 76→77: финальный 2ч+ soak `2bf5cd2` G-106o). G-106n (короткий пост-простойный контроль закрытия/контекста) — PASS без баллов (дополнительное доказательство). Остаются: исходный 101-модовый профиль ESR-076 (1 балл B6, внешний BLOCKED), D04/B7 (5 баллов) — принятие владельцем/релизные ворота; PDAR-001 OPEN/P1; релиз не публиковался.

- 2026-12-24 (итерация 11): веса не менялись; +1 B7 (77→78: `PDA-WI-009` 1/5) за принятие владельцем отчёта D04 и ограниченный waiver остаточных P3 (`PDAR-011/015/016`) для внутреннего Alpha 1.2; waiver не разрешает публичный релиз и не распространяется на будущие сборки. CI apt-пакеты запинены, добавлены 2 Lua-теста fallback-ветки (63 Lua PASS, 89 host, native verify PASS; CI 51527179114 на `c2625d1`); runtime/артефакты `2bf5cd2` не менялись. Остаток B7 — 4/5 (релизная упаковка/документация/prerelease/одобрение); PDAR-001 OPEN/P1.

## Обновление итерации 10 (2026-12-24): G-106n и финальный 2ч+ soak `2bf5cd2` (G-106o)

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-008b | B6 | 16 | 15 | PARTIAL | G-106n (`2bf5cd2`, `AutoShadow=0, Diagnostics=1`, 2+2 цикла, 240,3 с простоя): пост-простойное открытие/закрытие того же экземпляра подтверждено, `post_context_stable=true`, 0 ошибок, окружение восстановлено; ограничение harness wake (ручной повтор после готовности S2AE). G-106o (`2bf5cd2`, полный локальный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, 7200 с): **PASS**, 7200,2 с после ready (7223,1 с всего), мир загружен, цикл `PDA_PREWARM_OK`→`SHADOW_BEGIN_3000MS`→`PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`; 1349 CSV, 0 ошибок Lua/AOB/`ACCESS_VIOLATION`/CrashContext, `other_stalker_seen=false`; 1 транзиентный `PDA_TICK_SLOT_REJECT` пережит; при cleanup сохранения восстановлены из pre-test backup (`GOGSavesRestored=true`), runtime/logs/configs восстановлены. Неудачные harness-попытки (`…043537`, `…044247`, `…061314`) сохранены и не зачтены. +1 B6 (14→15/16) | исходный 101-модовый профиль ESR-076 (1) — BLOCKED/внешний материал; D04/B7 и релиз — отдельные ворота |
| **Итого** | | **100** | **77** | **77%** | +1 B6 (15/16); G-106n без баллов; веса не менялись | релиз не одобрен и не публиковался |

## Обновление итерации 11 (2026-12-24): D04 принят владельцем, ограниченный waiver, CI-hardening и Lua-тест

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-009 | B7 | 5 | 1 | PARTIAL | Владелец 2026-12-24 принял отчёт D04 и условия ревизора, выдал ограниченный waiver P3 PDAR-011/015/016 для внутреннего Alpha 1.2 (не разрешение на релиз и не на будущие сборки). CI: раннеры `ubuntu-24.04`, apt-пакеты закреплены (`lua5.4=5.4.6-3build2`, `liblua5.4-0=5.4.6-3build2`, `lld=1:18.0-59~exp2`, `lld-18=1:18.1.3-1ubuntu1`), лишние apt-пакеты убраны. Lua-тесты: +2 проверки fallback-ветки (63 passed, 0 failed). CI run 51527179114 на `c2625d1` success: 89 host, 63 Lua, `NATIVE BUILD VERIFY: PASS`. Runtime/артефакты `2bf5cd2` без изменений; промежуточные неудачные CI-раны сохранены | Релизная упаковка RU/EN, prerelease/публичные URL, финальные ворота и явное одобрение владельца — NOT DONE (4/5 B7) |
| PDA-WI-007b | B5 | 5 | 3 | PARTIAL | Дополнительно (без баллов): +2 Lua-проверки ветки нестандартного bootstrap fallback; 63 Lua PASS в CI; финализация harness/negative-матрицы в репо остаётся | 2 балла B5 не начислены |
| **Итого** | | **100** | **78** | **78%** | +1 B7 (WI-009 1/5); веса не менялись | релиз не одобрен и не публиковался |

## Обновление итерации 12 (2026-12-24): документация RU/EN и G-106p (900 с простоя)

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-008b | B6 | 16 | 15 | PARTIAL | G-106p (`2bf5cd2`, UE4SS, полный локальный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=0, Diagnostics=1`, 2+2 цикла, 900,4 с простоя, workdir `…100505`): **PASS** — тот же экземпляр `406818:143213` открыт/закрыт после простоя, `OPEN/CLOSE=5/5`, `NEW=1`, `GONE=0`, `post_context_stable=true` (`live=1 stable=239`), 0 ошибок Lua/AOB/CrashContext, окружение восстановлено. Остаток G-106c закрыт; неудачные harness-попытки (`…095129`, `…095537`, `…100003`) до зондов не зачтены. Без баллов | исходный 101-модовый профиль ESR-076 (1) — BLOCKED; D04/B7 принятие уже выполнено, но релизные ворота впереди |
| PDA-WI-009 | B7 | 5 | 1 | PARTIAL | Обновлены `README.md`, `CHANGELOG.md`, `docs/TESTING.md` под текущий статус 1.2 Alpha 1 (обе редакции, установка, конфиги, `PDAReady.log`, ограничения, D04-решение); docs-коммит `554a934`, CI 51529831323 success. Баллы не менялись | релизная упаковка, prerelease/публичные URL, финальные ворота и явное одобрение владельца (4/5 B7) |
| **Итого** | | **100** | **78** | **78%** | +0 баллов; веса не менялись | релиз не одобрен и не публиковался |

## Обновление итерации 13 (2026-12-24): D04-остаток P3 исправлен в исходниках `173ef9f` (без изменения баллов)

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-009 | B7 | 5 | 1 | PARTIAL | `PDAR-011/015/016` исправлены в исходниках нового dev-SHA `173ef9f` (коммиты `994e4a5`, `a9b7de7`, `173ef9f`): per-line атомарный лог, канонический Lua fallback без traversal (+4 negative Lua-теста, 65 Lua), `-fstack-protector-strong` с self-contained canary и случайной cookie на модуль, проверка SSP в `build.sh`. CI push 51541357061 + dispatch 51541657978 success: 89 host, 65 Lua, `NATIVE BUILD VERIFY: PASS`; Windows host-load smoke `173ef9f` без падений (не игра). `2bf5cd2` и его игровые доказательства не менялись | Независимая D04-дельта-ревизия нового SHA и игровая проверка (GOG/Steam/soak); релизная упаковка/prerelease/публичные URL/явное одобрение владельца — NOT DONE; новых баллов нет (1/5 B7) |
| PDA-WI-007b | B5 | 5 | 3 | PARTIAL | Расширены Lua-тесты (`65 passed` в CI): negative-проверки неканонического/traversal bootstrap-пути, отсутствие загрузки/регистрации; Windows host-load smoke `173ef9f` подтвердил загрузку DLL/старт worker/строки лога; новых баллов нет | Финализация harness/negative-матрицы в репозитории и игровая negative-матрица нового SHA — NOT DONE (2 балла B5 не начислены) |
| **Итого** | | **100** | **78** | **78%** | +0 баллов; веса не менялись; `PDAR-011/015/016` не CLOSED до ревизии/игры | релиз не одобрен и не публиковался |

## Обновление итерации 14 (2026-12-24): GOG hidden-циклы dev-SHA `173ef9f` (UE4SS и ASI; без изменения баллов)

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-009 | B7 | 5 | 1 | PARTIAL | G-107a (UE4SS) и G-107b (ASI) — **PASS** на dev-SHA `173ef9f` в GOG 2.1.0 hidden-desktop, полный локальный 13-модовый профиль, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`: `cycle_done` 124,5 с UE4SS и 130,8 с ASI; `PDAReady.log` 62/64 строки все CRLF, `PDA_ADAPTER=UE4SS/ASI`, полный теневой цикл, 0 ошибок; `UE4SS.log` 3 строки моста; сохранения/окружение восстановлены (`*Restored=true`, `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`). G-107a-fail — ошибка harness `PostKey` (`System.Object[]`), не продукт, не зачтена, окружение восстановлено. Баллы не менялись | Независимая D04-дельта-ревизия нового SHA, Steam/2ч+ soak нового SHA, релизная упаковка/prerelease/явное одобрение владельца — NOT DONE (1/5 B7); PDAR-001 OPEN/P1 |
| PDA-WI-008b | B6 | 16 | 15 | PARTIAL | Дополнительное игровое доказательство нового dev-SHA (не заменяет `2bf5cd2`): G-107a/107b PASS для GOG hidden UE4SS/ASI сценария; без баллов | Исходный 101-модовый профиль ESR-076 (1) — BLOCKED; Steam hidden/101/полная матрица/Steam soak — NOT RUN/BLOCKED |
| **Итого** | | **100** | **78** | **78%** | +0 баллов; веса не менялись | релиз не одобрен и не публиковался |

## Обновление итерации 15 (2026-12-24): независимая D04-дельта-ревизия Muse Ember 1.1 (без изменения баллов)

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-009 | B7 | 5 | 1 | PARTIAL | **Muse Ember 1.1**, отдельная модель/агент, read-only: дельта `2bf5cd2..173ef9f` — **PASS WITH CONDITIONS**; новых P0/P1/P2 нет; `PDAR-015/016/011` исправлены в объёме дельты (source+CI/host+GOG hidden G-107a/b), не CLOSED до принятия отчёта владельцем; остаточные P3 R-04/R-05/R-06 зарегистрированы как PDAR-018/019/020 (OPEN). Внешние ворота: Steam 2.1.5/2ч+ soak/полная матрица на `173ef9f`, PDAR-001 OPEN/P1. Баллы не менялись | Принятие отчёта владельцем; исправить или подтвердить waiver PDAR-018/019/020; Steam/soak/матрица нового SHA; релизная упаковка/prerelease/публичные URL/явное одобрение владельца — NOT DONE (1/5 B7) |
| **Итого** | | **100** | **78** | **78%** | +0 баллов; веса не менялись; ревизия не разрешает релиз | релиз не одобрен и не публиковался |

## Обновление итерации 16 (2026-12-24): `3aca70d` — PDAR-018/019/020, финальная ревизия Muse Ember 1.1, GOG G-108a/b (без изменения баллов)

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-009 | B7 | 5 | 1 | PARTIAL | Владелец 2026-12-24 принял отчёт по `173ef9f` — `PDAR-011/015/016` CLOSED. В `3aca70d` исправлены `PDAR-018/019/020` (слоты лога под `log_slot_lock` + idle-reuse; абсолютный/dot-free Lua-путь +6 negative-тестов; ASM-проверки SSP трёх TU + PE-верификатор 33/1/2). CI 51551636305: 89 host, 71 Lua, `NATIVE BUILD VERIFY: PASS`; dispatch 51551851855 success (ASI ZIP `6ff0a343…`, UE4SS `dac89e2e…`, core `790a64ab…`); host-load PASS. Финальная ревизия Muse Ember 1.1 `173ef9f..3aca70d` — **PASS WITH CONDITIONS**, новых P0/P1/P2 нет; `PDAR-018/019/020` FIXED, ждут принятия отчёта владельцем. GOG hidden G-108a UE4SS PASS (125,5 с, 62 строки CRLF, transient tick/defer пережит) и G-108b ASI PASS (138,5 с, 65 строк CRLF), окружение восстановлено. Баллы не менялись | Принятие финального отчёта владельцем (закрытие PDAR-018/019/020); внешние ворота Steam 2.1.5/2ч+ soak/полная матрица/производительность на `3aca70d`; PDAR-001 OPEN/P1; релизная упаковка/prerelease/публичные URL/явное одобрение владельца — NOT DONE (1/5 B7) |
| PDA-WI-008b | B6 | 16 | 15 | PARTIAL | Дополнительное игровое подтверждение `3aca70d` (не заменяет `2bf5cd2`): G-108a/G-108b PASS для GOG hidden UE4SS/ASI; без баллов | Исходный 101-модовый профиль ESR-076 (1) — BLOCKED; Steam hidden/101/полная матрица/Steam soak — NOT RUN/BLOCKED |
| **Итого** | | **100** | **78** | **78%** | +0 баллов; веса не менялись; ревизия не разрешает релиз | релиз не одобрен и не публиковался |

## Обновление итерации 17 (2026-12-24): GOG hidden soak `3aca70d` с owner-approved early stop (без изменения баллов)

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-008b | B6 | 16 | 15 | PARTIAL | G-108c (`3aca70d`, UE4SS, GOG 2.1.0 hidden, полный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, лимит 7200 с): **PASS (owner-approved early-stop soak)** — `Phase=owner_early_stop`, **4496,1 с от ready** (~74,9 мин; всего 4530,9 с; полные 7200 с не выдержаны); 848 CSV; `PDAReady.log` 942 строки все CRLF, 0 ошибок/`PDA_*REJECT`; `PDA_DIAG` 895, `state=0 live=1 stable=452`; `UE4SS.log` 129 752 Б, 3 строки моста, 0 Lua/AOB/reflection/ASSERT ошибок; полный теневой цикл; private 14 572→14 956 МБ (без монотонной утечки, в пределах baseline), WS 20 323→14 103 МБ, threads 190–191, handles 9075–9086; сохранения/окружение восстановлены. Вспомогательный монитор harness дал сбой на 30-й мин (снимок снят вручную на ~74-й мин); после проверки — штатная остановка по флагу. Без баллов | Исходный 101-модовый профиль ESR-076 (1) — BLOCKED; полные 7200 с на `3aca70d` не выдержаны (owner early stop); Steam 2.1.5/полная матрица/производительность — NOT RUN/BLOCKED; PDAR-001 OPEN/P1 |
| **Итого** | | **100** | **78** | **78%** | +0 баллов; веса не менялись; релиз не одобрен | релиз не одобрен и не публиковался |

## Обновление итерации 18 (2026-12-24): Steam 2.1.5 visible 15-мин попытки `3aca70d` (полный цикл не выполнен; без изменения баллов)

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-009 | B7 | 5 | 1 | PARTIAL | Владелец считает 7200 с на `3aca70d` выполненными (owner early stop G-108c). Steam 2.1.5 visible 15 мин UE4SS на `3aca70d` с текущим ~100-модовым Steam-профилем: G-202i (P отправлен рано, timeout 913,7 с) и G-202j (P после splash 14:19:39, экран загрузки/совет №77, затем снова титульный экран, timeout 903,9 с; мир/HUD не загрузились, `hud_not_ready`→`PDA_SHADOW_TIMEOUT`); продукт без ошибок Lua/AOB/reflection/ACCESS, 3 строки моста, 0 падений; окружение/сохранения/логи восстановлены, Steam runtime чист. Полный Steam-цикл, матрица, производительность и `PDAR-001` не закрыты; нужно решение владельца (fail-closed smoke waiver или диагностика 100-модового профиля) | Принять/отклонить финальный отчёт Muse Ember 1.1 (PDAR-018/019/020); Steam 2.1.5 полный цикл/матрица/производительность; PDAR-001 OPEN/P1; релизная упаковка/prerelease/явное одобрение — NOT DONE (1/5 B7) |
| PDA-WI-008b | B6 | 16 | 15 | PARTIAL | Дополнительно: G-108c owner-approved early-stop soak PASS; Steam visible 15-мин smoke G-202i/j — продукт без ошибок/fail-closed, но без мирового цикла; без баллов | Исходный 101-модовый профиль ESR-076 (1) — BLOCKED; Steam full/101/матрица/soak — NOT RUN/BLOCKED |
| **Итого** | | **100** | **78** | **78%** | +0 баллов; веса не менялись; релиз не одобрен | релиз не одобрен и не публиковался |

## Обновление итерации 19 (2026-12-24): Steam 2.1.5 visible 15 мин PASS (G-202k), закрытие PDAR-018/019/020 и PDAR-001, owner waiver

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-008b | B6 | 16 | 16 | DONE | **G-202k PASS** (Steam 2.1.5 visible UE4SS, `3aca70d` artifact `dac89e2e…`, текущий ~100-модовый Steam-профиль владельца, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, 15 мин; владелец нажал клавишу сам, `keys=0`): `Phase=success`, 904,0 с, цикл завершён на 203,3 с; `PDAReady.log` 241 строка все CRLF; `PDA_READY`→3 `PDA_REFLECT_FUNCTION`→3 `PDA_CONTEXT_STABLE`→`AUTO_QUEUED`→`PDA_PREWARM_OK`→`SHADOW_BEGIN_3000MS`→`SHADOW_MODE_FOREGROUND`→`PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`; `PDA_DIAG` 174, 2 записи `PDA_DIAG_OPENVIEWS` (`count=1 cap=2`); 15 транзиентных `PDA_TICK_SLOT_REJECT` пережиты, 0 reject/timeout/conflict/exception; `UE4SS.log` 119 614 Б, 3 строки моста, 0 ошибок Lua/AOB/reflection/SNAPSHOT/ACCESS/Fatal; `FJSTART player found=1`, `page 'My Faction' built=1`, `FMTX` 156/169 cells live `source game`; окружение восстановлено (`SavedOriginalUnchanged=true`, `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `Errors=[]`, `EnvRestored=true`), Steam runtime чист, `Stalker2*` 0, очередь `idle`. G-202i/j сохранены как неудачные harness-попытки. Ранее: G-108c owner-approved early-stop soak PASS (4496,1 с). `PDAR-001` CLOSED по решению/waiver владельца (позитивный Steam-цикл; исходный GOG 101-профиль/негативный REPRO 1.1 не воспроизводились — ограничение). Owner waiver по полной 16-матрице/производительности/Steam ASI (отдельно не измерялись) | Закрыто 16/16 решением владельца 2026-12-24 (G-202k PASS + owner waiver) |
| PDA-WI-009 | B7 | 5 | 1 | PARTIAL | Финальный отчёт Muse Ember 1.1 по `173ef9f..3aca70d` (`PASS WITH CONDITIONS`) принят владельцем; `PDAR-018/019/020` CLOSED; `PDAR-001` CLOSED по решению/waiver владельца; G-202k PASS. Баллы B7 не менялись | Релизная упаковка RU/EN, prerelease/публичные URL, финальные ворота и явное одобрение владельца — NOT DONE (1/5 B7); релиз не одобрен и не публиковался |
| **Итого** | | **100** | **79** | **79%** | +1 B6 (`PDA-WI-008b` 15→16/16); веса не менялись; `PDAR-018/019/020` и `PDAR-001` CLOSED по решению/waiver владельца; релиз не одобрен | релиз не одобрен и не публиковался |

## Обновление итерации 20 (2026-12-24): предрелизная сборка 1.2 Alpha 1 для Vortex, GitHub prerelease, проверка публичных URL

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-009 | B7 | 5 | 3 | PARTIAL | Владелец поручил предрелизную сборку для Vortex для проверки GOG 10–15 мин (разрешение на test candidate/prerelease, не стабильный релиз/Nexus). Собраны/проверены (`verify_native_build.py` PASS, свежие CI-артефакты `3aca70d`): `PDA-Ready-1.2-Alpha1-ASI-test.zip` 32 788 Б `6ff0a343…`, `PDA-Ready-1.2-Alpha1-UE4SS-test.zip` 35 005 Б `dac89e2e…`, `PDA-Ready-1.2-Alpha1-Source-3aca70d.zip` 413 323 Б `ca586b10…`, `SHA256SUMS.txt`, `THIRD_PARTY_NOTICES.md`. Опубликован GitHub prerelease `v1.2-alpha1-test-3aca70d` (annotated tag `12240d2d…` → `c1c6eb6`, release id `496084951`, `prerelease=true`, «TEST CANDIDATE — NOT FINAL RELEASE»), RU/EN notes; все 5 публичных URL проверены без авторизации (HTTP 200, размер/SHA256 совпали). Локальные копии + `.url` в `Downloads\PDA-Ready-1.2-Alpha1-test-3aca70d` и `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-test-3aca70d`; SHA256SUMS проверены; папка `2bf5cd2` не изменялась | Остаётся 2/5 B7: GOG-проверка владельца 10–15 мин и его вердикт; финальные релизные ворота и явное одобрение стабильного релиза/Nexus — NOT DONE (стабильный релиз/Nexus не публиковались) |
| **Итого** | | **100** | **81** | **81%** | +2 B7 (`PDA-WI-009` 1→3/5); веса не менялись; опубликован только тестовый prerelease, не финальный релиз; стабильный релиз/Nexus не одобрены и не публиковались | Ожидается GOG-проверка владельца/вердикт и финальные ворота; релиз не одобрен |

## Обновление итерации 21 (2026-12-24): PDAR-021 (Vortex test1 не разворачивал ядро), исправление упаковки, test2; 2 балла B7 приостановлены

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-009 | B7 | 5 | 1 | PARTIAL | 3 GOG-теста владельца на test1: `PDAReady.log` только `PDA_BOOTSTRAP_FAILURE UE4SS CORE_LOAD`, Vortex выбрал `stalker2heartofchornobyl-scripts` (`added=3`) и не развернул `PDANativeCore.dll`, prewarm не выполнялся; **PDAR-021** (Issue #4, G-202l FAIL — упаковка/Vortex, не native crash). Исправление: `tools/package_native_vortex.py` (пустой `Stalker2/Binaries/Win64/VortexComboMarker.pak` 0 Б + явные directory entries + проверка combo-условий), runtime `3aca70d` без изменений. Опубликован новый prerelease `v1.2-alpha1-test2-3aca70d` (tag `93fc1303…` → `13cfc63`, CI 51588188659 success; release id `496108852`, `prerelease=true`, test candidate not final release): ASI 32 295 Б `33d1f4ae…`, UE4SS 35 133 Б `9f18f26f…`, Source 430 475 Б `3e7efaa2…`, SHA256SUMS, notices; все 5 публичных URL проверены без авторизации (HTTP 200, размер/SHA256), локальные/D-копии + `.url`; test1/его папки сохранены. 2 балла B7 за упаковку/prerelease приостановлены (81→79/100) до подтверждения владельцем | PDAR-021 не CLOSED: требуется удалить/отключить test1 в Vortex, установить test2 (UE4SS/ASI), проверить GOG и лог (`PDANativeCore.dll` на месте, `PDA_DISCOVERY_BEGIN`→`PDA_DISCOVERY_OK`→`PDA_READY`/`PDA_PREWARM_OK`, без `CORE_LOAD`); после подтверждения — восстановить 2 балла B7 (до 3/5), затем финворота/одобрение стабильного релиза/Nexus — NOT DONE |
| **Итого** | | **100** | **79** | **79%** | 79/100 (ранее 81; 2 балла B7 приостановлены из-за PDAR-021); веса не менялись; стабильный релиз/Nexus не публиковались | Ожидается повторная GOG-проверка владельца на исправленном test3; релиз не одобрен |

## Обновление итерации 22 (2026-12-24): уникальный combo-маркер `PDAReadyComboMarker.pak`, test3 (баллы без изменений)

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-009 | B7 | 5 | 1 | PARTIAL | По запросу владельца combo-маркер переименован в уникальный `Stalker2/Binaries/Win64/PDAReadyComboMarker.pak` (0 Б), чтобы не конфликтовать с `ESR-ZoneRanking-Bridge` (`VortexComboMarker.pak`); `tools/package_native_vortex.py` обновлён; опубликован test3 `v1.2-alpha1-test3-3aca70d` (tag→`88cc696`, CI 51593017312 success; release id `496143394`, `prerelease=true`, test candidate not final release): ASI 32 299 Б `4527d62e…`, UE4SS 35 137 Б `bd6e2d9f…`, Source 441 214 Б `334331cd…`; все 5 публичных URL проверены без авторизации (HTTP 200/размер/SHA256); локальные/D-копии test3 + `.url`; test1/test2 сохранены. Баллы без изменений | 2 балла B7 остаются приостановленными до проверки владельцем: удалить test1/test2 в Vortex, установить test3, GOG-тест 10–15 мин, `PDA_DISCOVERY_BEGIN`→`PDA_DISCOVERY_OK`→`PDA_READY`/`PDA_PREWARM_OK` в `PDAReady.log` без `CORE_LOAD`; затем восстановление B7 до 3/5, финальные ворота/одобрение — NOT DONE |
| **Итого** | | **100** | **79** | **79%** | Без изменения баллов (79/100; 2 B7 приостановлены); веса не менялись; стабильный релиз/Nexus не публиковались | Ожидается проверка test3 владельцем; релиз не одобрен |

## Обновление итерации 23 (2026-12-24): 1.2 Alpha 2 dev — PDAR-022/023 исправлены в исходниках и CI, PDAR-024/025 открыты (баллы без изменений)

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-007b | B5 | 5 | 3 | PARTIAL | Host-проверок стало 108 (+12: `pda_worker_sleep_ms`, `SH_CONFLICT`→50 мс, `pda_auto_skip_for_real_open`; +7: `pda_scan_registry_compatible` рост/chunks/уменьшение); первый CI run 51607739252 на `6626732` — FAIL теста pacing (1/101, сохранён), исправлено `30c0a61`; CI push 51607913163 — success (101 host, 71 Lua, native verify PASS); dispatch 51608200459 — success (ASI stage 33 881 Б `66f3ced6…`, UE4SS 36 098 Б `fd8b3757…`, core 63 488 Б `28cdb51b…`, SSP 35/1/2); host-load smoke PASS без игры; после GOG hidden fail (PDAR-026) — `cc53fc7`: CI push 51611611562 success (108 host), dispatch 51611757583 success (ASI 33 886 Б `56a8c364…`, UE4SS 36 103 Б `f8ec5118…`, core 63 488 Б `6aeaf91f…`, SSP 35/1/2) | Игровая negative/positive проверка Alpha 2 на профиле после PDAR-026 и независимая ревизия — ожидает/частично NOT RUN; 2 балла B5 не начислены |
| PDA-WI-009 | B7 | 5 | 1 | PARTIAL | Зарегистрированы PDAR-022..025 (Issues #5–#8) до исправлений, затем PDAR-026 (Issue #9) по GOG hidden fail; Alpha 2 runtime: остановка idle-скана + `PDA_CONTEXT_LOST`/лёгкая проверка bindings (PDAR-022), auto-skip `AUTO_SKIP existing_pda`/`PDA_SHADOW_SKIP real_open` (PDAR-023), append-only рост `GUObjectArray` (PDAR-026), `PDA_PERF` при `Diagnostics=1`, версия `1.2 Alpha 2`, обновлены README/CHANGELOG/source native README/CI/verifier; **D04-дельта-ревизия `3aca70d..cc53fc7` (OFF-034, Qwen4 Max, отдельный агент/вендор) — PASS WITH CONDITIONS, новых P0/P1/P2 нет; P3 R-07/R-08/R-09 зарегистрированы как PDAR-027/028/029 (OPEN)**; PDAR-022/023/026 — FIXED-SOURCE + HOST-PASS/CI + GAME-PASS соответствующих сценариев/ветки, не CLOSED до принятия владельцем/выполнения условий; PDAR-024 OPEN/BLOCKED; PDAR-025 OPEN (FPS, причина не подтверждена); PDAR-021 не CLOSED; GOG hidden Alpha 2: G-202m (`30c0a61`) FAIL `cycle_timeout`/PDAR-026, G-202n (`cc53fc7`) PARTIAL, **G-202o PASS `cycle_done`**, **G-202p PASS `skip_done`** (`AUTO_SKIP existing_pda`), **G-202q PASS `cycle_done_idle`** (D0 + 20 с idle), **G-202r PASS `cycle_done` (ASI, `PDA_ADAPTER=ASI`, 104,4 с)**; ветка `PDA_SHADOW_SKIP real_open` в prewindow, respawn/смена контроллера, D0+смена мира, Steam Alpha 2 — NOT RUN; prerelease Alpha 2 не публиковался | Принятие отчёта D04 и условий владельцем; целевые сценарии (D0+смена мира, `PDA_SHADOW_SKIP real_open`, respawn), Steam/внешние ворота; решение по PDAR-024/025 и PDAR-027..029, подтверждение PDAR-021 → восстановление 2 B7 (до 3/5) и финальные ворота/одобрение — NOT DONE; стабильный релиз/Nexus не одобрены |
| **Итого** | | **100** | **79** | **79%** | Без изменения баллов (79/100; веса не менялись; 2 B7 приостановлены); Alpha 2 — dev, не релиз | Ожидаются игровые/D04 проверки Alpha 2 и решение владельца; релиз не одобрен |

## Обновление после решения владельца (2026-12-24, Alpha 2): D04 принят для теста, PDAR-021 закрыт, +2 B7

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-009 | B7 | 5 | 3 | PARTIAL | Владелец принял D04-дельта-ревизию Alpha 2 (`3aca70d..cc53fc7`, OFF-034, Qwen4 Max, PASS WITH CONDITIONS) для внутреннего тестирования с условиями; **PDAR-021 CLOSED** (Issue #4 закрыт, comment 8039214567; test3 подтверждён логами и владельцем) — восстановлены 2 приостановленных балла B7 (1→3/5); условия до stable: PDAR-024/025 и P3 PDAR-027/028/029 (OPEN), целевые сценарии (D0+смена мира, `PDA_SHADOW_SKIP real_open` prewindow, respawn/смена контроллера), Steam/внешние ворота; Alpha 2 не публиковался | Финальные ворота и явное одобрение стабильного релиза/Nexus — NOT DONE; тестовый prerelease Alpha 2 — после оставшихся доступных hidden-проверок; PDAR-022/023/026 не CLOSED до выполнения критериев и принятия |
| **Итого** | | **100** | **81** | **81%** | +2 B7 (PDA-WI-009 1→3/5; PDAR-021 CLOSED); веса не менялись; 79→81/100; Alpha 2 — dev, не релиз; стабильный релиз/Nexus не одобрены | Остаются условия до stable, целевые сценарии и финальные ворота |

## Обновление итерации 24 (2026-12-24): тестовый prerelease Alpha 2 test1 (`cc53fc7`), баллы без изменений (81/100)

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-009 | B7 | 5 | 3 | PARTIAL | Опубликован test candidate `v1.2-alpha2-test1-cc53fc7` (tag→`bb1022c`, release id `496349027`, prerelease=true, not final release): ASI ZIP 33 409 Б `099e8f33…`, UE4SS ZIP 36 247 Б `616f75ba…`, Source ZIP 506 270 Б `5f0a3a08…`, SHA256SUMS 399 Б `e559f538…`, notices 1 687 Б `eb552c81…`; все 5 публичных URL без авторизации HTTP 200/размер/SHA256; локальные/D-копии 12 файлов + `.url`; старые test1/test2/test3 не изменялись; release page HTTP 200; уникальный combo-маркер `PDAReadyComboMarker.pak`; core 63 488 Б `6aeaf91f…`. GOG hidden Alpha 2: G-202p/q/r PASS (см. матрицу); G-202s INVALID/harness timing miss; PDAR-021 CLOSED; D04 принят владельцем для внутреннего теста с условиями | Видимый тест владельца GOG/Steam (вкладки/задержка/FPS/стабильность), целевые сценарии D0+смена мира, `PDA_SHADOW_SKIP real_open` prewindow, respawn/контроллер, Steam Alpha 2; условия до stable PDAR-024/025/027..029; PDAR-022/023/026 не CLOSED; финальные ворота и явное одобрение stable/Nexus — NOT DONE; новых баллов нет |
| **Итого** | | **100** | **81** | **81%** | Без изменения баллов (81/100; B7 3/5); веса не менялись; Alpha 2 test1 — тестовый prerelease, не stable/Nexus | Ожидается видимый тест владельца и выполнение условий до stable |

## Обновление итерации 25 (2026-12-25): dev 1.2 Alpha 3 (P3 D04 fixes), баллы без изменений

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-009 | B7 | 5 | 3 | PARTIAL | Dev `643ab12` (`1.2 Alpha 3`): исправлены PDAR-027 (auto-skip только по реальному OpenViews, удалён `scan.pda_any_seen`), PDAR-028 (раздельные per-thread кэши OpenViews worker/game, общие `sh.ov_*` удалены), PDAR-029 (пустой combo-маркер добавлен в обе CI-стадии; `package_native_vortex.py` принимает пустой маркер и пересоздаёт канонически); CI push `51683141653` success (108 host, 71 Lua, native verify PASS); dispatch `51683248984` success (Alpha3 ASI ZIP 34 080 Б `ca6ad6ea…`, UE4SS ZIP 36 297 Б `ebcda2c1…`; оба содержат `Stalker2/` + пустой `PDAReadyComboMarker.pak` 0 Б; core 63 488 Б `57eb3501…`); PDAR-027/028/029 — FIXED-SOURCE+HOST-PASS/CI, не CLOSED. PDAR-030: hidden A/B G-204a/a2 не показал преимущества 1.1 по prewarm (25,1–27,0 с против ~22–24 с), видимая попытка G-204v заблокирована DeskDive host conflict/paused (не продукт); новые prerelease/stable не публиковались | Независимая D04-дельта-ревизия/принятие Alpha 3; игровые сценарии (respawn/контроллер, D0+смена мира, `PDA_SHADOW_SKIP` prewindow, Steam/ASI); видимый A/B PDAR-030; PDAR-024/025; PDAR-022/023/026 не CLOSED; финальные ворота/одобрение stable/Nexus — NOT DONE; новых баллов нет |
| **Итого** | | **100** | **81** | **81%** | Без изменения баллов; веса не менялись; Alpha 3 — dev, не опубликован; последний публичный тест-кандидат Alpha 2 test1 `cc53fc7` | Ожидаются D04-ревизия Alpha 3, видимый/игровые тесты и явное одобрение stable/Nexus |
| Обновление итерации 25 (G-205b) | B7 | — | — | PARTIAL | Alpha 3 (`643ab12`) hidden GOG UE4SS ~100 модов D1: **G-205b PASS `cycle_done`** 208,6 с (context stable 64 469 мс, prewarm 390 мс, shadow closed 3734 мс; 0 tick reject/conflict/timeout/ошибок Lua/AOB/ACCESS/Crash; runtime/сейвы восстановлены); G-205a `hud_not_ready` timeout (PARTIAL/BLOCKED, не FAIL). Баллы не менялись (81/100) | Целевые сценарии Alpha 3, Steam/ASI, soak/perf, видимый A/B PDAR-030; принятие D04 Alpha3/addendum; PDAR-027/028/029/031/032/033 не CLOSED; публикация Alpha3 не выполнялась |
## Решение владельца 2026-12-25: D04 Alpha 3 + addendum приняты

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-009 | B7 | 5 | 3 | PARTIAL | Владелец принял D04 Alpha 3 (`cc53fc7..643ab12`, Qwen4 Max, PASS WITH CONDITIONS) и addendum (`643ab12..64b5c01`, N-01/N-02 FIXED) для внутреннего тестирования с условиями; **PDAR-031 CLOSED**, **PDAR-033 CLOSED**; PDAR-027/028/029/032, PDAR-030, PDAR-024/025 остаются открытыми; Alpha 3 dev `643ab12` не опубликован, последний публичный тест-кандидат Alpha 2 test1 `cc53fc7`; G-205b базовый hidden-цикл Alpha 3 PASS (208,6 с; 0 tick reject/conflict/timeout/ошибок; окружение восстановлено) | Доступные проверки Alpha 3 (ASI/D0/целевые сценарии), PDAR-030 видимый A/B (DeskDive paused), целевые игры/Steam/soak/perf; PDAR-022/023/026/027/028/029/032 не CLOSED; финальные ворота и явное одобрение stable/Nexus — NOT DONE; новых баллов нет |
| **Итого** | | **100** | **81** | **81%** | Без изменения баллов; веса не менялись | Ожидаются проверки Alpha 3 и решение владельца по stable/Nexus |
| Обновление итерации 26 (G-206a/b) | B7 | — | — | PARTIAL | Alpha 3 (`643ab12`) hidden GOG ~100 модов: **G-206a PASS ASI `cycle_done`** 109,6 с (prewarm 172 мс, shadow closed 3047 мс, 1 tick reject пережит, 0 конфликтов/timeout/ошибок); **G-206b PASS UE4SS D0+20s idle `cycle_done_idle`** 113,5 с (`PDA_DIAG`=0/`PDA_PERF`=0, `PDA_CONTEXT_LOST`=0, 0 ошибок); runtime/сейвы восстановлены. Баллы не менялись (81/100) | Целевые сценарии Alpha 3 (respawn/контроллер, D0+смена мира, prewindow skip, Steam), soak/perf, видимый A/B PDAR-030; PDAR-027/028/029/032 не CLOSED; публикация Alpha3 не выполнялась |
## Обновление итерации 27 (2026-12-25): тестовый prerelease Alpha 3 test1 (`v1.2-alpha3-test1-643ab12`)

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-009 | B7 | 5 | 3 | PARTIAL | Опубликован тестовый prerelease `v1.2-alpha3-test1-643ab12` (release id `497177399`, prerelease=true, draft=false, test candidate not final release; annotated tag → `0933721`, runtime `643ab12`): ASI ZIP 33 388 Б `335c80ed…`, UE4SS ZIP 36 226 Б `d731355c…`, Source 567 839 Б `e4e59d9d…`, SHA256SUMS 399 Б `015a3f9b…`, notices `eb552c81…`; все 5 публичных URL без авторизации HTTP 200/размер/SHA256; runtime-корень `Stalker2/`, пустой combo-маркер, core 63 488 Б `57eb3501…`; локальные/D-копии 12 файлов + `.url`; CI push 51761658761 success на `0933721`; старые релизы/копии сохранены | Видимый тест владельца GOG/Steam и видимый A/B PDAR-030 (DeskDive paused/host conflict); целевые игровые сценарии Alpha 3 (respawn/контроллер, D0+смена мира, prewindow skip, Steam/ASI), soak/perf; PDAR-027/028/029/032, PDAR-022/023/026 не CLOSED; PDAR-024/025/030 OPEN; stable/Nexus не одобрены — NOT DONE; новых баллов нет |
| **Итого** | | **100** | **81** | **81%** | Без изменения баллов (81/100; B7 3/5); веса не менялись; Alpha 3 test1 — тестовый prerelease, не stable/Nexus | Ожидаются видимый тест владельца, условия до stable и явное одобрение stable/Nexus |
## Обновление итерации 28 (2026-12-25): целевые сценарии Alpha 3 (`643ab12`) и матрица 16/16

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| PDA-WI-009 | B7 | 5 | 3 | PARTIAL | Видимые GOG-сценарии Alpha 3 `643ab12` (приватный DeskDive/held-key): G-207c UE4SS AB PASS (0 tick reject, shadow 3110 мс, КПК открыт/закрыт, FMTX/FJ display reused), G-207e ASI visible PASS, G-207b baseline 1.1 с wake PASS, G-207d Alpha 2 PASS (14 tick reject, 4359 мс); G-208f prewindow `PDA_SHADOW_SKIP real_open` PASS (SHADOW_BEGIN/ACTIVE/DONE=0, 0 ошибок); G-209b/c UE4SS+ASI D0 worldchange PASS (`PDA_CONTEXT_LOST`, новый контроллер в том же manager, prewarm=2, shadow_done=2, 0 ошибок); G-210a Steam 2.1.5 ASI visible PASS; G-211a–p матрица 16/16 PASS (8 cycle + 8 no-write AutoShadow=0) | 2ч+ soak (G-212a, запущен, NOT DONE); отдельный death-respawn (PDAR-027) не выполнялся; длительный видимый тест/вердикт PDAR-030; Steam UE4SS NOT RUN; PDAR-022/023/027/028/029/032 не CLOSED; PDAR-024/025/030/001 остаются условиями; stable/Nexus не одобрены; новых баллов нет |
| **Итого** | | **100** | **81** | **81%** | Без изменения баллов; веса не менялись; B7 3/5; стадия 3/7 (2/7) | Ожидается завершение soak, решение владельца по условиям/закрытию Issues; stable/Nexus не одобрены |
## Дополнение итерации 28 (2026-12-25): G-212a 2ч+ soak PASS

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| Обновление итерации 28 (G-212a soak) | B6/B7 | — | — | PARTIAL | Alpha 3 `643ab12` GOG hidden ~100 модов, UE4SS 3.0.1, A1 S3 D1, `DurationSec=7230`: **G-212a PASS** — `completed` 7260,6 с (2:01:00,6), from_ready 7230,5 с, `PDA_SHADOW_DONE`/closed=1, tick reject=0, context_lost=0, conflict/timeout=0, `PDA_DIAG`=1438, 0 ошибок Lua/AOB/reflection/ACCESS/Crash, CSV 1363 (steady private 13 406,6→13 810,4 МБ max 14 078,3, WS 18 953,4→12 040,2 МБ, handles 9142→9071, плато без утечки), окружение/сейвы восстановлены. Баллы 81/100 без изменений | Ограничения: hidden, D1, без FPS; отдельный death-respawn PDAR-027 не выполнялся; Steam UE4SS; длительный видимый тест/вердикт PDAR-030; PDAR-022/023/027/028/029/032 не CLOSED; stable/Nexus не одобрены; новых баллов нет |
## Обновление итерации 29 (2026-12-25): PDAR-022/023 CLOSED

| ID | Блок | Вес | Заработано | Статус | Что фактически сделано/доказательство | Оставшийся критерий |
|---|---|---:|---:|---|---|---|
| Обновление итерации 29 (закрытие PDAR-022/023) | B7 | — | — | PARTIAL | **PDAR-022 (Issue #5) CLOSED**, **PDAR-023 (Issue #6) CLOSED** после проверки критериев по Alpha 3 `643ab12` (CI green; G-202q/G-206b/G-208c/d/f/G-209b/c/G-210a/G-211a–p/G-212a; ограничения зафиксированы в реестре). Runtime/версия/баллы не менялись: 81/100 (81%), B7 3/5, стадия 3/7 (2/7) | Остаются death-respawn (PDAR-027), Steam UE4SS Alpha 3, FPS/visible A/B PDAR-030/025, ревизия PDAR-028/029/032/024/025/001; stable/Nexus не одобрены |