# История изменений / Changelog

## 1.2 Alpha 3 (тестовый prerelease `v1.2-alpha3-test1-643ab12`, НЕ финальный релиз; runtime `643ab12`) — 2026-12-25

- **PDAR-027 (R-07 D04):** удалён `scan.pda_any_seen`; авто-пропуск в
  `SH_IDLE` выполняется только по реальному открытому КПК в `OpenViews`
  (`worker_real_pda_open`), а не по любому существующему экземпляру
  `W_PDABookView_C` (включая собственный предпрогретый вид). Устраняет
  пропуск прогрева при пересоздании контроллера в том же мире.
- **PDAR-028 (R-08 D04):** общие `sh.openviews_prop_off`/`ov_prop_known`/
  `ov_cls` удалены; введены раздельные кэши worker (`ovprop_worker_cache` +
  `worker_read_openviews`, включая `worker_real_pda_open` и
  `diagnostics_update`) и game-thread (`ovprop_game_cache` + `read_openviews`);
  кросс-поточных чтений/записей кэша нет, fail-closed проверки сохранены.
- **PDAR-029 (R-09 D04):** CI `package` job добавляет пустой
  `Stalker2/Binaries/Win64/PDAReadyComboMarker.pak` в обе стадии перед upload
  (`PDA-Ready-1.2-Alpha3-ASI-stage`/`-UE4SS-stage`); `package_native_vortex.py`
  принимает опциональный пустой маркер в CI-стадии и канонически создаёт его
  в финальном ZIP (непустой отклоняется).
- Маркер версии `1.2 Alpha 3`; dev-коммит
  `643ab12b4a162cb4b02a0197a86400f172246dbe`; CI push `51683141653` success
  (108 host, 71 Lua, native verify PASS); dispatch `51683248984` success:
  ASI stage ZIP 34 080 Б `ca6ad6ea6de3c21c67c93436681679e56ab6fe4784553e990d89a8e48603b6cd`,
  UE4SS stage ZIP 36 297 Б `ebcda2c109046d34a73990e0cb32e457079d124a3255be343f5c37645d8c3fcf`;
  оба после извлечения: `Stalker2/`, пустой combo-маркер 0 Б, core 63 488 Б
  `57eb350171457a92a931c8214559f173c06c7b50f4db3416e7ce01e760bec1ab`.
  PDAR-027/028/029 — FIXED-SOURCE+HOST-PASS/CI, не CLOSED (нужна независимая
  D04-дельта-ревизия/принятие и целевые игровые сценарии); на момент dev-коммита
  prerelease не публиковался (опубликован позднее, см. ниже). **PDAR-030** остаётся OPEN: hidden A/B 1.1 vs Alpha 2
  (G-204a/a2: 1.1 prewarm 25,1–27,0 с, shadow `SHADOW_DEFER_HUD_NOT_READY`)
  не показал преимущества 1.1; видимая попытка G-204v заблокирована DeskDive
  host conflict/paused (не продукт). **D04 Alpha 3** (`cc53fc7..643ab12`,
  Qwen4 Max) — **PASS WITH CONDITIONS**, новых P0/P1/P2 нет; N-01/N-02 →
  PDAR-031/032 исправлены `64b5c01` (верификатор принимает опциональный
  пустой combo-маркер; CI добавляет маркер до verify; push 51684649073
  success, dispatch 51684704207 success), addendum подтвердил FIXED и выявил
  N-03 → PDAR-033 (незакоммиченные статусы), исправлен `82a2027`; runtime
  `643ab12` не менялся. Отчёты:
  `quality/results/2026-12-25-D04-ai-security-review-alpha3-643ab12.md` и
  `...-addendum.md`. **Владелец принял D04 Alpha 3 + addendum 2026-12-25**
  для внутреннего тестирования с условиями; PDAR-031/033 CLOSED; PDAR-027/028/
  029/032 остаются не CLOSED до критериев. **G-205b PASS** hidden-цикла Alpha 3 (`643ab12`, UE4SS,
  GOG ~100 модов, D1: `cycle_done` 208,6 с, context stable 64 469 мс,
  prewarm 390 мс, shadow 3 с closed 3734 мс, 0 tick reject/conflict/timeout/
  ошибок, FMTX/FJ строили страницы в теневом окне, runtime/сейвы
  восстановлены); G-205a — hidden HUD not ready (`SHADOW_TIMEOUT`, PARTIAL, не
  product FAIL). Дополнительно **G-206a PASS ASI** (`cycle_done` 109,6 с,
  prewarm 172 мс, shadow closed 3047 мс, 1 tick reject пережит, 0 ошибок) и
  **G-206b PASS UE4SS D0+20 с idle** (`cycle_done_idle` 113,5 с, D0,
  `PDA_DIAG`=0/`PDA_PERF`=0, `PDA_CONTEXT_LOST`=0, 0 ошибок); runtime/сейвы
  восстановлены. **Тестовый prerelease `v1.2-alpha3-test1-643ab12`** (test
  candidate, not final release; release id `497177399`, annotated tag →
  `0933721`; CI push `51761658761` success): ASI ZIP 33 388 Б `335c80ed…`,
  UE4SS ZIP 36 226 Б `d731355c…`, Source ZIP 567 839 Б `e4e59d9d…` (101
  запись), SHA256SUMS 399 Б `015a3f9b…`, notices 1 687 Б `eb552c81…`; все 5
  публичных URL без авторизации HTTP 200/размер/SHA256; локальные/D-копии
  12 файлов + `.url`; старые релизы не изменялись. Баллы: 81/100 без
  изменений. **Проверки итерации 28 (runtime не менялся):** видимые
  A/B/КПК 1.1 / Alpha 2 test1 / Alpha 3 UE4SS+ASI — PASS (Alpha 3 0/1 tick
  reject, 3110/3000 мс; Alpha 2 14 reject, 4359 мс; baseline 1.1 с wake PASS,
  без wake — crash UE4SS на стартовом экране, наблюдение PDAR-001);
  **G-208f** PASS `PDA_SHADOW_SKIP real_open` prewindow; **G-209b/c** PASS
  D0+смена мира/контроллера после цикла (UE4SS+ASI, `PDA_CONTEXT_LOST`,
  prewarm=2/shadow_done=2, 0 ошибок); **G-210a** Steam 2.1.5 ASI visible PASS;
  **G-211a–p** матрица Alpha 3 16/16 PASS; **G-212a** 2ч+ soak PASS (7260,6 с,
  from_ready 7230,5 с, 0 tick reject/конфликтов/timeout/ошибок, 1438
  `PDA_DIAG`, CSV 1363, private 13,4→13,8 ГБ плато, WS 19,0→12,0 ГБ,
  окружение/сейвы восстановлены). PDAR-022/023/027 — GAME-PASS целевых
  сценариев, не CLOSED (Issue/решение владельца); PDAR-030, PDAR-024/025,
  PDAR-001 остаются OPEN; stable/Nexus не одобрены.

## 1.2 Alpha 2 (dev, НЕ опубликован как релиз) — 2026-12-24

- **PDAR-022 (idle-скан):** после стабилизации контекста (`stable_passes>=4`)
  при `Diagnostics=0` полный скан `GUObjectArray` останавливается; worker раз
  в ~500 мс проверяет bindings и при изменении пишет `PDA_CONTEXT_LOST`,
  перезапуская скан для нового мира/контроллера. При `Diagnostics=1`
  сохраняется медленный диагностический монитор (20 мс/шаг) для
  `PDA_DIAG_VIEW`/`PDA_DIAG_OPENVIEWS`. Скан допускает append-only рост
  `GUObjectArray` при неизменных chunks (`pda_scan_registry_compatible`,
  PDAR-026); уменьшение/смена chunks — fail-closed сброс прохода.
- **PDAR-023 (паритет `shadowSeenRealOpen`):** auto-shadow пропускает
  контроллер при уже существующем реальном КПК (`AUTO_SKIP existing_pda`) и
  отменяет попытку в prewindow/job_start при `PDA_PLAN_REAL_PDA_OPEN`
  (`PDA_SHADOW_SKIP real_open`, job result 3); ручные команды
  `PDAShadowTest*` не меняют контракт.
- **Темп worker/диагностика:** `pda_worker_sleep_ms` (5/25/20/20/50 мс),
  `PDA_PERF event=context_stable|prewarm|shadow_start|shadow_end` только при
  `Diagnostics=1`; маркер версии `1.2 Alpha 2`; host-проверок 108; обновлены
  `verify_native_build.py`, CI-имена стадий и документация.
- **PDAR-026 (по GOG hidden-прогону Alpha 2):** `pda_scan_registry_compatible`
  допускает append-only рост `num` при неизменных chunks; уменьшение/смена
  chunks — fail-closed; предфикс `30c0a61` не стабилизировал контекст за 338 с
  на ~100-модовом профиле (62/68 `PDA_DIAG` с `scan=1`, `live=0 stable=0`,
  `cycle_timeout`, без ошибок/крашей, окружение восстановлено); исправление
  `cc53fc7`, CI 51611611562 и dispatch 51611757583 success. G-202o (GOG hidden,
  `cc53fc7`, тот же ~100-модовый профиль, D1) — **PASS `cycle_done`** (93,9 с;
  context stable 65,1 с, prewarm 110 мс, shadow 3094 мс, 0 ошибок/конфликтов/
  timeout, окружение/test3 восстановлены); **G-202r PASS** (`cc53fc7`, GOG
  hidden ASI, `PDA_ADAPTER=ASI`, 104,4 с: context stable 74,7 с, prewarm
  235 мс, shadow 3000 мс, 0 tick reject/ошибок/конфликтов/timeout, окружение/
  test3 восстановлены); PDAR-026 — FIXED+CI+GAME-PASS сценария, не CLOSED до
  D04/принятия; PDAR-022/023 целевые игровые сценарии
  и Steam/D04 Alpha 2 — NOT RUN; D04-дельта-ревизия `3aca70d..cc53fc7`
  (Qwen4 Max, отдельная модель/вендор; Muse Ember 1.1 недоступна в регионе)
  — PASS WITH CONDITIONS, новых P0/P1/P2 нет; P3 R-07/R-08/R-09
  зарегистрированы как PDAR-027/028/029 (OPEN); условия — принятие владельцем
  и целевые сценарии (D0+смена мира, `PDA_SHADOW_SKIP real_open` prewindow,
  respawn/смена контроллера, GOG ASI); ревизия не разрешает релиз.
- **Тестовый prerelease 2026-12-24:** `v1.2-alpha2-test1-cc53fc7` (tag→`bb1022c`,
  release id `496349027`, prerelease=true, not final release):
  https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha2-test1-cc53fc7
  — ASI ZIP 33 409 Б `099e8f33a84708f4fc9b2c0ec445a4b77dea23dbaa11b98630edd6c1d51bc03d`,
  UE4SS ZIP 36 247 Б `616f75ba5992901edfe7fe87887736d4aec5ab020fea727a1a261aa53726dbb1`,
  Source ZIP 506 270 Б `5f0a3a0854c62e2c26fab5c577fc45505933bfbfc4236e235cf4ad23fb563845`,
  SHA256SUMS 399 Б `e559f5384bcab49dd6216176d915d68628cbc2c122efdf4991b1d613f760e3ce`,
  notices 1 687 Б `eb552c81…`; все 5 публичных URL без авторизации проверены
  (HTTP 200/размер/SHA256); локальные/D-копии + `.url` в
  `PDA-Ready-1.2-Alpha2-test1-cc53fc7`; старые test1/test2/test3 сохранены;
  стабильный релиз/Nexus не одобрены.
- **Решение владельца 2026-12-24:** D04-дельта-ревизия Alpha 2 (Qwen4 Max,
  PASS WITH CONDITIONS) принята для внутреннего тестирования; **PDAR-021
  CLOSED** (test3 подтверждён логами и владельцем, Issue #4 закрыт) —
  восстановлены 2 балла B7: **81/100 (81%)**, B7 3/5, стадия 3/7 (2/7);
  PDAR-024/025 и P3 PDAR-027/028/029 остаются условиями до стабильного релиза;
  Alpha 2 не публиковался.
- **Открытые вопросы:** PDAR-024 (сторонние вкладки FMTX/FJStart/ZoneRanking
  строятся только при реальном открытии — вне универсального контроля ядра),
  PDAR-025 (наблюдение снижения FPS, причина не подтверждена); PDAR-021
  (упаковка test3) ожидает подтверждения владельцем; PDAR-022/023 исправлены
  в исходниках и требуют CI/игровой проверки и ревизии.
- **Не является релизом:** Alpha 2 не опубликован, не тестировался в игре и
  не проходил независимую D04-дельта-ревизию; стабильный релиз/Nexus только с
  явного одобрения владельца. Последний опубликованный test candidate —
  Alpha 1 test3 `v1.2-alpha1-test3-3aca70d`.

## 1.2 Alpha 1 (dev, НЕ опубликован как релиз) — 2026-12-22

- **Архитектура:** единое нативное ядро `PDANativeCore.dll` + тонкие загрузчики
  `PDAReadyASI.asi` (Ultimate ASI Loader x64) и `PDABootstrap.dll` + тонкий
  `main.lua` (UE4SS). Вся логика жизненного цикла, конфиг и планировщик — в ядре.
- **Динамическая совместимость:** PE-паттерны для `GameEngine::Tick`,
  `FName::ToString`, `ProcessEvent`/`GUObjectArray`, `GMalloc`, функции PDA-вида;
  нет привязки к SHA256 EXE (проверено статически GOG 2.1.0 и Steam 2.1.5).
- **Безопасность:** fail-closed проверки layout/ownership, CAS-вставка в
  `OpenViews` (слот 1, count 1→2→1), временная подмена слота vtable Tick с
  восстановлением, только строковые/связываемые идентичности.
- **Надёжность планировщика:** поиск слота `GameEngine::Tick` в vtable не
  прерывается на временно неисполняемых слотах, до 5 попыток поиска и повтор
  `PREWARM` до 30 с при `PDA_TICK_SLOT_REJECT` (`PDA_PREWARM_DEFER`).
- **Команды консоли и диагностика:** `PDAShadowTest` (3 с), `PDAShadowTest5`
  (5 с), `PDAShadowAbort` в UE4SS-редакции через тонкий мост `main.lua` к
  нативным экспортам ядра (`PDA_LuaShadowTest3/5`, `PDA_LuaShadowAbort`);
  ручной запуск работает и при `AutoShadow=0`; одна попытка на контроллер;
  `Diagnostics=1` добавляет периодические строки `PDA_DIAG` (5 с, без адресов).
- **Проверено в CI:** 73 host-проверки, 56 Lua-проверок, сборка ASI/UE4SS
  clang/lld и `verify_native_build.py` (6 экспортов ядра, маркеры команд/
  диагностики); CI run 51172263600 и dispatch 51172492123 — success.
- **Проверено в игре (GOG 2.1.0, UE4SS 3.0.1 Beta #0):** hidden-desktop
  CI-артефакты `e650438` (полный теневой цикл 3/5 с, ASI+UE4SS) и `17a37bf`
  (`PDAShadowTest` 3 с при `AutoShadow=0`, `PDAShadowTest5`+`PDAShadowAbort` с
  `SHADOW_RESTORED reason=manual_abort`, повторный запуск `controller_used`,
  `SHADOW_ABORT_IDLE`; `AutoShadow=1` + `Diagnostics=1`; восстановление
  окружения). Видимый DeskDive-прогон был остановлен паузой
  `physical_takeover` без обхода (не PASS).
- **Короткий full-profile контроль PDAR-001 (GOG 2.1.0 hidden-desktop, 540 с):**
  baseline 1.1 на локальном 13-модовом профиле (включая `NoTutorialTab`)
  survived без ошибок UE4SS/Lua/CrashContext (внешний REPRO ESR-076 не
  воспроизведён); 1.2 `de3b6ba` — `PDA_READY`/`PDA_PREWARM_OK`/
  `SHADOW_BEGIN_3000MS`/`SHADOW_RESTORED reason=closed`/`PDA_SHADOW_DONE`,
  0 ошибок, `PDA_DIAG` 102, два транзиентных `PDA_TICK_SLOT_REJECT count=0
  last=255` пережиты повтором; окружение восстановлено. PDAR-001 остаётся
  OPEN/P1 до 2ч+ soak и Steam-проверки.
- **Не проверено/не входит:** 2-часовой soak и полные метрики/производительность,
  завершённая PDAR-001-регрессия (2ч+ soak, Steam, исходный 101-модовый
  профиль), полная матрица `AutoShadow=0/1` × `ShadowSeconds=3/5` ×
  `Diagnostics=0/1` на ASI/UE4SS, Steam 2.1.5 (hidden-desktop ограничение
  UE4SS); публичный релиз не выпускался.
- Требование: актуальный UE4SS (UE4SS-редакция) или Ultimate ASI Loader x64
  (ASI-редакция); версия игры — поддерживаемая динамическим discovery.

### Статус внутреннего кандидата (2026-12-24, итерация 21)

- **Не стабильный релиз:** 1.2 Alpha 1 — внутренний/тестовый кандидат;
  стабильный релиз и публикация в Nexus не выполнялись. Первый тестовый
  prerelease `v1.2-alpha1-test-3aca70d` и test2 заменены исправленным
  **`v1.2-alpha1-test3-3aca70d`** (test candidate, not final release):
  https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha1-test3-3aca70d
  — в UE4SS/ASI ZIP добавлен пустой уникальный combo-маркер
  `PDAReadyComboMarker.pak` для корректного combo-развёртывания Vortex без
  конфликта с ESR-ZoneRanking-Bridge (PDAR-021: в test1 ZIP Vortex выбирал
  scripts-установщик и не разворачивал `PDANativeCore.dll`; в test2 маркер
  `VortexComboMarker.pak` совпадал с ESR Bridge). Прогресс 79/100 (79%),
  стадия 3/7, завершены 2/7; B7 1/5 (2 балла B7 за упаковку/prerelease
  приостановлены до подтверждения исправленной установки владельцем);
  ожидается повторная GOG-проверка владельца 10–15 минут и вердикт.
- **Проверено:** GOG 2.1.0 hidden-desktop — полная матрица 16/16 на `2bf5cd2`;
  полный локальный 13-модовый профиль: 2ч+ soak на `2bf5cd2` (7200,2 с) и
  owner-approved early-stop soak на `3aca70d` (4496,1 с от ready без
  тенденций утечки/деградации; полные 7200 с не выдержаны); GOG hidden-циклы
  `3aca70d` (UE4SS/ASI) PASS; Steam 2.1.5 visible — полный 15-мин цикл
  `AutoShadow=1` на UE4SS (`3aca70d`, ~100-модовый профиль владельца) и
  видимый цикл ASI на `2bf5cd2`; CI на `3aca70d` — 89 host, 71 Lua, native
  verify PASS; окружения/сохранения восстановлены.
- **Безопасность:** финальная независимая AI-ревизия D04 (Muse Ember 1.1)
  дельты `173ef9f..3aca70d` — PASS WITH CONDITIONS (P0/P1/P2 нет), принята
  владельцем 2026-12-24; `PDAR-018/019/020` CLOSED (остаточные усиления —
  ограниченные waiver владельца); ранее `PDAR-011/015/016` CLOSED.
- **Ограничения:** `PDAR-001` CLOSED по решению/waiver владельца 2026-12-24
  (положительный Steam-цикл; исходный GOG 101-модовый профиль ESR-076,
  собственный негативный REPRO 1.1/root cause не воспроизводились —
  остаточный риск); полная 16-матрица, производительность/память вне
  hidden-idle и Steam ASI на `3aca70d` отдельно не измерялись (owner waiver);
  Steam hidden/Steam soak/101-профиль не выполнены; waiver не разрешает
  стабильный релиз. Подробности — `quality/ACCEPTANCE.md`,
  `quality/TEST_MATRIX.md`, `quality/WORK_PROGRESS.md`, `quality/WORK_ITEMS.md`,
  `quality/DEFECT_REGISTER.md`, `quality/results/`.

## 1.1 (RC1) — 2026-12-11 — историческая базовая версия / historical baseline

**Статус:** сохранена как базовая версия 1.1; **не рекомендуется к установке**
до исправления PDAR-001 (см. `quality/DEFECT_REGISTER.md`).

- Файлы: `runtime/1.1/Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/`
  (`enabled.txt`, `Scripts/main.lua`, `Scripts/PDAWarm.dll`,
  `Scripts/ShadowConfig.txt`).
- Архив: `baseline/1.1/PDA-Ready-Early-PDA-Initialization-1.1.zip`,
  22 334 байта, SHA256
  `ab5956d8de8d9540579300a12ad2d3f05539c838c255ed1a34c612be4db6e0c7`.
- Маркеры: `PDA Shadow Open 1.1 RC1 | 1Hels`, `[PDA-LIFE 1.1RC1]`,
  `PDA_SHADOW 1.1RC1` в `PDAWarm.dll`; конфиг по умолчанию `AutoShadow=1`,
  `ShadowSeconds=3`, `Diagnostics=0`.
- Отличия от 1.0 RC1: обновлён нативный модуль `PDAWarm.dll`
  (26 624 → 27 648 байт; добавлены/изменены сценарии background-режима,
  auto-start 3/5 с, проверки ввода/фона и выбора профиля GOG/Steam), в
  `main.lua` изменены только версионные строки/комментарий (логика 1.0 RC1 и
  1.1 RC1 идентична); `ShadowConfig.txt` без изменений.
- Известный дефект: **PDAR-001** (P1) — падения `UE4SS.dll` и Lua-ошибки в
  мультимодовых UE4SS-профилях по внешним диагностическим данным ESR-076.
- Требование: актуальный UE4SS, совместимый с версией игры.

## 1.0 (RC1) — 2026-12-11

- Промежуточная версия перед 1.1; сохранена в локальной истории архива
  (`PDA-Shadow-Open-1.0-RC1-1Hels.zip`, SHA256
  `0dde96ca0fc4023d7a0d465053617c1b35eeb565923e2aa148565aeab1317d82`).
- `PDAWarm.dll` 26 624 байта; `main.lua` с тем же кодом, что в 1.1 RC1, но с
  префиксом `[PDA-LIFE 1.0RC1]`.

## 0.9 Alpha1–Alpha8 — 2026-12-11

- Серия прототипов `PDA-Shadow-Open`; полный перечень архивов и SHA256 — в
  отчёте `quality/results/2026-12-22-baseline-1.1-audit.md`.

## 0.1–0.8 — 2026-12-11

- Ранние диагностические пробы `PDA-Lifecycle-Probe` / `PDA-Branch-Trace`
  (нативные пробы и Lua-скрипты); не являются игровыми релизами.
