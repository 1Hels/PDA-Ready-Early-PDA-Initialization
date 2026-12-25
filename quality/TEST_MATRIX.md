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
| OFF-008 | Расширенные Lua-тесты 1.2 / unit-тесты нативного автомата / сборка DLL | CI после восстановления исходников | PARTIAL: native CI build + 47 host tests + 45 Lua tests PASS; расширенные negative/state-machine тесты NOT DONE | CI 51127721023, 51158200283/51158223745; `source/native/tests` |
| OFF-010 | Native host policy/pattern tests (47 проверок) | `bash source/native/tests/run_host_tests.sh` (локально + CI) | HOST-PASS | 47 checks, 0 failures (локально clang и CI 51158200283/51158223745 на `e650438`; ранее 46 на `b569d62`) |
| OFF-011 | Native PE build clang/lld + `verify_native_build.py` (ASI/UE4SS, общий core) | CI job `native-build`, runs 51158200283 / dispatch 51158223745 (`e650438`); ранее 51127721023/51127876356 | HOST-PASS | PE32+ x64, exports `PDA_StartWithEdition/PDA_Status/PDA_Start`, `luaopen_PDABootstrap`, импорт `PDANativeCore.dll` в ASI, маркер `PDA Native Core 1.2 Alpha 1`, нет BCrypt/hash-гейта, layout стадий с корнем `Stalker2/`; `PDANativeCore.dll` 54 272 байт `8ba895fa…`, ASI ZIP 28 663 байт `7de42988…`, UE4SS ZIP 29 745 байт `e02e7233…` |
| OFF-012 | Статическая проверка PE-паттернов на реальных EXE (read-only) | Python-скан GOG 2.1.0 и Steam 2.1.5 EXE | HOST-PASS | GOG: TICK `0x68FEEE`, FNAME `0x1FDCD42`, FNAME_CTOR `0x1FDBD2E`, PROCESS `0x207F260`, GMALLOC `0x9FEB640`, VIEWFN `0x316BB80`, GUOBJECTARRAY `0xA0EE900`; Steam 2.1.5: `0x6A7BCA`, `0x204D520`, `0x204C670`, `0x212C7B8`, `0x9FBE700`, `0x2FC619A`; уникальные совпадения (FNAME_CTOR — фиксированный хвост после 16 маскированных байт пролога) |
| OFF-013 | Lua-тесты, включая тонкий `main.lua` 1.2 (Test 6) | `lua5.4 tests/lua/run_tests.lua` | HOST-PASS | 45 passed / 0 failed (локально и CI 51127721023, 51158200283/51158223745) |
| OFF-014 | Reflection/asset preload invariants: FName ctor round-trip, FName ids, CDO identity, UFUNCTION metadata validation, ProcessEvent preload, `OpenViews` empty-TArray policy | CI native-build + GOG runtime (CI-артефакт `e650438`) | HOST-PASS (native build/verify + 47 host checks) + GAME-passthrough в GOG (G-103a/b/c) | `PDA_REFLECTION_NAMES_OK`, 3 `PDA_REFLECT_FUNCTION`, `PDA_ASSET_REGISTRY_OK/PATH_OK/LOADED`, `PDA_PREWARM_OK`; empty `OpenViews` → `hud_not_ready`; `quality/results/2026-12-22-iteration-3-shadow-prewarm.md` |
| OFF-015 | Host policy tests: команды/abort/отказы/состояния + существующие проверки (**73 checks**) | `bash source/native/tests/run_host_tests.sh` (локально clang + CI) | HOST-PASS | 73 checks, 0 failures (локально 2026-12-23; CI 51166987695 на `17a37bf`, 51172263600 на `de3b6ba`) |
| OFF-016 | Lua mock tests, включая тонкий `main.lua` мост команд/отсутствующие API/символы (**56 passed**) | `lua5.4 tests/lua/run_tests.lua` (CI `lua5.4`) | HOST-PASS | 56 passed, 0 failed (CI 51166987695 на `17a37bf`, 51172263600 на `de3b6ba`; ранее 45) |
| OFF-017 | Native PE build/verify `de3b6ba`: 6 экспортов ядра, маркеры команд/диагностики/планировщика, layout, ZIP-артефакты | CI `native-build` + `workflow_dispatch` (runs 51172263600, 51172492123) | HOST-PASS | `NATIVE BUILD VERIFY: PASS`; `PDANativeCore.dll` 59 904 байт SHA256 `74940dc6…` одинаков в ASI/UE4SS; UE4SS ZIP 32 625 байт `8bf2227b…` (artifact 17593929503), ASI ZIP 30 921 байт `f5ba6bb0…` (artifact 17595628066); корень `Stalker2/`; `PDA_PREWARM_DEFER schedule_reject`/`PDA_TICK_SLOT_REJECT count=`/`PDA_DIAG state=`/`SHADOW_QUEUED seconds=`/`SHADOW_REFUSE ` в бинарнике; `source/native/ue4ss_main.lua` без Lua-логики автомата |
| OFF-018 | Native PE build/verify `5f875f3`: безопасная диагностика `PDA_DIAG_VIEW`/`PDA_DIAG_OPENVIEWS` при `Diagnostics=1`, маркеры verifier, ZIP-артефакты | CI push 51294565844 + `workflow_dispatch` 51294821482 | HOST-PASS | 73 host, 56 Lua, `NATIVE BUILD VERIFY: PASS` (включая новые маркеры); UE4SS ZIP 34 643 байта SHA256 `cd4553640b65dd49784ce09f4951da91c6eedba47dabd7efc050a9ddc86e380a` (artifact 17645867088), ASI ZIP 32 939 байт SHA256 `b2719e35f7d8e70d6f5ff387ec52b34e03255ddb23d50df8db4b79e728ff61a9` (artifact 17645393214), `PDANativeCore.dll` 65 024 байта SHA256 `92e9a31241f66c2d8c9ca3f9a9d3b72fe04337769a305d40599ea35a3101b965` (одинаков в ASI/UE4SS); корень `Stalker2/`; `source/native/README.md`; `quality/results/2026-12-23-iteration-6-soak-and-view-lifecycle.md` |
| OFF-019 | Native PE build/verify `a626406`: исправления D04 (path bounds, scheduler deadline/quarantine, verified-write, безопасные логи, Lua strict path), 89 host/59 Lua | CI push 51330940695 + `workflow_dispatch` 51331250305 | HOST-PASS | 89 host, 59 Lua, `NATIVE BUILD VERIFY: PASS`; `PDANativeCore.dll` 76 800 байт SHA256 `193e0505…59f6de`, UE4SS ZIP 39 640 байт `8abb8df2…5cecf6fc` (artifact 17662805268), ASI ZIP 37 900 байт `dd56fa56…f821188` (artifact 17661419278), `main.lua` 2 456 байт `af94729d…0c471ab`, корень `Stalker2/`; `quality/results/2026-12-23-D04-ai-security-review-a626406.md` (повторная ревизия PASS WITH CONDITIONS) |
| OFF-020 | Native PE build/verify `2bf5cd2`: исправление логического Lua-пути через `package.searchpath`, guard враппера, восстановление защиты в reject-ветке; 89 host/61 Lua | CI push 51348160694 + `workflow_dispatch` 51348399448 | HOST-PASS | 89 host, 61 Lua, `NATIVE BUILD VERIFY: PASS`; `PDANativeCore.dll` 76 800 байт SHA256 `d1c74f5f…4d896cbee` (одинаков в ASI/UE4SS), UE4SS ZIP 39 775 байт `99bdb7c0…acfd90b` (artifact 17668353565), ASI ZIP 37 894 байта `0f3e07b4…e4000e6c` (artifact 17669251783), `main.lua` 3 188 байт `2d7290d5…9198278d`, `PDAReadyASI.asi` 3 072 байта `6c29573c…6a86ff`, `PDABootstrap.dll` 3 584 байта `a9b08dca…90e6`, корень `Stalker2/`; локальные копии `Downloads/PDA-Ready-1.2-Alpha1-2bf5cd2/`; дельта-ревизия D04 — `quality/results/2026-12-23-D04-ai-security-review-2bf5cd2.md` (PASS WITH CONDITIONS; P0/P1/P2 нет) |
| OFF-021 | Независимая AI security-ревизия D04 (Muse Ember 1.1, отдельный агент/модель, read-only) | `5f875f3` → `a626406` → `2bf5cd2`, отчёты в `quality/results/` | **HOST-PASS (аудит); FAIL → PASS WITH CONDITIONS** | Первичная ревизия `5f875f3`: FAIL/NEEDS CORRECTION (P2 ×3, P3 ×7; P0/P1 нет); повторная на `a626406`: PASS WITH CONDITIONS (N-01…N-03 P3); дельта на `2bf5cd2`: PASS WITH CONDITIONS (N-01/02 fixed, N-03 частично, traversal-ветка — P3). Не заменяет игровые ворота и не закрывает D04 без принятия владельцем; на момент отчёта балл не начислен; 2026-12-24 отчёт принят владельцем — см. OFF-022 |
| OFF-022 | Решение владельца по D04 + CI-hardening + Lua-тест fallback-ветки | 2026-12-24; `.github/workflows/ci.yml`, `tests/lua/run_tests.lua`; CI push run 51527179114 на `c2625d1b68adfca8c2f7133d70d5d9b9e6150069` | **HOST-PASS + OWNER-ACCEPTANCE (D04 принят для Alpha 1.2)** | Владелец принял отчёт/условия и выдал ограниченный waiver P3 `PDAR-011/015/016` (не разрешение на релиз/будущие сборки). CI: `ubuntu-24.04`, pinned apt `lua5.4=5.4.6-3build2`, `liblua5.4-0=5.4.6-3build2`, `lld=1:18.0-59~exp2`, `lld-18=1:18.1.3-1ubuntu1`; 89 host, **63 Lua passed, 0 failed** (+2 fallback tests), `NATIVE BUILD VERIFY: PASS`; промежуточные неудачные CI-раны 51526577188/51526891493 сохранены. Runtime/артефакты `2bf5cd2` не менялись; +1 B7, итого 78/100 (см. `quality/results/2026-12-24-iteration-11-d04-owner-acceptance-waivers-and-ci-hardening.md`) |
| OFF-023 | D04-остаток P3: per-line атомарный лог, канонический Lua fallback без traversal, freestanding SSP/random canary; CI build/verify + artifact layout | 2026-12-24; `994e4a5` → `a9b7de7` → `173ef9f`; CI push runs 51540573270, 51541002104, 51541357061; dispatch 51541657978 (`173ef9f`) | **HOST-PASS (CI); не CLOSED (нужна независимая D04-дельта-ревизия + игра)** | 89 host, **65 Lua passed, 0 failed**, `NATIVE BUILD OK`, `NATIVE BUILD VERIFY: PASS` на `173ef9f`; build.sh подтверждает вставку `__security_cookie`/`__security_check_cookie` в ассемблер `pda_core.c`. Artifact ZIP: ASI 33 107 байт SHA256 `d96775feebc0a29e7bf4fea4ff0874627edc682843c301fbe36b9b6d43877916` (artifact 17749668562), UE4SS 35 208 байт SHA256 `9707a6c6180b4be3d7feb5cc0025d66d9e4fb5a9af2e3b65afd9d156319df882` (artifact 17750075910), корень `Stalker2/`; stage-файлы: `PDANativeCore.dll` 61 440 байт `53e20d4ae53c4a42ea06a6051963e21b7d95bfa5bd532036f03317425b519d14` (одинаков в ASI/UE4SS), `PDAReadyASI.asi` 4 096 байт `f2aa6ea0bc6a9b14fabd08113ba0a8620f535184ae81bca8d62f80d3e46caa70`, `PDABootstrap.dll` 4 608 байт `f1f1ea849c1e61e229aa79b37ee634296d703aed812673ba9618ff2bdcfc84a3`, `main.lua` 3 714 байт `3f447e48254a9c0b625aa0f8fe366ecd93fae029efa5921079172c844b91fb02`; это внутренний CI-артефакт, не публичный релиз/candidate |
| OFF-024 | Windows host-load smoke нового `173ef9f` (изолированные temp-копии, Python 3.15 ctypes, без запуска игры) | `pda_hostload_173ef9f` (локально, 2026-12-24); артефакт OFF-023 | **HOST-PASS (ограниченно: только загрузка/инициализация/старт worker)** | `PDANativeCore.dll`: load OK, `PDA_Status()=0`, `PDA_StartWithEdition(2)=1`, далее статус `3` (честный fail-closed вне игры, PE Python не подходит), `PDAReady.log` создан с 3 стартовыми строками, без fastfail; `PDAReadyASI.asi`: load OK, `PDA_ADAPTER=ASI`, worker/лог, процесс жив; `PDABootstrap.dll`: load OK, процесс жив; 0 событий Application Error/Windows Error Reporting для python; игра/сохранения/логи игры не затрагивались. Не является game-тестом и не проверяет shadow-логику |
| OFF-025 | Независимая D04-дельта-ревизия `2bf5cd2..173ef9f` (Muse Ember 1.1, отдельная модель/агент, read-only; без сборки/игры) | 2026-12-24; `quality/results/2026-12-24-D04-ai-security-review-173ef9f-delta.md`; HEAD `e7f9052` (runtime-дифф `173ef9f..HEAD` пуст) | **PASS WITH CONDITIONS** (не разрешение на релиз) | Новых P0/P1/P2 нет; `PDAR-015`/`PDAR-016`/`PDAR-011` исправлены в объёме дельты (source+CI+host+GOG hidden G-107a/b); остаточные P3-наблюдения R-04/R-05/R-06 зарегистрированы как PDAR-018/019/020 (OPEN, исправить или waiver до стабильного релиза). CI/артефакты ревизором заново не перезапускались; Steam 2.1.5/2ч+ soak/полная матрица на `173ef9f` и PDAR-001 OPEN/P1 остаются внешними воротами; закрытие PDAR-011/015/016 — после принятия отчёта владельцем; баллы 78/100 без изменений |
| OFF-026 | Финальная D04-дельта-ревизия `173ef9f..3aca70d` (Muse Ember 1.1, read-only; сверка локальных артефактов/PE/SSP и `main.lua`) | 2026-12-24; `quality/results/2026-12-24-D04-ai-security-review-3aca70d-delta.md`; runtime-SHA `3aca70d`, CI push `51551636305` | **PASS WITH CONDITIONS** (не разрешение на релиз) | Новых P0/P1/P2/блокирующих P3 нет; `PDAR-018/019/020` (R-04/R-05/R-06) исправлены в объёме дельты: слоты лога под `log_slot_lock` с переиспользованием idle-слотов, абсолютный/dot-free Lua-путь с 6 новыми negative-тестами (**71 Lua PASS**), ASM-проверки SSP трёх TU + PE-верификатор считает guard и прямые `call` (core=33, ASI=1, bootstrap=2); `89 host`, `NATIVE BUILD VERIFY: PASS`; артефакты ASI `6ff0a343…` (32 788 Б), UE4SS `dac89e2e…` (35 005 Б), core 60 928 Б `790a64ab…`. Ревизор подтвердил локальные копии артефактов и `main.lua` == HEAD; CI/игра ревизором не перезапускались; закрытие PDAR-018/019/020 — после принятия отчёта владельцем и игровых G-108a/b; Steam/soak/матрица на `3aca70d` и PDAR-001 OPEN/P1 остаются внешними воротами; баллы 78/100 без изменений |
| OFF-027 | Упаковка/проверка тестового кандидата 1.2 Alpha 1 для Vortex (runtime `3aca70d`): свежие CI-артефакты ASI/UE4SS, `verify_native_build.py`, Source ZIP, notices, SHA256SUMS | 2026-12-24; artifacts run 51551851855 (`17753946841` ASI, `17754152537` UE4SS); `python tools/verify_native_build.py`; `git archive c1c6eb6` | **HOST-PASS (packaging/verify)** | `NATIVE BUILD VERIFY: PASS`: PE32+ x64, exports/imports, SSP 33/1/2, core `790a64ab…` 60 928 Б одинаков в ASI/UE4SS; layout root `Stalker2/` only (ASI 3 файла, UE4SS 5, `enabled.txt` пустой); `PDA-Ready-1.2-Alpha1-ASI-test.zip` 32 788 Б `6ff0a343…`, `PDA-Ready-1.2-Alpha1-UE4SS-test.zip` 35 005 Б `dac89e2e…`; `PDA-Ready-1.2-Alpha1-Source-3aca70d.zip` 413 323 Б `ca586b10…` (88 записей, notices `eb552c81…`), `SHA256SUMS.txt` 398 Б `094d5b3f…`; локальные копии `Downloads/PDA-Ready-1.2-Alpha1-test-3aca70d` и `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-test-3aca70d\` проверены по SHA256SUMS |
| OFF-028 | Публикация GitHub prerelease `v1.2-alpha1-test-3aca70d` (test candidate, not final release) и проверка публичных URL без авторизации | 2026-12-24; annotated tag `12240d2d…` → `c1c6eb6`; release id `496084951`, `prerelease=true`, `draft=false`; asset ids `934389289` (ASI), `934389348` (UE4SS), `934389436` (Source), `934389550` (SHA256SUMS), `934389672` (Notices) | **HOST-PASS + PUBLISHED PRERELEASE (not stable release)** | Все 5 ассетов скачаны по публичным `releases/download/v1.2-alpha1-test-3aca70d/...` без авторизации: HTTP 200, размеры и SHA256 совпали с локальными; страница релиза HTTP 200; `.url`-ярлыки и README созданы в Downloads и D storage; предыдущая папка `PDA-Ready-1.2-Alpha1-2bf5cd2` не изменялась; стабильный релиз/Nexus не публиковались; ожидается GOG-проверка владельца 10–15 мин и вердикт |

| OFF-029 | PDAR-021 fix: Vortex combo-упаковка (`tools/package_native_vortex.py`, пустой `VortexComboMarker.pak` 0 Б + directory entries), новый prerelease `v1.2-alpha1-test2-3aca70d` и проверка публичных URL | 2026-12-24; tool `package_native_vortex.py`; tag `v1.2-alpha1-test2-3aca70d` → `13cfc63` (CI 51588188659 success); release id `496108852` | **HOST-PASS (packaging/public URLs); GAME-проверка test2 ожидается** | Условия combo-установщика Vortex выполнены для обоих ZIP (ASI/UE4SS: `.lua`/`Binaries` + `.pak` + `Stalker2`); runtime-файлы не менялись (`3aca70d`, core 60 928 Б `790a64ab…`); `PDA-Ready-1.2-Alpha1-UE4SS-test2.zip` 35 133 Б `9f18f26f…`, `ASI-test2.zip` 32 295 Б `33d1f4ae…`, Source 430 475 Б `3e7efaa2…`, SHA256SUMS 400 Б `d6d79072…`, notices `eb552c81…`; все 5 публичных URL без авторизации HTTP 200/размер/SHA256 совпали; локальные копии/`.url` в Downloads и D storage; test1 сохранён; PDAR-021 и Issue #4 открыты до подтверждения владельцем (удалить старый test1, установить test2, проверить `PDA_READY`/`PDA_PREWARM_OK`) |

| OFF-030 | Уникальный combo-маркер `PDAReadyComboMarker.pak` (test3) и проверка публичных URL | 2026-12-24; `tools/package_native_vortex.py`; tag `v1.2-alpha1-test3-3aca70d` → `88cc696` (CI 51593017312 success); release id `496143394` | **HOST-PASS (packaging/public URLs); GAME-проверка test3 ожидается** | В test3 оба runtime-ZIP содержат только уникальный маркер `Stalker2/Binaries/Win64/PDAReadyComboMarker.pak` (0 Б), общий `VortexComboMarker.pak` отсутствует (пересечения с ESR-ZoneRanking-Bridge нет); условия combo-установщика выполнены; runtime-файлы `3aca70d` без изменений; `PDA-Ready-1.2-Alpha1-UE4SS-test3.zip` 35 137 Б `bd6e2d9f…`, `ASI-test3.zip` 32 299 Б `4527d62e…`, Source 441 214 Б `334331cd…`, SHA256SUMS `361c419c…`, notices `eb552c81…`; все 5 публичных URL без авторизации HTTP 200/размер/SHA256 совпали; локальные/D-копии test3; test1/test2 сохранены; PDAR-021/Issue #4 открыты до подтверждения владельцем |
| OFF-031 | 1.2 Alpha 2 dev: PDAR-022 (остановка idle-скана + `PDA_CONTEXT_LOST`) и PDAR-023 (`AUTO_SKIP existing_pda`/`PDA_SHADOW_SKIP real_open`), тесты/verifier/CI | 2026-12-24; runtime коммиты `6626732` + `30c0a61`; CI push [51607913163](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51607913163) success; первый run [51607739252](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51607739252) на `6626732` FAIL pacing-теста `SH_CONFLICT` (1/101, сохранён) | **HOST-PASS** | `30c0a61d681a6da80ba26352c847ede5183dd437`: offline-verify (baseline/package/Lua mocks) success; native-build success: **101 host** (было 89; +12: `pda_worker_sleep_ms` 5/25/50/20/50 мс, `SH_CONFLICT`→idle, `pda_auto_skip_for_real_open`), 71 Lua, clang/lld build, `verify_native_build.py` PASS с маркерами `PDA_PERF event=`, `PDA_CONTEXT_LOST`, `PDA_SHADOW_SKIP real_open`, `AUTO_SKIP existing_pda`, маркером версии `1.2 Alpha 2`; PDAR-022/023 — FIXED-SOURCE+HOST-PASS/CI, не CLOSED | GAME-PASS GOG/Steam Alpha 2 и D04-дельта-ревизия нового SHA — NOT RUN/ожидает |
| OFF-032 | 1.2 Alpha 2 dev: dispatch-артефакты и Windows host-load smoke без игры | 2026-12-24; workflow_dispatch [51608200459](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51608200459) success; ASI stage `PDA-Ready-1.2-Alpha2-ASI-stage.zip` 33 881 Б `66f3ced6acf4790d969056d66b204669f42284190f13c2c9cff6e99c605a207d`, UE4SS stage 36 098 Б `fd8b3757e9dda1db340b41edf83ab1ad3b4e80bae8adbd479dcacda9e1f200c7`; `pda_hostload_alpha2_30c0a61` | **HOST-PASS (host-load smoke; не игра)** | Извлечены: `PDANativeCore.dll` 63 488 Б `28cdb51b98b876d919d3894dc2ddf89b478eb145a028a9ba502c9e22209fef3b` (идентичен в ASI/UE4SS), `PDAReadyASI.asi` 4 096 Б `f2aa6ea0bc6a9b14fabd08113ba0a8620f535184ae81bca8d62f80d3e46caa70`, `PDABootstrap.dll` 4 608 Б `f1f1ea849c1e61e229aa79b37ee634296d703aed812673ba9618ff2bdcfc84a3`, `main.lua` 4 148 Б `edb9d1582f88d0b3766b50eb97833c798f773572c88905438ebba26f7626b662`, config 162 Б `98debcd4…`; `verify_native_build.py` PASS, SSP calls 35/1/2, exports/imports/markers/layout PASS; core hostload: status 0→start_ret=1→status=3 (без executable игры, без падения), log `PDA Native Core 1.2 Alpha 2`, `PDA_ADAPTER=UE4SS`; ASI hostload alive=1, `PDA_ADAPTER=ASI` | Это не GAME-PASS; игровая проверка Alpha 2 — отдельно |
| OFF-033 | 1.2 Alpha 2 dev, PDAR-026 fix: append-only рост `GUObjectArray` в скане (`pda_scan_registry_compatible`) + диагностический монитор 20 мс; CI/dispatch/артефакты | 2026-12-24; `cc53fc742aa80017a68f3f98fc503bbba4311280`; CI push [51611611562](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51611611562) success; dispatch [51611757583](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51611757583) success | **HOST-PASS** | 108 host проверок (+7: рост/chunks/уменьшение `pda_scan_registry_compatible`), 71 Lua, native build/verify PASS; артефакты: ASI stage 33 886 Б `56a8c36491c5645eabfc463312d8107346f9115b58efeaf29460847ca9e73a27`, UE4SS stage 36 103 Б `f8ec5118c79fe8daa7c5a70244b00648cbec261fa946db9cc6eb827573e987bb`, core 63 488 Б `6aeaf91fae80c32a024feb1bddb0def9b9ee825bf35f40eea0ae303430ff3831`, ASI/`PDABootstrap` без изменений (`f2aa6ea0…`/`f1f1ea84…`), `verify_native_build.py` PASS (SSP 35/1/2); PDAR-026 FIXED-SOURCE+HOST-PASS/CI, не CLOSED | Повторный GOG hidden на ~100-модовом профиле и D04-дельта-ревизия — NOT RUN/ожидает |
| OFF-034 | Независимая D04-дельта-ревизия безопасности `3aca70d..cc53fc7` (Alpha 2), read-only, отдельная модель/вендор | 2026-12-24; ревизор Qwen4 Max (`opencode-go/qwen4-max`, Muse Ember 1.1 недоступна в регионе); отчёт `quality/results/2026-12-24-D04-ai-security-review-alpha2-cc53fc7.md` | **PASS WITH CONDITIONS** | Новых P0/P1/P2 нет; 3 P3-наблюдения: PDAR-027 (R-07 `scan.pda_any_seen`/respawn), PDAR-028 (R-08 неатомарный кэш `sh.ov_*`), PDAR-029 (R-09 CI-зеркала без combo-маркера) — OPEN; проверены заморозка runtime (`cc53fc7..HEAD` только docs), вся дельта, 7 артефактов (размеры/SHA256/PE/SSP 35/1/2/маркеры), 108 host host-арифметика, отсутствие ослабления fail-closed/планировщика; условия: принятие владельцем, целевые игровые сценарии (D0+смена мира, `PDA_SHADOW_SKIP` prewindow, respawn после цикла, GOG ASI), внешние ворота не заменены; ревизия не разрешает релиз | Принятие отчёта владельцем и выполнение условий; PDAR-027..029 закрыть/waiver до стабильного релиза |
| OFF-035 | Тестовый prerelease 1.2 Alpha 2 test1 (`cc53fc7`): Vortex ZIP ASI/UE4SS, Source ZIP, SHA256SUMS, notices; проверка публичных URL и локальных/D-копий | 2026-12-24; tag `v1.2-alpha2-test1-cc53fc7` → `bb1022c` (CI push 51623858338 success); release id `496349027`, prerelease=true, draft=false; все 5 URL без авторизации HTTP 200/размер/SHA256 | **HOST-PASS (packaging/public URLs); GAME-видимый тест владельца ожидается** | ASI ZIP 33 409 Б `099e8f33a84708f4fc9b2c0ec445a4b77dea23dbaa11b98630edd6c1d51bc03d`, UE4SS ZIP 36 247 Б `616f75ba5992901edfe7fe87887736d4aec5ab020fea727a1a261aa53726dbb1`, Source 506 270 Б `5f0a3a0854c62e2c26fab5c577fc45505933bfbfc4236e235cf4ad23fb563845`, SHA256SUMS 399 Б `e559f5384bcab49dd6216176d915d68628cbc2c122efdf4991b1d613f760e3ce`, notices 1 687 Б `eb552c81…`; уникальный пустой `PDAReadyComboMarker.pak`; core 63 488 Б `6aeaf91f…` одинаков в ASI/UE4SS; старые test1/test2/test3 не изменялись; локальные/D-копии 12 файлов + `.url`; релиз — test candidate, не stable/Nexus | Видимый игровой тест владельца GOG/Steam, остальные условия до stable; баллы уже 81/100 без новых начислений |
| OFF-036 | dev 1.2 Alpha 3: P3 D04-исправления PDAR-027/028/029 (OpenViews-only auto-skip, per-thread кэши, combo-маркер в CI-стадиях); CI push/диспетч и проверка артефактов | 2026-12-25; `643ab12b4a162cb4b02a0197a86400f172246dbe`; CI push [51683141653](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51683141653) success; dispatch [51683248984](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51683248984) success | **HOST-PASS (CI/артефакты); не публичный релиз** | 108 host, 71 Lua, `NATIVE BUILD VERIFY: PASS`; ASI stage ZIP 34 080 Б `ca6ad6ea6de3c21c67c93436681679e56ab6fe4784553e990d89a8e48603b6cd` (artifact 17808205557), UE4SS stage ZIP 36 297 Б `ebcda2c109046d34a73990e0cb32e457079d124a3255be343f5c37645d8c3fcf` (artifact 17806718820); оба после извлечения: только `Stalker2/`, пустой `PDAReadyComboMarker.pak` 0 Б `e3b0c442…`, core 63 488 Б `57eb350171457a92a931c8214559f173c06c7b50f4db3416e7ce01e760bec1ab` (одинаков), ASI `f2aa6ea0…`, bootstrap `f1f1ea84…`, main.lua 4 148 Б `44e165ac…`; PDAR-027/028/029 FIXED-SOURCE+HOST-PASS/CI, не CLOSED; новый prerelease не выпускался | Независимая D04-дельта-ревизия Alpha 3, игровые сценарии (respawn/смена контроллера, D0+смена мира, prewindow skip, Steam/ASI), PDAR-030/видимый A/B, PDAR-024/025; стабильный релиз/Nexus не одобрены |

| OFF-038 | D04 Alpha 3 addendum (повторная read-only проверка N-01/N-02) и устранение N-03 | 2026-12-25; ревизор Qwen4 Max; runtime `643ab12`; инструментальный коммит `64b5c01`; fix N-03 `82a2027`; CI push `51684649073` success; dispatch `51684704207` success | **PASS WITH CONDITIONS (addendum); N-01/N-02 FIXED; N-03 зарегистрирован → PDAR-033 → FIXED-SOURCE docs** | Отчёты: `quality/results/2026-12-25-D04-ai-security-review-alpha3-643ab12.md` (PASS WITH CONDITIONS) и `...-addendum.md`; ревизор подтвердил N-01 (верификатор: пустой маркер PASS, без маркера PASS, непустой FAIL exit 1; CI порядок Build→Marker→Verify→Upload success) и N-02 (уточнение PDAR-027); новых P0/P1/P2 нет; N-03 (незакоммиченные статусы) исправлен коммитом/пушем `82a2027` (remote HEAD, worktree чист); **владелец принял D04 Alpha 3 + addendum 2026-12-25 для внутреннего тестирования с условиями, PDAR-031/033 CLOSED**. Runtime `643ab12` и его артефакты не изменялись; **владелец принял D04 Alpha 3 + addendum 2026-12-25 для внутреннего тестирования с условиями; PDAR-031/033 CLOSED**; PDAR-027/028/029/032, целевые игры Alpha 3, PDAR-030 и stable/Nexus остаются открытыми | Принятие отчёта/addendum владельцем выполнено; PDAR-027/028/029/032 не CLOSED до критериев/подтверждения; целевые игры/ворота stable/Nexus — NOT DONE |
| OFF-037 | Независимая D04-дельта-ревизия Alpha 3 (`cc53fc7..643ab12`, read-only, Qwen4 Max) | 2026-12-25; отчёт `quality/results/2026-12-25-D04-ai-security-review-alpha3-643ab12.md`; runtime `643ab12`; docs `df314f2` | **PASS WITH CONDITIONS** (новых P0/P1/P2 нет; N-01/N-02 P3) | PDAR-027/028/029 подтверждены построчным анализом/PE-ZIP проверками 34/34/API; N-01 (верификатор не принимал combo-маркер в CI-стадиях) → PDAR-031; N-02 (трассируемость PDAR-027) → PDAR-032; независимость раскрыта (та же модель проверяла свои прежние находки); условия: принятие владельцем, целевые игры на `643ab12`, стабильный релиз/Nexus не одобрены | Принятие отчёта владельцем; исправление N-01/N-02; игры/ворота stable |

| OFF-039 | Тестовый prerelease 1.2 Alpha 3 test1 (`643ab12`): Vortex ZIP ASI/UE4SS, Source ZIP, SHA256SUMS, notices; проверка публичных URL и локальных/D-копий | 2026-12-25; annotated tag `v1.2-alpha3-test1-643ab12` → `09337217cd3da1d4c246d7689d9f6f4924cc03eb` (CI push 51761658761 success); release id `497177399`, prerelease=true, draft=false; все 5 URL без авторизации HTTP 200/размер/SHA256 | **HOST-PASS (packaging/public URLs); GAME-видимый тест владельца ожидается** | ASI ZIP 33 388 Б `335c80edb1c2b4d30e542943bb46bbc9c1e4b8007bebcf0f498ef332f160db61`, UE4SS ZIP 36 226 Б `d731355cb2a4e05d412e30a2e4b519d15ef732f287c7b9ec93b481d07b0bfe29`, Source 567 839 Б `e4e59d9d405ecaae7d900e9a0721fa9637e9a4a788b58e282403701c46b1ebbc`, SHA256SUMS 399 Б `015a3f9b06610846d25de91987a7c900486abb6565a468efec61c46e2860bf7d`, notices 1 687 Б `eb552c810b43bb8c890cf626f8b4dcb1eeb397ad04a72f27db69cf02f0688a15`; asset ids `939850043` (ASI), `939850089` (UE4SS), `939850194` (Source), `939850331` (SHA256SUMS), `939850404` (Notices); runtime-корень только `Stalker2/`, уникальный пустой `PDAReadyComboMarker.pak` 0 Б, core 63 488 Б `57eb350171457a92a931c8214559f173c06c7b50f4db3416e7ce01e760bec1ab` одинаков в ASI/UE4SS, `PDAReadyASI.asi`/`PDABootstrap.dll`/`main.lua`/config; Source 101 запись, 0 запрещённых артефактов; старые test1/test2/test3/Alpha2 test1 не изменялись; локальные/D-копии 12 файлов + `.url`; релиз — test candidate, не stable/Nexus; PDAR-027/028/029/032, PDAR-030, PDAR-024/025 остаются условиями/открытыми; баллы 81/100 без изменений | Видимый игровой тест владельца GOG/Steam, целевые сценарии Alpha 3, остальные условия до stable; финальные ворота/Nexus не одобрены |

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
| G-402 | GOG/Steam | актуальный | `AutoShadow=0/1`, `ShadowSeconds=3/5`, `Diagnostics=0/1` | матрица конфигов | PARTIAL (GOG 16/16 PASS на `2bf5cd2`, §3.3; Steam полная матрица NOT RUN) | GOG 2.1.0 hidden: `AutoShadow=1` 3/5 с на `e650438` (G-103a/b/c); `AutoShadow=1, ShadowSeconds=3, Diagnostics=1` на `17a37bf` (G-104c) и `de3b6ba` (G-104d); `AutoShadow=0, Diagnostics=1` ручные команды (G-104a/b/e); `Diagnostics=0` — G-105a/1.1 и ранее; `2bf5cd2` — все 16 комбинаций ASI/UE4SS × 0/1 × 3/5 × 0/1 PASS (§3.3); Steam hidden/полная матрица — NOT RUN |
| G-402b | GOG 2.1.0 | UE4SS 3.0.1 Beta #0 | `Diagnostics=1` (изолированный/полный профиль) | `PDA_DIAG` раз в 5 с, без адресов; при `5f875f3` — также `PDA_DIAG_VIEW`/`PDA_DIAG_OPENVIEWS` | **PASS (наблюдение/сценарий)** | G-104a/b/c/d/e: 21/32/26/29/35 строк `PDA_DIAG`; при `Diagnostics=0` (G-105a, 1.1) строк нет; формат `state/scan/live/stable/consumed/refl/auto/seconds/diagnostics=1`; G-106b (`5f875f3`): 358 `PDA_DIAG`, 50 событий `PDA_DIAG_VIEW`, 55 строк `PDA_DIAG_OPENVIEWS`; см. `quality/results/2026-12-23-iteration-4-deskdive-commands-diagnostics.md` и `quality/results/2026-12-23-iteration-6-soak-and-view-lifecycle.md` |
| G-403 | GOG/Steam | актуальный | `PDAShadowTest`, `PDAShadowTest5`, `PDAShadowAbort` | команды | **PASS (GOG hidden, UE4SS)**: G-104a/b/e (`17a37bf`/`de3b6ba`) и G-106h (`2bf5cd2`, прямое выполнение в реальном UE4SS); Steam-команды напрямую — NOT RUN | G-106h (`2bf5cd2`, `pda_commands_test_auto_commands_20261223-171057`): `PDATestOut.txt` — `EXEC|PDAShadowTest`→`OK|...`→`DONE|...|ok=true|err=nil`, `EXEC|PDAShadowAbort`→`OK|...`→`DONE|...|ok=true|err=nil`; ядро `SHADOW_REFUSE controller_used`, `SHADOW_ABORT_IDLE`; 3 строки `Native console command bridged`; PDAR-017 CLOSED. G-106g — первый запуск без wake до prewarm: `timeout` (ошибка harness, не продукт), окружение восстановлено |
| G-404 | GOG и Steam | актуальный | полный профиль с `NoTutorialTab` и др. | 2ч+ soak | **PARTIAL**: GOG 2.1.0 2ч+ soak PASS на `de3b6ba` (G-106a) и **`2bf5cd2` (G-106o, 7200,2 с, 1349 CSV, мир загружен)**; Steam полный soak/101-профиль NOT RUN | G-106a/G-106o: 0 ошибок Lua/AOB, 0 новых CrashContext, `other_stalker_seen=false`, окружение восстановлено; Steam visible-циклы ASI/UE4SS PASS, но Steam 101-профиль/soak BLOCKED |
| G-405 | GOG и Steam | актуальный | backup/restore сохранений/конфигов/`mods.txt`/runtime; сбой/восстановление | чек-лист | PARTIAL | В G-103a/b/c, G-103d, G-104–j, G-105a/b, G-106a/b подтверждено восстановление GOG saves/`S2AE.cfg`/`mods.txt`/`UE4SS.log`/runtime, отсутствие leftovers и живых процессов; полный чек-лист на всех платформах и сбойные сценарии — NOT RUN |
| G-406 | GOG/Steam | актуальный | память/производительность без параллельного рендера | замеры | **PARTIAL** | G-106a (7200 с) и **G-106o (`2bf5cd2`, 1349 CSV)**: G-106o после загрузки (fromReady ≥180 с, 1310 сэмплов) private 14 470,8→14 901,6 МБ (пик 15 142,8), WS 20 116,3→18 286,2 МБ (пик 20 134,0), 190–193 threads/9077–9184 handles; 0 утечек/крашей; это hidden idle, не frametime/производительность; Steam/параллельный рендер — NOT RUN |

| G-101 | GOG 2.1.0 | UE4SS 3.0.1 Beta #0 (c253d5…), hidden desktop | 1.2 Alpha 1 UE4SS (`PDABootstrap.dll`+тонкий Lua), config AutoShadow=0, CI artifact `b569d62` | main menu smoke (discovery/layout/config) | **PASS (GAME smoke)** | `PDA_ADAPTER=UE4SS`, RVA разрешены, `PDA_DISCOVERY_OK`, `LAYOUT_OBJECT_ARRAY_OK`, `SHADOW_CONFIG auto=false`, `PDA_READY`; окружение восстановлено; отчёт 2026-12-22 iteration 2 |
| G-102 | GOG 2.1.0 | Ultimate ASI Loader 10.1.0 (`dsound.dll`), hidden desktop | 1.2 Alpha 1 ASI (`PDAReadyASI.asi`+`PDANativeCore.dll`), `PDAShadowConfig.txt` AutoShadow=0, CI artifact `b569d62` | main menu smoke (discovery/layout/config) | **PASS (GAME smoke)** | `PDA_ADAPTER=ASI`, те же RVA, `LAYOUT_OBJECT_ARRAY_OK`, `PDA_CONFIG_FILE=PDAShadowConfig.txt`, `PDA_READY`; окружение восстановлено |
| G-103a | GOG 2.1.0 | UE4SS 3.0.1 Beta #0 (c253d5…), hidden desktop + имитация ввода `P,P,Esc,Esc` до окна | 1.2 Alpha 1 UE4SS (`PDABootstrap.dll`+тонкий Lua), `AutoShadow=1`, `ShadowSeconds=3`, CI-артефакт `e650438` | загрузка сохранения/геймплей, теневой цикл 3 с | **PASS (GAME-PASS для сценария)** | `PDA_ADAPTER=UE4SS`, `PDA_REFLECTION_NAMES_OK`, 3 `PDA_REFLECT_FUNCTION`, `PDA_ASSET_REGISTRY_OK/PATH_OK/LOADED`, `PDA_PREWARM_OK`, `SHADOW_BEGIN_3000MS`, `SHADOW_MODE_BACKGROUND`, `SHADOW_OPEN_MEMBER`, `PDA_SHADOW_ACTIVE`, `SHADOW_RESTORED reason=closed`, `PDA_SHADOW_DONE`; окружение восстановлено (`GOGSavesRestored/S2AeRestored/ModsTxtRestored/UeLogRestored=true`, `Leftovers=[]`, `GameAlive=false`) |
| G-103b | GOG 2.1.0 | Ultimate ASI Loader 10.1.0 (`dsound.dll`), hidden desktop + имитация ввода до окна | 1.2 Alpha 1 ASI (`PDAReadyASI.asi`+`PDANativeCore.dll`), `AutoShadow=1`, `ShadowSeconds=3`, CI-артефакт `e650438` | загрузка сохранения/геймплей, теневой цикл 3 с | **PASS (GAME-PASS для сценария)** | `PDA_ADAPTER=ASI`, `PDA_CONFIG_FILE=PDAShadowConfig.txt`, та же цепочка `PDA_ASSET_*`/`PDA_PREWARM_OK`/`SHADOW_BEGIN_3000MS`/`PDA_SHADOW_ACTIVE`/`SHADOW_RESTORED reason=closed`/`PDA_SHADOW_DONE`; окружение восстановлено |
| G-103c | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop + имитация ввода до окна | 1.2 Alpha 1 UE4SS, `AutoShadow=1`, `ShadowSeconds=5`, CI-артефакт `e650438` | загрузка сохранения/геймплей, теневой цикл 5 с | **PASS (GAME-PASS для сценария)** | `PDA_SHADOW_DEFER hud_not_ready` → `SHADOW_BEGIN_5000MS` → `SHADOW_OPEN_MEMBER` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; окружение восстановлено |
| G-103d | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop | 1.2 Alpha 1 UE4SS, `AutoShadow=1`, `ShadowSeconds=5`; синтетический ввод продолжается во время окна | негативный контроль внешнего открытия реального КПК в окне | **PASS (fail-closed negative)** | `SHADOW_CONFLICT_DURING_WINDOW_EXIT_GAME`, `PDA_CONFLICT_DISABLED`; дальнейших записей нет, процесс жив, окружение восстановлено |
| G-103e | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop без ввода | 1.2 Alpha 1, `AutoShadow=1`, `ShadowSeconds=3` | наблюдение готовности HUD в скрытом desktop | **наблюдение (не GAME-FAIL)** | `OpenViews` пуст >120 с; `PDA_SHADOW_DEFER hud_not_ready` → `PDA_SHADOW_TIMEOUT`, запись в память не выполнялась; ядро fail-closed ждёт HUD; для скрытого harness требуется имитация ввода (видимый пользовательский ввод даёт HUD) |
| G-104 | GOG 2.1.0 | актуальный/3.0.1 | 1.2 Alpha 1: команды `PDAShadowTest*`/`PDAShadowAbort` | smoke команд | **SUPERSEDED** (см. G-104a–j ниже; выполнено на `17a37bf` и `de3b6ba`) | — |
| G-104a | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop + имитация ввода до окна | 1.2 Alpha 1 `17a37bf` (UE4SS ZIP `d6500d9f…`), `AutoShadow=0, Diagnostics=1`, изолированный профиль + тестовый драйвер команд | `PDAShadowTest` (3 с) | **PASS (GAME-PASS для сценария)** | `SHADOW_QUEUED seconds=3` (1 после 6 транзиентных `SHADOW_REFUSE not_ready`) → `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_BACKGROUND` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `PDA_DIAG` 21; мост команд ×3; окружение восстановлено |
| G-104b | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop | `17a37bf`, `AutoShadow=0, Diagnostics=1`, тот же профиль | `PDAShadowTest5` → `PDAShadowAbort` в окне; повторный `PDAShadowTest5`; `PDAShadowAbort` | **PASS (GAME-PASS для сценария)** | `SHADOW_QUEUED seconds=5` → `PDA_PREWARM_OK` → `SHADOW_BEGIN_5000MS` → `PDA_SHADOW_ACTIVE` → `SHADOW_ABORT_REQUESTED` → `SHADOW_RESTORED reason=manual_abort` → `PDA_SHADOW_ABORTED`; `PDA_SHADOW_DONE` отсутствует; `SHADOW_REFUSE controller_used`; `SHADOW_ABORT_IDLE`; `PDA_DIAG` 32; окружение восстановлено |
| G-104c | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop | `17a37bf`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, изолированный профиль | автозапуск + теневой цикл 3 с | **PASS (GAME-PASS для сценария)** | `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_BACKGROUND` → `SHADOW_OPEN_MEMBER` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `PDA_DIAG` 26; 0 ошибок Lua/AOB; окружение восстановлено |
| G-104c2 | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop | `17a37bf`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1` (повтор) | автозапуск prewarm | **FAIL/REPRO PDAR-002** | `AUTO_QUEUED` → `PDA_TICK_SLOT_REJECT` → `PDA_PREWARM_REJECT schedule_or_call_failed`; окно не запускалось; игра жива, окружение восстановлено; исправлено `de3b6ba` (Issue #2 закрыт) |
| G-104d | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop | `de3b6ba` (UE4SS ZIP `8bf2227b…`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, изолированный профиль | автозапуск + цикл 3 с; затем `PDAShadowTest` и `PDAShadowAbort` | **PASS (GAME-PASS для сценария)** | `AUTO_QUEUED` → `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `PDA_DIAG` 29; после цикла `SHADOW_REFUSE controller_used`, затем `SHADOW_ABORT_IDLE`; 0 ошибок Lua/AOB; окружение восстановлено |
| G-104e | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop | `de3b6ba`, `AutoShadow=0, Diagnostics=1`, тот же профиль | `PDAShadowTest5` → `PDAShadowAbort`; повторный `PDAShadowTest5`; `PDAShadowAbort` | **PASS (GAME-PASS для сценария)** | `SHADOW_QUEUED seconds=5` (1) → `PDA_PREWARM_OK` → `SHADOW_BEGIN_5000MS` → `PDA_SHADOW_ACTIVE` → `SHADOW_ABORT_REQUESTED` → `SHADOW_RESTORED reason=manual_abort` → `PDA_SHADOW_ABORTED`; `controller_used`; `SHADOW_ABORT_IDLE`; `PDA_DIAG` 35; окружение восстановлено |
| G-104f | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop | `de3b6ba` (UE4SS ZIP `8bf2227b…`), полный локальный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=1, ShadowSeconds=5, Diagnostics=0`, `-Cycle` | автозапуск, 5 с; `PDA_TICK_SLOT_REJECT` → `PDA_PREWARM_DEFER` | **PASS (GAME-PASS для сценария)** | `AUTO_QUEUED` → `PDA_TICK_SLOT_REJECT count=0 last=255` → `PDA_PREWARM_DEFER schedule_reject` → `PDA_PREWARM_OK` → `SHADOW_BEGIN_5000MS` → `SHADOW_MODE_BACKGROUND` → `SHADOW_OPEN_MEMBER` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `PDA_DIAG` 0; 0 ошибок Lua/AOB; 174,2 с (от ready 158,1 с); восстановлено; `other_stalker_seen=true` (метрики загрязнены) |
| G-104g | GOG 2.1.0 | Ultimate ASI Loader 10.1.0 (`dsound.dll`), hidden desktop | `de3b6ba` (ASI ZIP `f5ba6bb0…`), полный локальный 13-модовый профиль, `AutoShadow=1, ShadowSeconds=5, Diagnostics=1`, `-Cycle` | автозапуск, 5 с ASI | **PASS (GAME-PASS для сценария)** | `PDA_ADAPTER=ASI`, 3 `PDA_REFLECT_FUNCTION`, `PDA_PREWARM_OK` → `SHADOW_BEGIN_5000MS` → `SHADOW_MODE_BACKGROUND` → `SHADOW_OPEN_MEMBER` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `PDA_DIAG` 23; 0 ошибок Lua/AOB; 119,7 с; восстановлено; `other_stalker_seen=true` |
| G-104h | GOG 2.1.0 | Ultimate ASI Loader 10.1.0 (`dsound.dll`), hidden desktop | `de3b6ba`, полный профиль, `AutoShadow=1, ShadowSeconds=3, Diagnostics=0`, `-Cycle` | автозапуск, 3 с ASI | **PASS (GAME-PASS для сценария)** | `PDA_ADAPTER=ASI`, `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_BACKGROUND` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; 11 `PDA_TICK_SLOT_REJECT count=0 last=255` пережиты повтором (0 `PDA_PREWARM_REJECT`); `PDA_DIAG` 0; 0 ошибок Lua/AOB; 167,3 с; восстановлено; `other_stalker_seen=true` |
| G-104i | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop | `de3b6ba`, полный профиль, `AutoShadow=0, ShadowSeconds=5, Diagnostics=1`, 30 с после `PDA_READY` | no-write smoke | **PASS (smoke)**: `PDA_ADAPTER=UE4SS`, `PDA_AUTO_DISABLED`, `PDA_PREWARM_OK=0`, `PDA_SHADOW_ACTIVE=0`, `PDA_DIAG` 7, 0 ошибок Lua/AOB; 54,8 с; восстановлено |
| G-104j | GOG 2.1.0 | Ultimate ASI Loader 10.1.0 (`dsound.dll`), hidden desktop | `de3b6ba`, полный профиль, `AutoShadow=0, ShadowSeconds=5, Diagnostics=1`, 30 с после `PDA_READY` | no-write smoke ASI | **PASS (smoke)**: `PDA_ADAPTER=ASI`, `PDA_AUTO_DISABLED`, `PDA_PREWARM_OK=0`, `PDA_SHADOW_ACTIVE=0`, `PDA_DIAG` 7, 0 ошибок Lua/AOB; 35,8 с; восстановлено; `other_stalker_seen=true` |
| G-105 | GOG/Steam | актуальный | PDAR-001 negative (1.1) / positive (1.2), многочасовой soak, метрики | — | **PARTIAL** (PDAR-001 OPEN/P1) | G-105a/b — короткий 540 с negative/positive; G-106a (`de3b6ba`) и **G-106o (`2bf5cd2`, 7200,2 с, 1349 CSV-сэмплов)** — чистые 2ч+ soak GOG 2.1.0 full-local профиля, 0 ошибок/крашей; Steam visible-циклы ASI/UE4SS PASS (G-202e/G-202h); исходный 101-модовый профиль ESR-076, Steam full matrix/101-профиль и собственный REPRO 1.1 ещё не выполнены |
| G-105a | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop | baseline 1.1 (`main.lua` `12c8c2e3…`, `PDAWarm.dll` `2fee4e84…`), полный локальный профиль (13 модов, вкл. `NoTutorialTab`, `RIP`, `ZoneMessages`, `ZoneRanking`, `ExpSystemRanks`) + `PDALifecycleProbe` 1.1; `AutoShadow=1, ShadowSeconds=3, Diagnostics=0`, 540 с | негативный контроль PDAR-001 | **SURVIVED / наблюдение (не PASS по PDAR-001)** | 540,5 с; 13 строк 1.1-лога, 1 цикл `SHADOW_BEGIN_3000MS`→`SHADOW_CLOSED_RESTORED`; `UE4SS.log` 1652 строки, 0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`; 0 новых CrashContext; окружение восстановлено. Внешний REPRO ESR-076 на локальном 13-модовом профиле за 540 с не воспроизведён |
| G-105b | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop | `de3b6ba` (UE4SS ZIP `8bf2227b…`), тот же полный локальный профиль, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, 540 с | позитивный контроль PDAR-001 | **PASS (короткий soak 540 с)**; PDAR-001 остаётся OPEN/P1 | PASS: 540,1 с, процесс жив; `PDA_READY`→`PDA_PREWARM_OK`→`SHADOW_BEGIN_3000MS`→`PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`; `PDA_DIAG` 102; 0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`; 0 новых CrashContext; два транзиентных `PDA_TICK_SLOT_REJECT count=0 last=255` в `SHADOW_WAIT_START` пережиты повтором (следующий повтор через 250 мс нашёл слот); окружение восстановлено. Это короткий 540-секундный позитивный контроль, не 2ч+ soak. |
| G-106a | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop, эксклюзивный `turn.lock` | `de3b6ba` (UE4SS ZIP `8bf2227b…`), полный локальный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, 7200 с после `PDA_READY` | чистый 2ч+ soak PDAR-001, метрики | **PASS (GAME-PASS soak 7200,5 с)** | 7200,5 с после ready (7228,8 с всего), процесс жив; `PDA_READY`→`PDA_PREWARM_OK`→3 `PDA_REFLECT_FUNCTION`→`PDA_CONTEXT_STABLE`→`SHADOW_BEGIN_3000MS`→`PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`; 1 транзиентный `PDA_TICK_SLOT_REJECT count=0 last=255` пережит, 0 `PDA_PREWARM_REJECT`/конфликтов/таймаутов; `PDA_DIAG` 1432; `UE4SS.log` 132 079 байт, 0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`; 0 новых каталогов `Crashes`; `other_stalker_seen=false`; CSV 1360 сэмплов (private 14,55→14,91 ГБ, пик 15,86; WS пик 17,50, финал 11,12 ГБ; 189 threads/9105 handles); окружение восстановлено (`Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`). PDAR-001 остаётся OPEN/P1 (Steam/исходный 101-модовый профиль не проверены). |
| G-106b | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop | `5f875f3` (UE4SS ZIP `cd455364…`), полный локальный 13-модовый профиль, `AutoShadow=0, Diagnostics=1`, 1800 с после `PDA_READY` + 26 P-зондов (интервал 60 с, удержание 10 с) | диагностика жизненного цикла `W_PDABookView_C`/`OpenViews` | **PASS (наблюдение/диагностика)** | 1800,4 с после ready (1829,7 с всего); `PDA_AUTO_DISABLED`, 0 prewarm/shadow, `PDA_DIAG` 358, 0 ошибок Lua/AOB, 0 новых каталогов `Crashes`; 26 циклов/52 нажатия, первые 3 нажатия во время догрузки без перехода, 49 переходов (`OPEN` 25, `CLOSE` 24), **`NEW=1`, `GONE=0`**; 55 строк `PDA_DIAG_OPENVIEWS` (начальный снимок + 54 изменения), HUD-id неизменен; все 25 открытий использовали один экземпляр КПК (t=132…1788 с); окружение восстановлено. Ограничения: не проверялся длительный простой/GC без открытий; первые зонды стартовали до готовности HUD/КПК. |
| G-106c | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop, эксклюзивный `turn.lock` | `5f875f3` (UE4SS ZIP `cd455364…`), полный локальный 13-модовый профиль, `AutoShadow=0, Diagnostics=1`, 4 цикла до/после простоя, простой 900,5 с | проверка пересоздания `W_PDABookView_C` после длительного простоя | **PARTIAL / наблюдение** (цель по пересозданию — нет нового экземпляра; пост-простойное закрытие не завершено) | До простоя: 4 OPEN/4 CLOSE одним экземпляром (`NEW=1`, `GONE=0`); за 900,5 с простоя событий `W_PDABookView_C` нет (один кратковременный другой объект `OpenViews` t_s=927→931, не КПК); после простоя тот же экземпляр снова открыт (`OPEN` t_s=1310), нового `NEW` нет; `PDA_DIAG` 282, 271 CSV-сэмпл, 0 ошибок Lua/AOB, 0 новых каталогов `Crashes`, `other_stalker_seen=false`; окружение восстановлено. Пост-простойное закрытие не подтвердилось за 5 попыток P, в конце `live=0 stable=0`, harness `probe_fail` (1438,5 с); предварительный запуск harness `…-134254` — `probe_fail` до готовности контроллера (ошибка harness, не продукт). Требуется отдельный контроль закрытия/контекста и смены карты. `quality/results/2026-12-23-iteration-7-long-idle-view-lifecycle.md` |
| G-106d | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop, эксклюзивный `turn.lock` | `a626406` (UE4SS ZIP `8abb8df2…`), полный локальный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, wake-имитация до prewarm | автозапуск + теневой цикл 3 с | **PASS (GAME-PASS для сценария)** | `cycle_done`, 170,2 с (от ready 149,1 с), 9 wake-раундов; `PDA_PREWARM_OK=1` → `SHADOW_BEGIN_3000MS` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; 1 транзиентный `PDA_TICK_SLOT_REJECT` пережит; `conflict=0/timeout=0`; `PDA_DIAG` 30; 32 CSV-сэмпла (private 14 675,6/пик 15 593 МБ; WS 19 359,3/пик 20 331,7 МБ); 0 ошибок Lua/AOB; `ue4ss_bridge_lines=[]` (регресс PDAR-017, исправлен в `2bf5cd2`); окружение восстановлено, `other_stalker_seen=false` |
| G-106f | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop, `turn.lock` | `a626406`, полный локальный профиль, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`; harness без wake-фазы | предварительный запуск harness | **FAIL harness (не продукт)** | `cycle_timeout` 300,3 с, HUD `count=0`; ядро корректно `PDA_SHADOW_DEFER hud_not_ready` → `PDA_SHADOW_TIMEOUT`; окружение восстановлено (`RuntimeClean=true`, `Leftovers=[]`); ограничение harness требующего wake-ввод |
| G-106e-neg | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop, `turn.lock` | `2bf5cd2` (UE4SS ZIP `99bdb7c0…`), полный локальный профиль, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`; старый wake-harness (лишние `P,P,Esc,Esc` после prewarm) | негативный контроль внешнего выхода из окна | **PASS (fail-closed negative)** | `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` → `PDA_SHADOW_ACTIVE` → `SHADOW_CONFLICT_DURING_WINDOW_EXIT_GAME` → `PDA_CONFLICT_DISABLED`; 0 ошибок Lua/AOB; окружение восстановлено (`*Restored=true`, `RuntimeClean=true`, `Leftovers=[]`, `GameAlive=false`), `other_stalker_seen=false`; 2 конфликта, `shadow_done=0` (ожидаемо); ограничение старого harness |
| G-106e | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop, `turn.lock` | `2bf5cd2` (UE4SS ZIP `99bdb7c0…`), полный локальный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`; wake-only harness | автозапуск + теневой цикл 3 с | **PASS (GAME-PASS для сценария)** | `cycle_done`, 174,3 с (от ready 153,7 с), 9 wake-раундов; `PDA_PREWARM_OK=1` → `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_BACKGROUND` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `tick_slot_reject=0`, `conflict=0`, `timeout=0`, `PDA_DIAG` 30; в `UE4SS.log` три строки `[PDA] Native console command bridged` (`PDAShadowTest`, `PDAShadowTest5`, `PDAShadowAbort`), 0 ошибок Lua/AOB/`ACCESS_VIOLATION`; 33 CSV-сэмпла (private 14 646,1/пик 15 826,2 МБ; WS 20 333,0/пик 20 713,7 МБ); `other_stalker_seen=false`; окружение восстановлено (`*Restored=true`, `RuntimeClean=true`, `Leftovers=[]`, `GameAlive=false`) |
| G-106g | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop, `turn.lock` | `2bf5cd2` (UE4SS ZIP `99bdb7c0…`), изолированный профиль + `PDATestDriver`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`; старый `pda_commands_test` без wake-клавиш до prewarm | предварительный запуск harness команд | **FAIL harness (не продукт)** | `timeout` на `wait_auto_prewarm` (180 с); ядро `PDA_READY`/3 `PDA_REFLECT_FUNCTION`/3 строки `Native console command bridged`, но HUD/контекст не дошли до prewarm из-за отсутствия wake-ввода; окружение восстановлено (`*Restored=true`, `Leftovers=[]`, `GameAlive=false`), 0 ошибок Lua/AOB |
| G-106h | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop, `turn.lock` | `2bf5cd2` (UE4SS ZIP `99bdb7c0…`), изолированный профиль + `PDATestDriver`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`; wake-only harness до prewarm | авторский теневой цикл + прямое выполнение `PDAShadowTest`/`PDAShadowAbort` через UE4SS-мост | **PASS (GAME-PASS для сценария; PDAR-017 CLOSED)** | `PDA_READY` → 3 `PDA_REFLECT_FUNCTION` → `PDA_CONTEXT_STABLE` → `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_BACKGROUND` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `PDATestOut.txt`: `DRIVER_LOADED`, `EXEC|PDAShadowTest`/`OK|PDAShadowTest`/`DONE|PDAShadowTest|ok=true|err=nil`, `EXEC|PDAShadowAbort`/`OK|PDAShadowAbort`/`DONE|PDAShadowAbort|ok=true|err=nil`; ядро `SHADOW_REFUSE controller_used` → `SHADOW_ABORT_IDLE`; `UE4SS.log` 3 строки `Native console command bridged`, 0 ошибок Lua/AOB; `PDA_DIAG` 27; окружение восстановлено (`*Restored=true`, `Leftovers=[]`, `GameAlive=false`, `CleanupErrors=[]`); `turn.lock` освобождён |
| G-106n | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop, `turn.lock` | `2bf5cd2` (UE4SS ZIP `99bdb7c0…`), полный локальный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=0, ShadowSeconds=3, Diagnostics=1`; 2 цикла до + 240,3 с простоя + 2 цикла после; короткий пост-простойный контроль закрытия/контекста | проверка закрытия КПК и устойчивости контекста после короткого простоя | **PASS (GAME-PASS для короткого сценария; ограничение harness wake)** | `Phase=completed`, 840,1 с (от ready 818,3 с); 2 pre + 2 post цикла (`PDA_DIAG_VIEW OPEN/CLOSE` 4/4, `NEW=1`, `GONE=0`), простой 240,3 с; после простоя открытие подтвердилось с 5-й P-попытки (`OPEN` t_s=790), закрытия подтверждены (`CLOSE` t_s=797 и 818); `post_context_stable=true` (последний `PDA_DIAG state=0 scan=1 live=1 stable=11`), `PDA_DIAG=163`, CSV-сэмплов 159, 0 ошибок Lua/AOB/CrashContext, `other_stalker_seen=false`; окружение восстановлено (`*Restored=true`, `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`). Ограничение harness: первый wake `P,P,Esc,Esc` в 04:17:37 был до готовности S2AE (S2AE-маркер 04:18:38) и мир не загрузил; wake повторён вручную в 04:22:35, после загрузки первый зонд закрыл оставшийся реальный КПК, далее чистые 2+2 цикла. Предшествующий запуск 04:15:53 остановлен до готовности UI (не зачтён; окружение восстановлено). workdir `pda_diagidle_UE4SS_a0_s3_d1_20261224-041553` |
| G-106o | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop, `turn.lock` | `2bf5cd2` (UE4SS ZIP `99bdb7c0…`), полный локальный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, 7200 с после `PDA_READY`, мир загружен | финальный 2ч+ soak PDAR-001 на точном SHA, метрики | **PASS (GAME-PASS soak 7200,2 с)** | 7200,2 с после ready (7223,1 с всего), процесс жив; `PDA_READY`→`PDA_CONTEXT_STABLE`→`AUTO_QUEUED`→`PDA_PREWARM_OK`→`SHADOW_BEGIN_3000MS`→`PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE` после загрузки мира (`world_loaded=true`, `ue4ss_fjstart_player_found/page_built=true`, FMTX 119 heartbeat: 118 `source game` + 1 стартовый `source none`, все `PDA closed`); 1 транзиентный `PDA_TICK_SLOT_REJECT count=0 last=255` пережит, 0 `PDA_PREWARM_REJECT`/конфликтов/таймаутов; `PDA_DIAG` 1432; `UE4SS.log` 133 350 Б, 0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`; 0 новых `Crashes`; `other_stalker_seen=false`; 1349 CSV-сэмплов; после загрузки (fromReady ≥180 с, 1310 сэмплов) private 14 470,8→14 901,6 МБ (пик 15 142,8), WS 20 116,3→18 286,2 МБ (пик 20 134,0), 190–193 threads/9077–9184 handles (по всему прогону пик private 15 781,8 / WS 20 986,6 МБ); 5 кратковременных `OPENVIEWS count=2` с другим id без OPEN/CLOSE и без конфликтов; `GOGSavesRestored=true` (манифест сохранений отличался при cleanup и восстановлен из pre-test backup), `SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/UeLogRestored/PdaLogRemoved/RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`; workdir `pda_soak2_UE4SS_a1_s3_d1_20261224-062304`. Неудачные harness-попытки сохранены: `…043537` (без HUD wake — timeout, не продукт), `…044029` (короткий cycle-контроль PASS 109,4 с после HUD wake), `…044247` (ошибка PowerShell чтения лога на 4987,7 с / 83 мин, не зачтён, окружение восстановлено), `…061314` (read-sharing ready_timeout 300 с, не зачтён, окружение восстановлено) |
| G-106p | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop, `turn.lock` | `2bf5cd2` (UE4SS ZIP `99bdb7c0…`), полный локальный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=0, ShadowSeconds=3, Diagnostics=1`; 2 цикла до + **900,4 с простоя** + 2 цикла после; автоматический wake harness | длительный пост-простойный контроль закрытия/контекста (закрытие остатка G-106c) | **PASS (GAME-PASS для сценария)** | `Phase=completed`, 1145,1 с (от ready 1120,0 с); мир загружен, wake-раундов 8, UI_READY от ready 126,2 с; 2 pre + 2 post цикла (`probes_opened/closed=4/4`, `PDA_DIAG_VIEW OPEN/CLOSE=5/5`, `NEW=1`, `GONE=0`); после 900,4 с простоя тот же экземпляр `406818:143213` открыт сразу (`OPEN` t_s=1090) и закрыт (`CLOSE` t_s=1098; повторно `OPEN` t_s=1111/`CLOSE` t_s=1120); `post_context_stable=true`, последний `PDA_DIAG state=0 scan=1 live=1 stable=239`; `PDA_DIAG` 223, 215 CSV-сэмплов, 0 ошибок Lua/AOB/CrashContext, `other_stalker_seen=false`; окружение восстановлено (`*Restored=true`, `PdaLogRemoved=true`, `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`); workdir `pda_diagidle_UE4SS_a0_s3_d1_20261224-100505`. Предшествующие попытки harness (`…095129`, `…095537`, `…100003`) остановлены до начала зондов из-за неверного wake/порога UI, не зачтены, окружение восстановлено |
| G-107a-fail | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop, `turn.lock` | `173ef9f` (UE4SS artifact ZIP `9707a6c6…`), полный локальный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`; ветка non-WakeEnter (`P/P/Esc/Esc`) старого `pda_matrix_wake2.ps1` | предварительный запуск harness | **FAIL harness (не продукт)** | Ядро/мост стартовали: `PDA_READY` 35,1 с, 3 `PDA_REFLECT_FUNCTION`, 3 строки `Native console command bridged`, 26 строк лога, 0 ошибок Lua/AOB; harness упал на `PostKey` (`System.Object[]` вместо int, строка 246) до загрузки мира, `Phase=error`; окружение полностью восстановлено (`GOGSavesRestored/SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/UeLogRestored/PdaLogRemoved/RuntimeClean=true`, `Leftovers=[]`, `GameAlive=false`, `CleanupErrors` содержит только ошибку harness); workdir `pda_matrix_UE4SS_a1_s3_d1_20261224-111621`, не зачтён |
| G-107a | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop, `turn.lock` | `173ef9f` (UE4SS artifact ZIP `9707a6c6…`), полный локальный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`; `-WakeEnter` (Space), mode cycle; workdir `pda_matrix_UE4SS_a1_s3_d1_20261224-111739` | автозапуск + теневой цикл 3 с на новом dev-SHA с исправлениями D04-остатка P3 | **PASS (GAME-PASS для сценария)** | `cycle_done`, 124,5 с (ready 20,7 с; fromReady 103,8 с; `keys_rounds=6`); `PDAReady.log` 62 строки, все `CRLF` (`BareLF=0`, `NUL=0`); маркеры: `PDA_DISCOVERY_OK`, 3 `PDA_REFLECT_FUNCTION`, `PDA_ASSET_REGISTRY_OK/PATH_OK/LOADED`, `PDA_CONTEXT_STABLE`, `AUTO_QUEUED`, `PDA_PREWARM_OK`, `SHADOW_BEGIN_3000MS`, `SHADOW_MODE_BACKGROUND`, `SHADOW_OPEN_MEMBER`, `PDA_SHADOW_ACTIVE`, `SHADOW_RESTORED reason=closed`, `PDA_SHADOW_DONE`; `PDA_DIAG` 21, `PDA_DIAG_OPENVIEWS` 2, 0 reject/timeout/conflict/исключений; `UE4SS.log` 3 строки `Native console command bridged`, 0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`; сохранения изменились и восстановлены из pre-test backup (`GOGSavesRestored=true`), `SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/UeLogRestored/PdaLogRemoved/RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`, `other_stalker_seen=false`; 24 CSV (private 14 875 / пик 15 975,8 МБ; WS 20 184,9 / пик 21 125,2 МБ; hidden, не производительность). Не закрывает `PDAR-011/015/016` без независимой D04-дельта-ревизии; Steam/ASI/soak на новом SHA отдельно |
| G-107b | GOG 2.1.0, ASI | штатный ASI-загрузчик GOG (`dsound.dll`, Ultimate ASI Loader x64), hidden desktop, `turn.lock` | `173ef9f` (ASI artifact ZIP `d96775fe…`), полный локальный 13-модовый профиль, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-WakeEnter` (Space), mode cycle; workdir `pda_matrix_ASI_a1_s3_d1_20261224-112950` | автозапуск + теневой цикл 3 с на новом dev-SHA (ASI) | **PASS (GAME-PASS для сценария)** | `cycle_done`, 130,8 с (ready 23,5 с; fromReady 107,3 с; `keys_rounds=7`); `PDAReady.log` 64 строки, все `CRLF` (`BareLF=0`, `NUL=0`); `PDA_ADAPTER=ASI`, `PDA_DISCOVERY_OK`, 3 `PDA_REFLECT_FUNCTION`, `PDA_ASSET_REGISTRY_OK/PATH_OK/LOADED`, `PDA_CONTEXT_STABLE`, `AUTO_QUEUED`, `PDA_PREWARM_OK`, `SHADOW_BEGIN_3000MS`, `SHADOW_MODE_BACKGROUND`, `SHADOW_OPEN_MEMBER`, `PDA_SHADOW_ACTIVE`, `SHADOW_RESTORED reason=closed`, `PDA_SHADOW_DONE`; `PDA_DIAG` 22, `PDA_DIAG_OPENVIEWS` 2, 0 reject/timeout/conflict/исключений; `UE4SS.log` ошибок 0 (ASI-мост команд не используется, `bridge_lines=[]` ожидаемо); сохранения изменились и восстановлены из pre-test backup (`GOGSavesRestored=true`), `SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/UeLogRestored/PdaLogRemoved/RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`, `other_stalker_seen=false`; 25 CSV (private 14 917,7 / пик 15 961,5 МБ; WS 18 831,9 / пик 19 773 МБ; hidden, не производительность). Не закрывает `PDAR-011/015/016` без независимой D04-дельта-ревизии; Steam/soak на новом SHA отдельно |
| G-108a | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop, `turn.lock` | `3aca70d` (UE4SS artifact ZIP `dac89e2e…`), полный локальный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-WakeEnter` (Space), mode cycle; workdir `pda_matrix_UE4SS_a1_s3_d1_20261224-121041` | автозапуск + теневой цикл 3 с на финальном dev-SHA с исправлениями PDAR-018/019/020 | **PASS (GAME-PASS для сценария)** | `cycle_done`, 125,5 с (ready 34,5 с; fromReady 91,0 с; `keys_rounds=5`); `PDAReady.log` 62 строки все `CRLF` (`BareLF=0`, `NUL=0`); полный цикл `PDA_PREWARM_OK` (через 1 транзиентный `PDA_TICK_SLOT_REJECT`/`PDA_PREWARM_DEFER schedule_reject`, пережит) → `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_BACKGROUND` → `SHADOW_OPEN_MEMBER` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `PDA_DIAG` 18, `PDA_DIAG_OPENVIEWS` 2, 0 `PDA_PREWARM_REJECT`/timeout/conflict/исключений; `UE4SS.log` 3 строки `Native console command bridged`, 0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`; сохранения и окружение восстановлены (`GOGSavesRestored/SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/UeLogRestored/PdaLogRemoved/RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`, `other_stalker_seen=false`); 24 CSV (private 14 829,8 / пик 15 893,8 МБ; WS 16 702,9 / пик 17 946,5 МБ; hidden, не производительность) |
| G-108b | GOG 2.1.0, ASI | штатный ASI-загрузчик GOG (`dsound.dll`, Ultimate ASI Loader x64), hidden desktop, `turn.lock` | `3aca70d` (ASI artifact ZIP `6ff0a343…`), полный локальный 13-модовый профиль, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-WakeEnter` (Space), mode cycle; workdir `pda_matrix_ASI_a1_s3_d1_20261224-122121` | автозапуск + теневой цикл 3 с на финальном dev-SHA (ASI) | **PASS (GAME-PASS для сценария)** | `cycle_done`, 138,5 с (ready 24,0 с; fromReady 114,6 с; `keys_rounds=7`); `PDAReady.log` 65 строк (harness `lines=64`) все `CRLF` (`BareLF=0`, `NUL=0`); `PDA_ADAPTER=ASI`, полный цикл `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_BACKGROUND` → `SHADOW_OPEN_MEMBER` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `PDA_DIAG` 22, `PDA_DIAG_OPENVIEWS` 2, 0 reject/timeout/conflict/исключений; ошибок `UE4SS.log` 0 (`bridge_lines=[]` ожидаемо); сохранения и окружение восстановлены (`GOGSavesRestored/SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/UeLogRestored/PdaLogRemoved/RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`, `other_stalker_seen=false`); 26 CSV (private 14 719,7 / пик 15 944,8 МБ; WS 17 730,8 / пик 19 419,6 МБ) |
| G-108c | GOG 2.1.0 | UE4SS 3.0.1 Beta #0, hidden desktop, `turn.lock` | `3aca70d` (UE4SS artifact ZIP `dac89e2e…`), полный локальный 13-модовый профиль + `PDALifecycleProbe`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, планируемый лимит 7200 с; early-stop harness `pda_soak2_early.ps1`; workdir `pda_soak2_UE4SS_a1_s3_d1_20261224-123659` | soak с контролем метрик; по решению владельца досрочная остановка после ≥30 мин при отсутствии тенденций утечки/деградации | **PASS (owner-approved early-stop soak; 4496,1 с от ready; полные 7200 с не выдержаны)** | `Phase=owner_early_stop`, 4530,9 с всего / fromReady **4496,1 с (~74,9 мин)**; ready 34,8 с, world_loaded 94,3 с, S2AE_READY 184,6 с; `hud_wake_rounds=1`; 848 CSV-сэмплов; `PDAReady.log` 942 строки все `CRLF` (`BareLF=0`, `NUL=0`); маркеры discovery/3 reflect/asset/context/prewarm/shadow cycle/`PDA_DIAG` 895/`OPENVIEWS` 2/`state=0 live=1 stable=452`; 0 reject/timeout/conflict/исключений; `UE4SS.log` 129 752 Б: 0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`, 3 строки моста, FMTX 156/169 cells live, PDA closed; метрики: private после загрузки 14 572,5→14 955,5 МБ (блочные средние 10–30 мин 14 534→14 586; 65–75 мин 14 883→14 901; пик загрузки 15 782,7), WS пик 20 323,1→финал 14 103,1 МБ, threads 190–191, handles после 35-й мин 9075–9086 (без роста); сохранения/конфиги/логи восстановлены (`GOGSavesRestored/SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/UeLogRestored/PdaLogRemoved/RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`, `other_stalker_seen=false`, `crash_dirs=0`). **Примечание harness:** вспомогательный монитор не снял снимок на 30-й мин (ошибка разбора даты / поиска живого лога не в workdir); снимок снят вручную на ~74-й мин, затем создан `owner_early_stop.flag`. Полные 7200 с формально не выдержаны; owner-approved early stop по критерию ≥30 мин без тенденций утечки/деградации. Не заменяет Steam/ASI/матрицу/производительность |
| G-202b | Steam 2.1.5 | c253d5… + временный фикс сигнатур 2.1.5 (Nexus 3405) | 1.2 Alpha 1 UE4SS, AutoShadow=0 | hidden desktop smoke | **BLOCKED/NOT RUN** | попытка: UE4SS не дошёл до загрузки Lua-модов в hidden desktop (ранняя инициализация; аналог ESR-072); `PDAReady.log` не создан; окружение восстановлено. Нужен видимый Steam-прогон по согласованию |
| G-202c | Steam 2.1.5 | UE4SS 2.1.5 + фикс сигнатур 2.1.5 (применён временно, затем восстановлен исходный) | `a626406` (UE4SS ZIP `8abb8df2…`), Steam `Stalker2.exe` через `steam.exe -applaunch 1643320` с `-UserDir` (ошибочный формат аргумента в harness), видимый запуск/DeskDive | видимый smoke/полный цикл | **PARTIAL / BLOCKED (не PASS)** | Нативное ядро дошло до `PDA_READY`, 3 `PDA_REFLECT_FUNCTION`, `PDA_CONTEXT_STABLE` (безопасные id), `PDA_PREWARM_OK`; игра осталась на титульном экране «Для продолжения нажмите любую клавишу» (аргумент `-UserDir` разбит Steam на два токена — ошибка harness), HUD не появился; ядро корректно `PDA_SHADOW_DEFER hud_not_ready count=0` → `PDA_SHADOW_TIMEOUT`; в логе выявлен реальный регресс Lua-моста PDAR-017 (`Native core path unavailable: unexpected script location` ×3, исправлен `2bf5cd2`); DeskDive-сессия переведена оператором в `paused` (`pause_cause=operator`), локальный Confirm не обходился; процесс остановлен по таймауту 15 мин; окружение восстановлено: `RuntimeClean=true`, runtime/мод-каталог удалены, `UE4SS.log` 373 560 Б `626aaae8…`, `mods.txt` `ad2a4fd4…`, `S2AE.cfg` `bb0ec92e…`, `S2AE.log` `a0b281e1…`, сигнатуры исходные, `Saved` 219/219 файлов совпали с исходным манифестом; нужен чистый видимый повтор с корректным `-UserDir` и локальным управлением |
| G-202d | Steam 2.1.5 | UE4SS 2.1.5 + временный фикс сигнатур 2.1.5 (исходный восстановлен) | `2bf5cd2` (UE4SS ZIP `99bdb7c0…`), запуск через Steam `-applaunch 1643320` с `-UserDir=<path>` одним аргументом, видимый desktop + DeskDive | видимый smoke/цикл `AutoShadow=1, ShadowSeconds=3, Diagnostics=1` | **PARTIAL / BLOCKED (не PASS)** | `-UserDir=` передан одним аргументом (подтверждено `LaunchCommand`); ядро `PDA_READY`, 3 `PDA_REFLECT_FUNCTION`, 3 строки `Native console command bridged`, `PDA_CONTEXT_STABLE` (`controller/pawn/engine`), `AUTO_QUEUED`, `PDA_PREWARM_OK 378326:130950`; из-за простоя на титульном экране без ввода ~5 мин — корректный fail-closed `PDA_SHADOW_DEFER hud_not_ready count=0 cap=0 first_id=0xFFFFFFFF fg=0` → `PDA_SHADOW_TIMEOUT`; после одного видимого `P` через DeskDive мир/HUD загрузились (`live=1`, `PDA_DIAG_OPENVIEWS count=1 ... t_s=226`, повторный `PDA_CONTEXT_STABLE`), но автопопытка уже была израсходована — полный цикл не выполнен. Остановка после `DeskDive session_stop` + `stop`-файл; окружение восстановлено: `EnvRestored=true`, `SavedOriginalUnchanged=true` (219/219 файлов манифеста), `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `UE4SS.log` 373 560 Б `626aaae8…`, `mods.txt` `ad2a4fd4…`, `S2AE.cfg` `bb0ec92e…`, `S2AE.log` `a0b281e1…`, сигнатуры исходные; DeskDive MCP остановлен, `turn.lock` освобождён. Нужен повтор с prompt-нажатием сразу после старта |
| G-202e | Steam 2.1.5 | UE4SS 2.1.5 + временный фикс сигнатур 2.1.5 (исходный восстановлен после теста) | `2bf5cd2` (UE4SS ZIP `99bdb7c0…`), Steam `Stalker2.exe` через `-applaunch 1643320`, `-UserDir=<path>` одним аргументом, видимый desktop + DeskDive; профиль Steam с существующими модами + `PDALifecycleProbe` | видимый цикл `AutoShadow=1, ShadowSeconds=3, Diagnostics=1` | **PASS (GAME-PASS для видимого цикла UE4SS на Steam 2.1.5)** | `PDA_READY`, 3 `PDA_REFLECT_FUNCTION`, 3 строки `Native console command bridged`, `PDA_CONTEXT_STABLE manager=37765:1616`, `AUTO_QUEUED controller=284835:82248 stable=4`, `PDA_PREWARM_OK 378327:130988`, `PDA_SHADOW_DEFER hud_not_ready count=0 cap=0 first_id=0xFFFFFFFF fg=1` во время загрузки → после загрузки/HUD (`live=1`, `PDA_DIAG_OPENVIEWS count=1 cap=2 ids=293293:83164 t_s=151`): `SHADOW_BEGIN_3000MS` → **`SHADOW_MODE_FOREGROUND`** → `SHADOW_OPEN_MEMBER 378327:130988` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; 0 конфликтов/таймаутов; `UE4SS.log` 121 523 Б: `ProcessLocalScriptFunction address` найден, 0 AOB/`Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/`ACCESS_VIOLATION`; видимое одиночное нажатие `P` через DeskDive перевело титульный экран в загрузку; `DeskDive session_stop` + остановка своего MCP `4276` до `stop`-файла; `EnvRestored=true`, `SavedOriginalUnchanged=true`, `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `Errors=[]`; `turn.lock` освобождён 17:30:10. Примечание: после освобождения слота другой агент запустил Steam `Stalker2.exe` без `-UserDir` — требует последующей сверки/восстановления оригиналов из `workdir\backup` после его слота |
| G-202f | Steam 2.1.5, ASI | Ultimate ASI Loader (Steam `dsound.dll`) + S2AE 2.2.3 | `2bf5cd2` ASI ZIP `0f3e07b4…`, приватный DeskDive `--headless` (изолированный HOME), visible v2 | видимый ASI `AutoShadow=1, ShadowSeconds=3, Diagnostics=1` | **FAIL harness (фокус ввода), не продукт** | Приватный DeskDive запущен/зарегистрирован; клик по taskbar попал в Edge, `P` ушла не в игру, игра осталась на титульном экране; остановлено `stop`; `EnvRestored=true`, `SavedOriginalUnchanged=true`, `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`; `workdir=pda_steam_visible2_ASI_a1_s3_d1_20261223-193924` |
| G-202g | Steam 2.1.5, ASI | Ultimate ASI Loader (Steam `dsound.dll`) + S2AE 2.2.3 | `2bf5cd2` ASI ZIP `0f3e07b4…`, приватный DeskDive `--headless` (изолированный HOME), visible v2 + Win32 focus | видимый ASI `AutoShadow=1, ShadowSeconds=3, Diagnostics=1` | **PARTIAL / BLOCKED (не PASS)** | Зарегистрированы Steam-лончер, `Stalker2.exe`, `Stalker2-Win64-Shipping.exe`, `deskdive.exe`; 1-й `P` до фокуса, 2-й при `FOCUS_GAME ok=True active=S.T.A.L.K.E.R. 2`; `PDA_READY`, 3 `PDA_REFLECT_FUNCTION`, `PDA_CONTEXT_STABLE manager=37753:1616`, `AUTO_QUEUED controller=284828:82245`, `PDA_PREWARM_OK 377242:129998`, `PDA_SHADOW_DEFER hud_not_ready count=0 cap=0 first_id=0x00000000FFFFFFFF fg=1`; S2AE log — auto-Continue dispatched true; затем `PDA_SHADOW_TIMEOUT`, `PDA_DIAG_OPENVIEWS count=0` (мир/HUD не подтверждены; причина не локализована); остановлено; `EnvRestored=true`, `SavedOriginalUnchanged=true`, `RuntimeClean=true`, `Leftovers=[]`, `Errors=[]`; `workdir=pda_steam_visible2_ASI_a1_s3_d1_20261223-195048` |
| G-202h | Steam 2.1.5, ASI | Ultimate ASI Loader (Steam `dsound.dll`) + S2AE 2.2.3 | `2bf5cd2` ASI ZIP `0f3e07b4…` (D: storage), приватный DeskDive `--headless` (изолированный HOME), visible v2 + `-AutoFocus`, control-файл `key p` | видимый ASI `AutoShadow=1, ShadowSeconds=3, Diagnostics=1` | **PASS (GAME-PASS для видимого цикла ASI)** | Зарегистрированы Steam-лончер, `Stalker2.exe`, `Stalker2-Win64-Shipping.exe`, `deskdive.exe`; `AUTO_FOCUS_GAME ok=True`; `P` через приватный DeskDive после S2AE auto-load; `PDA_READY` → 3 `PDA_REFLECT_FUNCTION` → `PDA_CONTEXT_STABLE manager=37760:1616` → `AUTO_QUEUED` → `PDA_PREWARM_OK 377240:130029` → `PDA_SHADOW_DEFER hud_not_ready` → `PDA_SHADOW_DEFER recent_or_invalid_input_stamp` → `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_FOREGROUND` → `SHADOW_OPEN_MEMBER` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `Phase=success`, `EnvRestored=true`, `SavedOriginalUnchanged=true`, `RuntimeClean=true`, `Leftovers=[]`, `Errors=[]`, `CleanupErrors=[]`; workdir `…034729` |
| G-202i | Steam 2.1.5, UE4SS | UE4SS + временный FixZip 2.1.5, видимый запуск, приватный DeskDive, TurnQueue v2 | `3aca70d` (UE4SS ZIP `dac89e2e…`), текущий Steam-профиль владельца (~100 Vortex-источников / 13 UE4SS-модов), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, max 15 мин; workdir `pda_steam_visible2_UE4SS_a1_s3_d1_20261224-140056` | видимый 15-мин smoke Steam 2.1.5 | **FAIL harness timing (не продукт); полный цикл не выполнен** | Phase `timeout`, 913,7 с; ядро/Lua-мост/контекст/prewarm OK (`PDA_READY`, 3 `PDA_REFLECT_FUNCTION`, 3 строки моста, `PDA_CONTEXT_STABLE`, `PDA_PREWARM_OK`, `PDA_SHADOW_DEFER hud_not_ready count=0 cap=0` → `PDA_SHADOW_TIMEOUT`), 0 ошибок Lua/AOB/reflection/SNAPSHOT/ACCESS_VIOLATION; harness отправил `P` слишком рано до появления splash, игра осталась на «Для продолжения нажмите любую кнопку»; окружение восстановлено (`SavedOriginalUnchanged=true`, `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `Errors=[]`, `EnvRestored=true`) |
| G-202j | Steam 2.1.5, UE4SS | UE4SS + временный FixZip 2.1.5, видимый запуск, приватный DeskDive, TurnQueue v2; `key p` вручную после splash (14:19:39) | `3aca70d` (UE4SS ZIP `dac89e2e…`), текущий Steam-профиль владельца (~100 Vortex-источников / 13 UE4SS-модов), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, max 15 мин; workdir `pda_steam_visible2_UE4SS_a1_s3_d1_20261224-141902` | видимый 15-мин smoke Steam 2.1.5 (повтор с корректным вводом) | **FAIL/частичный (не PASS полного цикла); продукт без ошибок** | Phase `timeout`, 903,9 с; `CONTROL_CMD key [p] focus=True` в 14:19:39; игра показала экран загрузки/совет №77, `FJSTART` `player found`/XStartQuest и вкладки (14:23:04), но к 14:22:53 и до конца слота снова титульный экран «Для продолжения нажмите любую кнопку»; `FMTX` heartbeat оставался 0/169 cells live, `source none`; HUD не появился: `PDA_SHADOW_DEFER hud_not_ready count=0 cap=0` → `PDA_SHADOW_TIMEOUT`, полный теневой цикл не выполнялся; 0 ошибок Lua/AOB/reflection/SNAPSHOT/ACCESS_VIOLATION (`UE4SS.log` 116 593 Б, 3 строки моста; `PDAReady.log` 18 043 Б); окружение восстановлено (`SavedOriginalUnchanged=true`, `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `Errors=[]`, `EnvRestored=true`). Требуется решение владельца: принять ограниченный fail-closed smoke как waiver либо диагностировать загрузку текущего 100-модового Steam-профиля |
| G-202k | Steam 2.1.5, UE4SS | UE4SS + временный FixZip 2.1.5, видимый запуск, приватный DeskDive (автоклав/AutoFocus отключены — клавишу нажал владелец), TurnQueue v2 | `3aca70d` (UE4SS ZIP `dac89e2e…`), текущий Steam-профиль владельца (~100 Vortex-источников / 13 UE4SS-модов, включая `NoTutorialTab`, `RIP`, `ZoneMessages`, `ZoneRanking`, `DLFR`, `FactionMatrix`, `FJStart`, `FraktionsBeitrittNative`, `iDekMoreQuickSlots`, `InventoryTabs`, `ExpSystemRanks 2.6.1`, `ESRZoneRankingBridge`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, max 15 мин; workdir `pda_steam_visible2_UE4SS_a1_s3_d1_20261224-144844` | видимый 15-мин Steam 2.1.5 полный цикл (ручное нажатие владельца) | **PASS (GAME-PASS для сценария; условное решение владельца «если всё ок» применено)** | `Phase=success`, elapsed **904,0 с** (15 мин 04 с); `CYCLE_DONE_15M_CONTINUE elapsed=203,3s keys=0` (клавишу нажал владелец, harness ввод не отправлял); `PDAReady.log` 18 281 Б, **241 строка** все CRLF (`BareLF=0`, `NUL=0`): `PDA_READY=1`, `PDA_REFLECTION_NAMES_OK=1`, 3 `PDA_REFLECT_FUNCTION`, 3 `PDA_CONTEXT_STABLE`, `AUTO_QUEUED=1`, `PDA_PREWARM_OK=1`, `SHADOW_BEGIN_3000MS=1`, `SHADOW_MODE_FOREGROUND=1`, `PDA_SHADOW_ACTIVE=1`, `SHADOW_RESTORED reason=closed=1`, `PDA_SHADOW_DONE=1`, `PDA_DIAG` 174, 2 записи `PDA_DIAG_OPENVIEWS` (`count=1 cap=2`); 15 транзиентных `PDA_TICK_SLOT_REJECT count=0 last=255` пережиты, 0 `PDA_PREWARM_REJECT`/`PDA_SHADOW_TIMEOUT`/conflict/exception; `UE4SS.log` 119 614 Б: 3 строки `Native console command bridged`, 0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`/`Fatal`; `FJSTART player found=1`, `page 'My Faction' built=1`, `FMTX` heartbeat 156/169 cells live `source game` до конца; окружение восстановлено (`SavedOriginalUnchanged=true`, `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, `Errors=[]`, `EnvRestored=true`), Steam runtime/mods чистые, `Stalker2*` 0, очередь `idle`; GOG-установка не затрагивалась. G-202i/G-202j сохранены как неудачные harness-попытки. По условному решению владельца 2026-12-24 («если всё ок считаем выполненным») после успешного G-202k оставшиеся пункты считаются выполненными (с явными ограничениями: полная матрица/производительность/Steam ASI отдельно не измерялись; исходный GOG 101-профиль/негативный REPRO 1.1 не воспроизводились) |
| G-202l | GOG 2.1.0, UE4SS | UE4SS v3.0.1 Beta #0 (GOG), видимый рабочий стол владельца, Vortex (`hardlink_activator`) | prerelease `v1.2-alpha1-test-3aca70d` (`PDA-Ready-1.2-Alpha1-UE4SS-test.zip` 35 005 Б `dac89e2e…`), профиль владельца (~100 источников/модов), ручной тест 3 цикла | 3 теста GOG: загрузка мира, немедленное открытие КПК; проверка раннего прогрева | **FAIL (упаковка/Vortex; не native crash)** | Vortex определил ZIP как `stalker2heartofchornobyl-scripts` (`instructions=3`, `added=3`), развернул только `Scripts/{main.lua,PDABootstrap.dll,ShadowConfig.txt}` в `PDALifecycleProbe`; `PDANativeCore.dll` и `enabled.txt` не развёрнуты; `PDAReady.log` 39 Б только `PDA_BOOTSTRAP_FAILURE UE4SS CORE_LOAD`; `UE4SS.log`: 3× `Native command symbol missing` + `Native bootstrap invoked`, нет `PDA_READY`/`PDA_PREWARM_OK`/`SHADOW_*`; вкладки собраны только при открытии (FMTX build #1/#2/#3). Зарегистрирован **PDAR-021** (Issue #4); исправленный test2 опубликован (OFF-029) — ожидается повторный тест владельца |
| G-202m | GOG 2.1.0, UE4SS | UE4SS v3.0.1 Beta #0, hidden desktop, TurnQueue v2 (`OpenCode-PDA`), профиль владельца ~100 модов | Alpha 2 dev `30c0a61` (UE4SS stage `fd8b3757…`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-Cycle -WakeEnter`, `-MaxWaitSec 360`; workdir `pda_matrix_UE4SS_a1_s3_d1_20261224-175833` | цикл prewarm/shadow после загрузки мира на ~100-модовом профиле | **FAIL (cycle_timeout; PDAR-026 REPRO; не crash)** | `Phase=cycle_timeout`, 360,4 с (337,9 с от ready); мир/HUD загрузились (`new world` 17:59:40, моды работают), но `PDA_DIAG state=0 scan=1 live=0 stable=0` во всех 68 сэмплах (66/68 `scan=1`), `PDA_DIAG_OPENVIEWS count=1 cap=2 t_s=281`, `PDA_CONTEXT_STABLE`/`PDA_PREWARM_OK`/`SHADOW_*` отсутствуют; 0 Lua/AOB/ACCESS/Crash, процесс жив; сохранения/S2AE/mods/UE4SS.log и развёрнутый test3 восстановлены (`PreExistingRestored=true`, `Leftovers=[]`). Зарегистрирован **PDAR-026** (Issue #9, P1); исправление `cc53fc7` (OFF-033); повторный GOG hidden прогон — см. G-202n |
| G-202n | GOG 2.1.0, UE4SS | UE4SS v3.0.1 Beta #0, hidden desktop, TurnQueue v2 (`OpenCode-PDA`), профиль владельца ~100 модов | Alpha 2 dev `cc53fc7` (UE4SS stage `f8ec5118…`, core `6aeaf91f…`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-Cycle -WakeEnter`; workdir `pda_matrix_UE4SS_a1_s3_d1_20261224-181301` | PDAR-026 fix + цикл prewarm/shadow на ~100-модовом профиле | **PARTIAL (PDAR-026 fix подтверждён: context stable + prewarm; `PDA_SHADOW_TIMEOUT` из-за остановки wake-harness до готовности HUD)** | `PDA_CONTEXT_STABLE` на `since_ready_ms=58219` (t_s=58), `PDA_PERF prewarm ms=187 since_ready_ms=58531`, `PDA_PREWARM_OK 377154:123823`; затем `PDA_SHADOW_DEFER hud_not_ready count=0 cap=0 fg=0` и 23× `PDA_TICK_SLOT_REJECT count=0 last=255` → `PDA_SHADOW_TIMEOUT` (120 с); `Phase=timeout`, elapsed=201,4 с (178,9 от ready), keys_rounds=4. Причина таймаута: harness прекращал слать WakeEnter (Space) при появлении `PDA_PREWARM_OK`, поэтому экран загрузки не был закрыт и HUD/`OpenViews` оставались пустыми; после исправления wake-loop (слать Space до `SHADOW_BEGIN`/`DONE`/timeout) — повторный прогон. 0 Lua/AOB/ACCESS/Crash; сохранения/S2AE/UE4SS.log/test3 восстановлены (`PreExistingRestored=true`) |
| G-202o | GOG 2.1.0, UE4SS | UE4SS v3.0.1 Beta #0, hidden desktop, TurnQueue v2 (`OpenCode-PDA`), профиль владельца ~100 модов | Alpha 2 dev `cc53fc7` (UE4SS stage `f8ec5118…`, core `6aeaf91f…`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-Cycle -WakeEnter`, исправленный wake-loop (Space до `SHADOW_BEGIN`/`DONE`/timeout); workdir `pda_matrix_UE4SS_a1_s3_d1_20261224-181909` | полный цикл prewarm+shadow на ~100-модовом профиле (позитив после G-202m/G-202n) | **PASS (cycle_done; не публичный релиз)** | `Phase=cycle_done`, elapsed=93,9 с (70,5 с от ready), keys_rounds=4, process_alive_at_end=true; `PDAReady.log` 60 строк: `PDA_READY`→3 `PDA_REFLECT_FUNCTION`→`PDA_DIAG_OPENVIEWS count=1 cap=2 t_s=56`→`PDA_CONTEXT_STABLE` (`since_ready_ms=65078`)→`AUTO_QUEUED`→`PDA_PREWARM_OK 386085:132899` (`PDA_PERF prewarm ms=110 since_ready_ms=65313`)→`SHADOW_BEGIN_3000MS`/`SHADOW_MODE_BACKGROUND` (`since_ready_ms=65500`)→`PDA_SHADOW_ACTIVE`→1 транзиентный `PDA_TICK_SLOT_REJECT`→`SHADOW_RESTORED reason=closed` (`PDA_PERF shadow_end ms=3094 since_ready_ms=68594`)→`PDA_SHADOW_DONE`; `PDA_DIAG` 14, `timeout=0`, конфликтов 0; `UE4SS.log`: 3 строки моста, 0 ошибок Lua/AOB/reflection/ACCESS/Crash; FMTX/FJ native добавили вкладки, FMTX/FJ Lua построили страницы в теневом окне (`own PDA tab added`, `page 'My Faction' built`); metrics 18 сэмплов: WS max 21 259 МБ/last 20 574 МБ, private max 15 105 МБ/last 13 775 МБ; сохранения/S2AE/mods/UE4SS.log и развёрнутый test3 восстановлены (`PreExistingRestored=true`, `RuntimeClean=true`, `CleanupErrors=[]`, `GameAlive=false`) | GAME-PASS только для базового hidden-цикла на ~100-модовом профиле; PDAR-022 (idle-stop при `Diagnostics=0`), PDAR-023 (реальное открытие КПК/skip), Steam, D04-ревизия Alpha 2 — NOT RUN/не закрыты |
| G-202p | GOG 2.1.0, UE4SS | UE4SS v3.0.1 Beta #0, hidden desktop, TurnQueue v2 (`OpenCode-PDA`), профиль владельца ~100 модов | Alpha 2 dev `cc53fc7` (UE4SS stage `f8ec5118…`, core `6aeaf91f…`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-Cycle -WakeEnter -OpenPdaOnHud` (P нажат при `PDA_DIAG_OPENVIEWS count=1`); workdir `pda_matrix_UE4SS_a1_s3_d1_20261224-185235` | целевой сценарий PDAR-023: реальное открытие КПК до prewarm → `AUTO_SKIP existing_pda`, без prewarm/shadow | **PASS (skip_done; реальный PDA открыт, auto-skip сработал)** | `Phase=skip_done`, elapsed=91,0 с (64,5 с от ready), keys_rounds=5 (4 Space + P), process_alive_at_end=true; `PDAReady.log` 44 строки: `PDA_READY`→3 reflection→`PDA_DIAG_OPENVIEWS count=1 cap=2 t_s=59`→`PDA_CONTEXT_STABLE` (`since_ready_ms=62203`)→`PDA_DIAG_OPENVIEWS count=2 cap=2 ids=<HUD>|<PDA>` (`t_s=62`)→`AUTO_SKIP existing_pda controller=284828:82261`; `PDA_PREWARM_OK`/`SHADOW_*`/`PDA_CONFLICT` отсутствуют (`prewarm_ok=0`, `shadow_*=0`, conflict=0, timeout=0), 0 Lua/AOB/ACCESS/Crash; `UE4SS.log`: FMTX/FJ native `PDA open: 11 tabs/11 pages`, FMTX/FJ Lua строили страницы при реальном открытии; сохранения/S2AE/mods/UE4SS.log/test3 восстановлены (`PreExistingRestored=true`, `RuntimeClean=true`, `GameAlive=false`) | GAME-PASS для `AUTO_SKIP existing_pda` (реальный КПК до prewarm); ветка `PDA_SHADOW_SKIP real_open` в prewindow, ASI/Steam и D04-ревизия — NOT RUN; PDAR-023 не CLOSED |
| G-202q | GOG 2.1.0, UE4SS | UE4SS v3.0.1 Beta #0, hidden desktop, TurnQueue v2 (`OpenCode-PDA`), профиль владельца ~100 модов | Alpha 2 dev `cc53fc7` (UE4SS stage `f8ec5118…`, core `6aeaf91f…`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=0`, `-Cycle -WakeEnter -IdleAfterDoneSec 20`; workdir `pda_matrix_UE4SS_a1_s3_d0_20261224-185428` | целевой сценарий PDAR-022: default `Diagnostics=0`, цикл + удержание 20 с после `PDA_SHADOW_DONE` (idle-скан остановлен) | **PASS (cycle_done_idle; не публичный релиз)** | `Phase=cycle_done_idle`, elapsed=107,6 с (84,1 от ready), keys_rounds=4, process_alive_at_end=true; `PDAReady.log` 39 строк: `SHADOW_CONFIG auto=true seconds=3 diagnostics=false`, `PDA_READY`→3 reflection→`PDA_CONTEXT_STABLE`→`AUTO_QUEUED`→`PDA_PREWARM_OK 382198:129164`→`SHADOW_BEGIN_3000MS`/`SHADOW_MODE_BACKGROUND`/`PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`; затем 20 с idle после DONE: процесс жив, `PDA_CONTEXT_LOST`=0, 0 ошибок/конфликтов/timeout, `PDA_DIAG`=0 (D0), `PDA_PERF`=0 (D0), 0 Lua/AOB/ACCESS/Crash; metrics 17 сэмплов, WS max 21 763 МБ, private max 15 136 МБ; сохранения/S2AE/mods/UE4SS.log/test3 восстановлены (`PreExistingRestored=true`, `RuntimeClean=true`, `GameAlive=false`) | GAME-PASS D0-цикла и 20-с idle после DONE без `PDA_CONTEXT_LOST`/ошибок; изолированный замер CPU worker / `scan=0` в D0 логе не предусмотрен (остановка скана подтверждается кодом/хост-тестом и отсутствием ошибок/контекстных потерь); ASI/Steam и D04-ревизия — NOT RUN; PDAR-022 не CLOSED |
| G-202r | GOG 2.1.0, ASI | штатный Ultimate ASI Loader x64 (`dsound.dll`), hidden desktop, TurnQueue v2 (`OpenCode-PDA`), профиль владельца ~100 модов | Alpha 2 dev `cc53fc7` (ASI stage `56a8c364…`, core `6aeaf91f…`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-Cycle -WakeEnter`; workdir `pda_matrix_ASI_a1_s3_d1_20261224-190449` | базовый цикл prewarm+shadow ASI-редакции Alpha 2 на ~100-модовом профиле | **PASS (`cycle_done`; ASI edition)** | `Phase=cycle_done`, elapsed=104,4 с (80,4 от ready), keys_rounds=5, process_alive_at_end=true; `PDAReady.log` 62 строки: `PDA_ADAPTER=ASI`, `PDA_CONFIG_FILE=PDAShadowConfig.txt`, `PDA_READY`→3 reflection→`PDA_DIAG_OPENVIEWS count=1 cap=2 t_s=97`→`PDA_CONTEXT_STABLE` (`since_ready_ms=74734`)→`AUTO_QUEUED`→`PDA_PREWARM_OK 384215:131167` (`PDA_PERF prewarm ms=235 since_ready_ms=75047`)→`SHADOW_BEGIN_3000MS`/`SHADOW_MODE_BACKGROUND` (`since_ready_ms=75109`)→`PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed` (`PDA_PERF shadow_end ms=3000 since_ready_ms=78109`)→`PDA_SHADOW_DONE`; tick reject=0, conflict=0, timeout=0, `PDA_DIAG` 16; metrics 20 (WS max 20 872 МБ, private max 14 928 МБ); 0 Lua/AOB/ACCESS/Crash (UE4SS-мост пуст, ASI-редакция); сохранения/S2AE/mods/UE4SS.log и развёрнутый test3 восстановлены (`PreExistingRestored=true`, `RuntimeClean=true`, `CleanupErrors=[]`, `GameAlive=false`) | GAME-PASS базового hidden-цикла ASI Alpha 2; ASI-специфичные PDAR-022/023 целевые сценарии, Steam и D04-принятие — не закрыты/не заменены |
| G-202s | GOG 2.1.0, UE4SS | UE4SS v3.0.1 Beta #0, hidden desktop, TurnQueue v2 (`OpenCode-PDA`), профиль владельца ~100 модов | Alpha 2 dev `cc53fc7`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-Cycle -WakeEnter -OpenPdaOnPrewarm` (P после `PDA_PREWARM_OK`, polling 30 мс); workdir `pda_matrix_UE4SS_a1_s3_d1_20261224-191901` | попытка целевого сценария `PDA_SHADOW_SKIP real_open` в prewindow | **INVALID / harness timing miss (не продукт)** | `SENT_P_PDA_PREWINDOW elapsed=87.2s`; игра обработала P уже после `SHADOW_BEGIN_3000MS`/`PDA_SHADOW_ACTIVE`; harness остановился по `prewindow_missed` до завершения окна; `PDA_SHADOW_SKIP real_open`/`AUTO_SKIP` в логе отсутствуют, conflict=0, `prewarm_ok=1`, `shadow_begin_3000=1`, `shadow_active=0` (процесс завершён harness при cleanup), 0 ошибок Lua/AOB/ACCESS/Crash; окружение/test3 восстановлены (`PreExistingRestored=true`, `GameAlive=false`). Ветка `PDA_SHADOW_SKIP real_open` в prewindow остаётся не упражнённой игрой (host/CI покрытие); окно ~180–250 мс слишком узко для hidden PostMessage+чтения лога; нужен видимый/ручной сценарий | Не считать product FAIL; сценарий остаётся условием D04/до stable |
| G-203 | Steam 2.1.5 | актуальный UE4SS + фикс | полная матрица ASI/UE4SS | — | PARTIAL/NOT RUN (owner waiver: 15-min Steam visible G-202k accepted by owner; full matrix/perf not measured) | Видимые циклы Steam UE4SS (G-202e) и ASI (G-202h) PASS; Steam ASI hidden/101-модовый профиль/полная матрица конфигов на Steam и Steam-2ч soak — NOT RUN/BLOCKED; GOG-финальный soak `2bf5cd2` — PASS (G-106o) |
| G-204v | GOG 2.1.0, UE4SS, visible desktop, TurnQueue v2 (`OpenCode-PDA`) | UE4SS 3.0.1 Beta #0, профиль владельца ~100 модов, приватный DeskDive | baseline **1.1** (`ab5956d8…`), видимый запуск `-windowed -ResX=1280 -ResY=720`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=0`; workdir `pda_baseline11_UE4SS_a1_s3_d0_20261225-015720` | видимый прогон + автоматический ввод через приватный DeskDive (wake, затем P) | **INVALID / BLOCKED (DeskDive host conflict/paused; не продукт)** | Игра запущена видимо (pid 34180), `START 1.1` 01:57:58, prewarm 01:59:14.958, `SHADOW_AUTO_QUEUED`/`SHADOW_REQUEST_START` 01:59:15.850, native `SHADOW_REQUEST_ACCEPTED`→`SHADOW_DEFER_HUD_NOT_READY` (HUD ещё не готов, т.к. ввод не сработал); 0 ошибок Lua/AOB/ACCESS/Crash. Приватный DeskDive (pid 26300) получил `Host unavailable: Clean capture unavailable while another DeskDive window or capture is active` и затем `Action rejected: session is currently paused`; обход/смена paused-сессии не выполнялись. Через 180 с harness `visible_input_error`, окружение/сейвы восстановлены (`GOGSavesRestored=true`, `PreExistingRestored=true`, runtime Alpha 2 test1 на месте), приватный DeskDive остановлен; 0 product-конфликтов. Внешний блокер: активные DeskDive UI/MCP (PID 33916/37024) и paused-сессия; для видимого A/B нужен свободный DeskDive/видимый запуск владельцем |
| G-204a2 | GOG 2.1.0, UE4SS, hidden desktop, TurnQueue v2 (`OpenCode-PDA`) | UE4SS 3.0.1 Beta #0, профиль владельца ~100 модов | baseline **1.1** (`ab5956d8…`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=0`, `-Cycle -WakeEnter`, MaxWait 360; workdir `pda_baseline11_UE4SS_a1_s3_d0_20261224-221940` | baseline 1.1: prewarm + ожидание HUD/shadow | **PARTIAL (prewarm достигнут; shadow не начался — hidden HUD not ready; harness timeout)** | `START 1.1` 22:19:?? (READY_AT elapsed 25,1 с), new world 22:20:52, `PLAYER_CONTEXT` 22:21:05.060, `AUTO_QUEUED stable=12` 22:21:17.252, `PREWARM_CALL_REQUEST_END` 22:21:19.194 (**27,0 с после new world; 14,1 с после PLAYER_CONTEXT**), FMTX/FJ `own PDA tab added` 22:21:19.18–.19; `SHADOW_REQUEST_START` 22:21:20.037; native `SHADOW_REQUEST_ACCEPTED`→`SHADOW_DEFER_HUD_NOT_READY` (`open_num=0`) и `SHADOW_NATIVE_STATE waiting`; за 80 с окно не началось, Lua `SHADOW_WATCHDOG_FAST_POLL_STALLED/RESUMED`, `SHADOW_BACKUP_REQUEUE_ORPHAN total=500`, `SNAPSHOT_REQUEUE_ORPHAN`; harness break `baseline_shadow_timeout` на 175,6 с (не product FAIL; hidden HUD/OpenViews не готов). 0 конфликтов/crash/ACCESS; 1× `[Lua::Registry::get_function_ref] Ref was not function` (22:21:31, контекст не локализован; не падение); GOG saves восстановлены (`GOGSavesRestored=true`, `PreExistingRestored=true`, runtime Alpha 2 восстановлен). Вывод: baseline 1.1 в hidden **не быстрее** Alpha 2 по prewarm (27,0 с против ~22–24 с); гипотеза (1) не подтверждена; для проверки субъективной стабильности нужен видимый A/B (или уточнение условий у владельца); 1.1 также не прогревает вкладки без окна shadow (FMTX/FJ добавили только вкладки при prewarm). |
| G-204a | GOG 2.1.0, UE4SS, hidden desktop, TurnQueue v2 (`OpenCode-PDA`) | UE4SS 3.0.1 Beta #0, профиль владельца ~100 модов | baseline **1.1** (`ab5956d8…`, Lua `main.lua` + `PDAWarm.dll`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=0`, `-Cycle -WakeEnter`; workdir `pda_baseline11_UE4SS_a1_s3_d0_20261224-221458` | baseline 1.1: загрузка/сохранение, prewarm, попытка shadow | **PARTIAL (prewarm достигнут; shadow не завершён — harness остановился до готовности HUD)** | `baseline11_start=true`, `FAST_PREPARE_BEGIN epoch=3` 22:16:26.509 (new world 22:16:26), `PLAYER_CONTEXT` 22:16:38.418, `AUTO_QUEUED stable=12` 22:16:49.909, `ASSET_CLASS_CONFIRMED` 22:16:51.588, `PREWARM_CALL_REQUEST_END` 22:16:51.667, FMTX/FJ `own PDA tab added` 22:16:51.654–.662; `SHADOW_AUTO_QUEUED`/`SHADOW_REQUEST_START` 22:16:52.473; native `PDA-Shadow-1.1-RC1.log`: `SHADOW_REQUEST_ACCEPTED` → `SHADOW_DEFER_HUD_NOT_READY` (open_num=0), `SHADOW_NATIVE_STATE waiting`; harness остановлен через ~10 с после request до готовности HUD/окна (не product FAIL; окно 360 с было доступно, harness break преждевременный). 0 ошибок Lua/AOB/ACCESS/Crash; GOG saves восстановлены (`GOGSavesRestored=true`, `PreExistingRestored=true`, runtime восстановлен); `PDA-Shadow-1.1-RC1.log` обновлён (снимок в `evidence`, сырой лог локально, не публиковать). Тайминг new world→prewarm 25,1 с — сопоставим с Alpha 2 (~22–24 с), гипотеза о радикально более быстром prewarm 1.1 в hidden не подтверждена; нужен полный цикл 1.1 и видимый A/B. G-204a2 — повтор с ожиданием HUD/shadow (запланирован/в очереди) |

| G-205a | GOG 2.1.0, UE4SS | UE4SS 3.0.1 Beta #0, hidden desktop, TurnQueue v2 (`OpenCode-PDA`), профиль владельца ~100 модов | dev Alpha 3 `643ab12` (CI stage artifact ZIP `ebcda2c1…`, core `57eb3501…`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-Cycle -WakeEnter`, `-MaxWaitSec 360`; workdir `pda_matrix_UE4SS_a1_s3_d1_20261225-021749` | первая попытка hidden smoke нового runtime Alpha 3 | **PARTIAL/BLOCKED (hidden HUD not ready; не product FAIL)** | `PDA Native Core 1.2 Alpha 3`, discovery/reflection OK, `PDA_CONTEXT_STABLE since_ready_ms=71781`, `AUTO_QUEUED`, `PDA_PREWARM_OK 364246:107454` (`prewarm ms=485`); `PDA_SHADOW_DEFER hud_not_ready count=0 cap=0` → `PDA_SHADOW_TIMEOUT`; `OpenViews` оставался пуст (hidden HUD не поднялся), shadow не начался; 0 конфликтов/ошибок Lua/AOB/ACCESS/Crash; harness `timeout`, 223,0 с; окружение/сейвы восстановлены (`GOGSavesRestored=true`, `PreExistingRestored=true`, Alpha2 test1 восстановлен). Не FAIL продукта; известное ограничение hidden harness/окружения (аналогично baseline 1.1 G-204a/a2) |
| G-205b | GOG 2.1.0, UE4SS | UE4SS 3.0.1 Beta #0, hidden desktop, TurnQueue v2 (`OpenCode-PDA`), профиль владельца ~100 модов | dev Alpha 3 `643ab12` (CI stage artifact ZIP `ebcda2c1…`, core `57eb3501…`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-Cycle -WakeEnter`, `-MaxWaitSec 360`; workdir `pda_matrix_UE4SS_a1_s3_d1_20261225-022203` | повторный hidden smoke Alpha 3: полный цикл prewarm+shadow | **PASS (GAME-PASS базового hidden-цикла Alpha 3)** | `Phase=cycle_done`, elapsed=208,6 с (168,7 с от ready), keys=11; `PDAReady.log` 77 строк: `PDA Native Core 1.2 Alpha 3`, `PDA_ADAPTER=UE4SS`, `PDA_DISCOVERY_OK`, 3 `PDA_REFLECT_FUNCTION`, `PDA_CONTEXT_STABLE since_ready_ms=64469`, `AUTO_QUEUED stable=4`, `PDA_PREWARM_OK 363348:107563` (`prewarm ms=390`, `since_ready_ms=64984`), `PDA_SHADOW_DEFER hud_not_ready` (fg=0), `SHADOW_BEGIN_3000MS` (`shadow_start since_ready_ms=163188`), `SHADOW_MODE_BACKGROUND`, `SHADOW_OPEN_MEMBER`, `PDA_SHADOW_ACTIVE`, `SHADOW_RESTORED reason=closed` (`shadow_end ms=3734`, `since_ready_ms=166922`), `PDA_SHADOW_DONE`; tick reject=0, conflict=0, timeout=0, `PDA_DIAG` 33, `PDA_DIAG_OPENVIEWS` 1; 0 ошибок Lua/AOB/ACCESS/Crash; FMTX cells 196 built + FJStart page built during shadow, затем `PDA closed - display kept`; 40 CSV (WS max 21 195,2 МБ, private max 15 577,1 МБ; hidden, не производительность); GOG saves восстановлены (`GOGSavesRestored=true`, `PreExistingRestored=true`, runtime Alpha2 test1 восстановлен) | GAME-PASS только базового hidden-цикла на `643ab12`; целевые сценарии (respawn/смена контроллера, D0+смена мира, `PDA_SHADOW_SKIP real_open` prewindow, Steam/ASI), soak/производительность и видимый A/B PDAR-030 — NOT RUN; PDAR-027/028/029/031/032/033 не CLOSED; публикация Alpha3 не выполнялась |

| G-206a | GOG 2.1.0, ASI | штатный Ultimate ASI Loader x64 (`dsound.dll`), hidden desktop, TurnQueue v2 (`OpenCode-PDA`), профиль владельца ~100 модов | dev Alpha 3 `643ab12` (CI stage artifact ZIP `ca6ad6ea…`, core `57eb3501…`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-Cycle -WakeEnter`, `-MaxWaitSec 360`; workdir `pda_matrix_ASI_a1_s3_d1_20261225-120609` | базовый hidden smoke Alpha 3 ASI: prewarm+shadow цикл | **PASS (GAME-PASS базового hidden-цикла Alpha 3 ASI)** | `Phase=cycle_done`, elapsed=109,6 с (26,6 до ready; 83,1 от ready), keys=5; `PDAReady.log` 64 строки: `PDA Native Core 1.2 Alpha 3`, `PDA_ADAPTER=ASI`, `PDA_CONFIG_FILE=PDAShadowConfig.txt`, `PDA_DISCOVERY_OK`, 3 `PDA_REFLECT_FUNCTION`, `PDA_DIAG_OPENVIEWS count=1 cap=2 t_s=97`, `PDA_CONTEXT_STABLE since_ready_ms=77594`, `AUTO_QUEUED stable=4`, `PDA_PREWARM_OK 385839:132645` (`prewarm ms=172`), `SHADOW_BEGIN_3000MS` (`shadow_start since_ready_ms=77938`), `SHADOW_MODE_BACKGROUND`, `PDA_SHADOW_ACTIVE`, 1 транзиентный `PDA_TICK_SLOT_REJECT` пережит, `SHADOW_RESTORED reason=closed` (`shadow_end ms=3047`) → `PDA_SHADOW_DONE`; conflict/timeout=0, `PDA_DIAG` 17; metrics 21 (WS max 20 081,1 МБ, private max 15 425,1 МБ; hidden, не производительность); 0 ошибок Lua/AOB/ACCESS/Crash; GOG saves/runtime восстановлены (`GOGSavesRestored=true`, `PreExistingRestored=true`, runtime Alpha2 test1 восстановлен) | Базовый hidden-цикл ASI Alpha 3 PASS; ASI-специфичные PDAR-022/023 целевые сценарии, Steam и остальные условия — NOT RUN; PDAR-027/028/029/032 не CLOSED; Alpha3 не публиковался |

| G-206b | GOG 2.1.0, UE4SS | UE4SS 3.0.1 Beta #0, hidden desktop, TurnQueue v2 (`OpenCode-PDA`), профиль владельца ~100 модов | dev Alpha 3 `643ab12` (CI stage artifact ZIP `ebcda2c1…`, core `57eb3501…`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=0`, `-Cycle -WakeEnter -IdleAfterDoneSec 20`; workdir `pda_matrix_UE4SS_a1_s3_d0_20261225-120816` | Alpha 3 UE4SS D0: полный цикл + 20 с idle после `PDA_SHADOW_DONE` | **PASS (GAME-PASS D0-цикла и 20-с idle Alpha 3)** | `Phase=cycle_done_idle`, elapsed=113,5 с (ready 26 с; fromReady 87,5 с; keys=4; idle 20 с после DONE); `PDAReady.log` 40 строк: `PDA Native Core 1.2 Alpha 3`, `PDA_ADAPTER=UE4SS`, `SHADOW_CONFIG auto=true seconds=3 diagnostics=false`, `PDA_DISCOVERY_OK`, 3 `PDA_REFLECT_FUNCTION`, `PDA_CONTEXT_STABLE manager=37744:1615`, `AUTO_QUEUED stable=4`, `PDA_PREWARM_OK 385899:132755`, `SHADOW_BEGIN_3000MS`/`SHADOW_MODE_BACKGROUND`/`SHADOW_OPEN_MEMBER`/`PDA_SHADOW_ACTIVE`, 1 транзиентный `PDA_TICK_SLOT_REJECT` пережит, `SHADOW_RESTORED reason=closed`, `PDA_SHADOW_DONE`; затем 20 с idle: процесс жив, `PDA_CONTEXT_LOST`=0, `PDA_DIAG`=0 (D0), `PDA_PERF`=0 (D0); conflict/timeout=0; 0 ошибок Lua/AOB/ACCESS/Crash; 18 CSV (WS max 21 014,3 МБ, private max 14 886,8 МБ; hidden, не производительность); runtime Alpha2 test1/сейвы восстановлены (`GOGSavesRestored=true`, `PreExistingRestored=true`) | GAME-PASS D0-цикла/20 с idle Alpha 3; D0+смена мира/`PDA_CONTEXT_LOST` не проверялись; PDAR-027/028/029/032 не CLOSED; Alpha3 не публиковался |

| G-206c | GOG 2.1.0, UE4SS | UE4SS 3.0.1 Beta #0, hidden desktop, TurnQueue v2 (`OpenCode-PDA`), ~100 модов | Alpha 3 `643ab12` (stage `ebcda2c1…`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-OpenPdaOnPrewarm` (повторный P каждые 2 с с `AUTO_QUEUED`); workdir `pda_matrix_UE4SS_a1_s3_d1_20261225-121330` | попытка целевого `PDA_SHADOW_SKIP real_open` (PDAR-023) | **INVALID / harness timing miss (не продукт)** | `AUTO_QUEUED`/prewarm 63 156 мс → `SHADOW_BEGIN_3000MS` 63 219 мс (окно ~63 мс); P отправлен после `AUTO_QUEUED`, но обработан после `SHADOW_BEGIN`; `prewindow_missed` 87,9 с; `PDA_SHADOW_SKIP real_open`/`AUTO_SKIP` отсутствуют; conflict=0, 0 ошибок Lua/AOB/ACCESS/Crash; runtime/сейвы восстановлены (`GOGSavesRestored=true`, `PreExistingRestored=true`) | Ветка prewindow в hidden не упражнена из-за узкого окна; нужен видимый/ручной сценарий/waiver |
| G-206d | GOG 2.1.0, UE4SS | UE4SS 3.0.1 Beta #0, hidden desktop, TurnQueue v2 (`OpenCode-PDA`), ~100 модов | Alpha 3 `643ab12`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-OpenPdaOnPrewarm`; workdir `pda_matrix_UE4SS_a1_s3_d1_20261225-121528` | повторная попытка `PDA_SHADOW_SKIP real_open` | **INVALID / harness timing miss (не продукт)** | READY 24 с; `SENT_P_PDA_PREWINDOW` 89,5 с; `prewindow_missed` 90,9 с (`fromReady` 66,9 с); HUD готов к prewarm — окно снова слишком узкое; `PDA_SHADOW_SKIP` отсутствует, conflict/timeout=0, 0 ошибок; runtime/сейвы восстановлены (`GOGSavesRestored=true`, `PreExistingRestored=true`) | Повторные hidden-попытки не считать PASS/FAIL; ветка остаётся host/CI-покрытой; требуется видимый/ручной сценарий или waiver |

| G-207a | GOG 2.1.0, UE4SS, visible | UE4SS 3.0.1 Beta #0, ~100 модов, приватный DeskDive | baseline **1.1** (`ab5956d8…`), видимый запуск, без wake-ввода (игра оставалась на стартовом экране); workdir `pda_vis_baseline11_UE4SS_20261225-135532` | видимый запуск baseline 1.1 (первая попытка, harness без wake) | **FAIL/CRASH (baseline 1.1; не Alpha 3; ограничение harness — не входил в мир)** | `START 1.1 RC1`, `AUTO_QUEUED`, prewarm request, `SHADOW_REQUEST_START` → native `SHADOW_DEFER_HUD_NOT_READY`; на 161,2 с процесс завершился; crash-отчёт: `EXCEPTION_ACCESS_VIOLATION` (чтение по низкому адресу), callstack GameThread в модуле `UE4SS` (без адресов), `CrashContext/Stalker2.log` без Lua/AOB ошибок; runtime/сейвы восстановлены (`PreExistingRestored=true`, `GOGSavesRestored=true`, `RuntimeClean=true`), 0 crash-ошибок Alpha3 | Наблюдение для PDAR-001/PDAR-030 (1.1 на многомодовом профиле); не Product FAIL Alpha 3; повтор с wake — G-207b |
| G-207b | GOG 2.1.0, UE4SS, visible | UE4SS 3.0.1 Beta #0, ~100 модов, приватный DeskDive/held-key/скриншоты | baseline **1.1** (`ab5956d8…`), видимый `-windowed -ResX=1280 -ResY=720`, wake Space, P open/close; workdir `pda_vis_baseline11b_UE4SS_20261225-150946` | видимый цикл baseline 1.1 + открытие/закрытие КПК (A/B) | **PASS (GAME-PASS видимого цикла и КПК 1.1)** | READY 72,16 с; prewarm request end 50,64 с от ready; native `SHADOW_REQUEST_ACCEPTED`→`SHADOW_DEFER_HUD_NOT_READY`→ (wake Space) `SHADOW_BEGIN_3000MS`/`SHADOW_MODE_FOREGROUND`/`SHADOW_OPEN_MEMBER`→`SHADOW_CLOSED_RESTORED` (57,69 с от ready; 3,0 с); P open/close скриншоты КПК/HUD; FMTX/FJ `display reused - no rebuild`; 26 CSV (WS max 21 690,8 МБ, private max 15 034,8 МБ); 0 Lua/AOB/ACCESS/Crash; runtime/сейвы восстановлены | Single-cycle A/B; длительный видимый тест/вердикт владельца по PDAR-030 остаётся |
| G-207c | GOG 2.1.0, UE4SS, visible | UE4SS 3.0.1 Beta #0, ~100 модов, приватный DeskDive/held-key/скриншоты | Alpha 3 `643ab12` (`PDA-Ready-1.2-Alpha3-UE4SS-test1.zip` `d731355c…`), видимый, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`; workdir `pda_vis_alpha3_UE4SS_20261225-141636` | видимый цикл Alpha 3 UE4SS + открытие/закрытие КПК (A/B) | **PASS (GAME-PASS видимого цикла и КПК Alpha 3 UE4SS)** | READY 29,23 с; `PDA_CONTEXT_STABLE` 58,77 с от ready; `AUTO_QUEUED` 88,008; prewarm `ms=156` 88,270; `SHADOW_BEGIN_3000MS` 88,409 (окно 139 мс); `PDA_SHADOW_ACTIVE` 88,549; `SHADOW_RESTORED reason=closed` ms=3110 91,605; `PDA_SHADOW_DONE`; 0 defer/tick reject/conflict/timeout/ошибок; P open/close скриншоты: КПК с вкладками (Фракции/Chronicle) и HUD; FMTX/FJ `PDA open: 8 tabs, 8 pages…`, `display reused - no rebuild`, `PDA closed`; 19 CSV (WS max 21 534,5 МБ, private max 15 138,5 МБ); runtime/сейвы восстановлены | Single-cycle A/B; PDAR-030 остаётся OPEN до длительного видимого теста/решения владельца |
| G-207d | GOG 2.1.0, UE4SS, visible | UE4SS 3.0.1 Beta #0, ~100 модов, приватный DeskDive/held-key/скриншоты | Alpha 2 test1 `cc53fc7` (`PDA-Ready-1.2-Alpha2-UE4SS-test1.zip` `616f75ba…`), видимый, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`; workdir `pda_vis_alpha2_UE4SS_20261225-151634` | видимый цикл Alpha 2 test1 UE4SS + открытие/закрытие КПК (A/B) | **PASS (GAME-PASS видимого цикла и КПК Alpha 2; с транзиентными tick reject)** | READY 36,40 с; context stable 58,28 с от ready; prewarm `ms=125` 58,65 с; `SHADOW_BEGIN_3000MS` 58,78 с; `PDA_SHADOW_ACTIVE`; 14× `PDA_TICK_SLOT_REJECT` (транзиентные, пережиты); `SHADOW_RESTORED reason=closed` ms=4359 63,15 с; `PDA_SHADOW_DONE`; P open/close скриншоты КПК/HUD; FMTX/FJ `PDA open: 8 tabs…`, `display reused - no rebuild`; 20 CSV (WS max 21 777,0 МБ, private max 14 781,8 МБ); 0 conflict/timeout/ошибок Lua/AOB/ACCESS/Crash; runtime/сейвы восстановлены | PDAR-030 A/B: Alpha3 без tick reject/короче shadow_end (3 110 vs 4 359 мс); закрытие PDAR-030 требует длительного видимого теста/решения владельца |
| G-207e | GOG 2.1.0, ASI, visible | Ultimate ASI Loader x64 (`dsound.dll`), ~100 модов, приватный DeskDive/held-key/скриншоты | Alpha 3 `643ab12` (`PDA-Ready-1.2-Alpha3-ASI-test1.zip` `335c80ed…`), видимый, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`; workdir `pda_vis_alpha3asi_ASI_20261225-152242` | видимый цикл Alpha 3 ASI + открытие/закрытие КПК | **PASS (GAME-PASS видимого цикла и КПК Alpha 3 ASI)** | `PDA_ADAPTER=ASI`, `PDA_CONFIG_FILE=PDAShadowConfig.txt`; READY 13,4 с; context stable 77,14 с от ready; prewarm `ms=156`; `SHADOW_BEGIN_3000MS` 77,59 с; 1 транзиентный `PDA_TICK_SLOT_REJECT`; `SHADOW_RESTORED reason=closed` ms=3000; `PDA_SHADOW_DONE`; P open/close скриншоты КПК/HUD; FMTX/FJ `display reused - no rebuild`; 20 CSV (WS max 22 059,3 МБ, private max 15 124,3 МБ); 0 conflict/timeout/ошибок Lua/AOB/ACCESS/Crash; runtime/сейвы восстановлены | ASI-специфичные prewindow skip не проверялись в этом прогоне; D0+смена мира ASI — G-209c |
| G-208a | GOG 2.1.0, UE4SS, visible | UE4SS 3.0.1, ~100 модов, приватный DeskDive | Alpha 3 `643ab12`, видимый, `Diagnostics=1`, `-Mode prewindow` (P на `AUTO_QUEUED` без удержания ввода); workdir `pda_vis_alpha3prewin_UE4SS_20261225-142453` | попытка целевого `PDA_SHADOW_SKIP real_open` в prewindow | **INVALID для целевой ветки (не product FAIL)** | P на `AUTO_QUEUED` 91,048; prewarm OK 91,502; `PDA_SHADOW_DEFER recent_or_invalid_input_stamp`; `SHADOW_BEGIN_3000MS` 91,751/`PDA_SHADOW_ACTIVE`; реальный КПК открылся уже в теневом окне (`FMTX PDA open` 14:26:26.727) → `SHADOW_RESTORED reason=foreground_input` ms=1250; `PDA_SHADOW_SKIP`=0; 0 ошибок/конфликтов/timeout; runtime/сейвы восстановлены | Штатная fail-safe реакция при позднем открытии; целевая ветка подтверждена G-208f |
| G-208b | GOG 2.1.0, UE4SS, visible | UE4SS 3.0.1, ~100 модов, приватный DeskDive | Alpha 3 `643ab12`, видимый, `Diagnostics=1`, `-Mode prewindow`; workdir `pda_vis_alpha3prewin2_UE4SS_20261225-142802` | попытка (ошибочный триггер harness) | **INVALID harness (P не отправлялся; не product FAIL)** | Триггер по `stable=2` не сработал (в логе было `stable=3`), P не отправлялся; контроллер `prewindow_timeout` 6 мин; prewarm/shadow PASS без ошибок, tick=0, conflict=0; runtime/сейвы восстановлены | Не считать product результатом; исправлен триггер (G-208f) |
| G-208c | GOG 2.1.0, UE4SS, visible | UE4SS 3.0.1, ~100 модов, приватный DeskDive | Alpha 3 `643ab12`, видимый, `Diagnostics=1`, P за 3,24 с до stable; workdir `pda_vis_alpha3prewin3_UE4SS_20261225-143445` | P до prewarm (ранний trigger) | **PASS ветки `AUTO_SKIP existing_pda` (не целевой prewindow skip)** | `PDA_CONTEXT_STABLE` 92,695; в OpenViews уже реальный КПК (`count=2`) → `AUTO_SKIP existing_pda controller=284828:82261`; prewarm_ok=0, shadow_*=0, conflict/timeout=0, 0 ошибок Lua/AOB/ACCESS/Crash; runtime/сейвы восстановлены (скриншоты КПК открыт) | Подтверждает `AUTO_SKIP existing_pda` на Alpha 3; не заменяет `PDA_SHADOW_SKIP real_open` (G-208f) |
| G-208d | GOG 2.1.0, UE4SS, visible | UE4SS 3.0.1, ~100 модов, приватный DeskDive | Alpha 3 `643ab12`, видимый, `Diagnostics=1`, P через 2,2 с после HUD-маркера; workdir `pda_vis_alpha3prewin4_UE4SS_20261225-143651` | повтор раннего P | **PASS ветки `AUTO_SKIP existing_pda` (не целевой)** | `PDA_CONTEXT_STABLE` 95,436 после P 93,101 (open завершился до stable) → `AUTO_SKIP existing_pda controller=284828:82261`; prewarm_ok=0, shadow=0, 0 конфликтов/timeout/ошибок; runtime/сейвы восстановлены | Подтверждение ветки AUTO_SKIP; целевая ветка — G-208f |
| G-208e | GOG 2.1.0, UE4SS, visible | UE4SS 3.0.1, ~100 модов, приватный DeskDive | Alpha 3 `643ab12`, видимый, `Diagnostics=1`; workdir `pda_vis_alpha3prewin5_UE4SS_20261225-143855` | попытка (HUD-маркер совпал с context stable) | **INVALID harness (P не отправлялся; не product FAIL)** | OpenViews count=1 залогирован одновременно с `PDA_CONTEXT_STABLE` (87,62 с), условие не сработало; prewarm 87,896, shadow 88,049→91,040 closed, done, 0 ошибок; `prewindow_timeout` 191,1 с, runtime/сейвы восстановлены | Не product FAIL; целевая ветка — G-208f |
| G-208f | GOG 2.1.0, UE4SS, visible | UE4SS 3.0.1, ~100 модов, приватный DeskDive/held-key | Alpha 3 `643ab12`, видимый, `Diagnostics=1`, P на `AUTO_QUEUED` + удержание свежего ввода (10 лёгких mouse-move ±2 px/130 мс, 3 с); workdir `pda_vis_alpha3prewin6_UE4SS_20261225-144316` | целевой `PDA_SHADOW_SKIP real_open` в prewindow (PDAR-023) | **PASS (GAME-PASS целевой ветки `PDA_SHADOW_SKIP real_open`)** | `PDA_CONTEXT_STABLE` 89,398; `AUTO_QUEUED` 89,444; P 89,450; 5× `PDA_SHADOW_DEFER recent_or_invalid_input_stamp`; реальный КПК открыт; **`PDA_SHADOW_SKIP real_open` 91,302**; `PDA_PREWARM_OK` 91,307; `SHADOW_BEGIN`/`PDA_SHADOW_ACTIVE`/`PDA_SHADOW_DONE`=0; conflict/timeout=0, tick reject=0, 0 ошибок Lua/AOB/ACCESS/Crash; скриншот `prewindow_result` = КПК с вкладками; FMTX/FJ реально открыли КПК (`PDA open: 8 tabs`), FMTX cells 196 built; runtime/сейвы восстановлены | Целевая ветка `real_open` PASS; смежная ветка `AUTO_SKIP existing_pda` — G-208c/d; закрытие PDAR-023 требует принятия владельцем/Issue #6 |
| G-209a | GOG 2.1.0, UE4SS, visible, D0 | UE4SS 3.0.1, ~100 модов, приватный DeskDive/held-key | Alpha 3 `643ab12`, видимый, `Diagnostics=0`, `-Mode worldchange`; workdir `pda_vis_alpha3d0wc_UE4SS_20261225-144908` | D0+смена мира/контроллера (первая попытка) | **INVALID harness (диалог подтверждения не подтверждён; не product FAIL)** | Первый цикл PASS (prewarm 88,112; shadow 88,240→91,542 closed; 0 ошибок); пауза→Загрузить→F → диалог «Несохранённый прогресс будет утерян. F Принять» не подтверждён; `PDA_CONTEXT_LOST`=0, второй цикл не начат; timeout 120 с; runtime/сейвы восстановлены | Исправлено (повторное F), повтор — G-209b |
| G-209b | GOG 2.1.0, UE4SS, visible, D0 | UE4SS 3.0.1, ~100 модов, приватный DeskDive/held-key | Alpha 3 `643ab12`, видимый, `Diagnostics=0`, `-Mode worldchange` (F+подтверждение, авто-Space на повторном стартовом экране); workdir `pda_vis_alpha3d0wc2_UE4SS_20261225-145344` | D0+смена мира/контроллера после цикла (PDAR-022 + PDAR-027 reload/контроллер) | **PASS (GAME-PASS D0+смена мира/контроллера, `PDA_CONTEXT_LOST`, новый цикл)** | Первый цикл: manager=37716:1609 controller=284828:82261, prewarm/target 386761:129823, shadow closed/done 90,235 с; пауза/Загрузить/F/F → **`PDA_CONTEXT_LOST` 108,901 с**; новый контекст manager=37716:1609 controller=191204:219591 pawn=163027:229373; `AUTO_QUEUED`; `PDA_PREWARM_OK 72571:276915`; `PDA_SHADOW_DEFER hud_not_ready` + 13 транзиентных tick reject; Space wake → `SHADOW_BEGIN_3000MS`/`PDA_SHADOW_ACTIVE`/`SHADOW_RESTORED reason=closed`/`PDA_SHADOW_DONE` (225,089 с); context_lost=1, prewarm_ok=2, shadow_done=2, conflict/timeout=0, 0 ошибок Lua/AOB/ACCESS/Crash, crash=0; 44 CSV (WS max 20 903 МБ, private max 16 604,5 МБ); runtime/сейвы восстановлены | D0+world/controller change PASS; death-respawn отдельно не выполнялся; PDAR-022/027 не CLOSED до принятия владельцем |
| G-209c | GOG 2.1.0, ASI, visible, D0 | Ultimate ASI Loader x64 (`dsound.dll`), ~100 модов, приватный DeskDive/held-key | Alpha 3 `643ab12` (`335c80ed…`), видимый, `Diagnostics=0`, `-Mode worldchange`; workdir `pda_vis_alpha3asiwc_ASI_20261225-152802` | ASI D0+смена мира/контроллера после цикла (PDAR-022/027) | **PASS (GAME-PASS ASI D0+смена мира/контроллера)** | `PDA_ADAPTER=ASI`; первый цикл manager=37716:1609 controller=284828:82261 → prewarm 390350:132693, shadow done 94,988 с; пауза/Загрузить/F/F → **`PDA_CONTEXT_LOST` 113,369 с**; новый контекст manager=37716:1609 controller=191433:219692; prewarm 70662:278027; defer hud_not_ready + recent input (после авто-Space) → `SHADOW_BEGIN_3000MS`/`PDA_SHADOW_ACTIVE`/`SHADOW_RESTORED reason=closed`/`PDA_SHADOW_DONE` 142,884 с; context_lost=1, prewarm_ok=2, shadow_done=2, tick reject=1, conflict/timeout=0, 0 ошибок Lua/AOB/ACCESS/Crash; 28 CSV (WS max 22 055,7 МБ, private max 16 183,6 МБ); runtime/сейвы восстановлены | ASI-целевой сценарий PASS; death-respawn отдельно не выполнялся |
| G-210a | Steam 2.1.5, ASI, visible | Steam 2.1.5, ASI (Ultimate ASI Loader `dsound.dll`), `-UserDir=<temp>` копия профиля (~100 модов), Win32 held-key wake, без приватного DeskDive (`-SkipDeskDive`) | Alpha 3 `643ab12` (`PDA-Ready-1.2-Alpha3-ASI-test1.zip` `335c80ed…`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`; workdir `pda_steam_visible2_ASI_a1_s3_d1_20261225-153118` | Steam 2.1.5 visible cycle Alpha 3 ASI | **PASS (GAME-PASS видимого цикла Steam 2.1.5 ASI Alpha 3)** | Steam `-applaunch 1643320 -UserDir=… -windowed -ResX=1280 -ResY=720`; зарегистрированы Steam-лончер 13280, wrapper `Stalker2.exe` 7964, child 37032; `PDA_ADAPTER=ASI`, `PDA_DISCOVERY_OK` (Steam 2.1.5 RVA TICK 0x6A7BCA, FNAME 0x204D520, PROCESS 0x212C7B8, GMALLOC 0x9FBE700, VIEWFN 0x2FC619A, FNAME_CTOR 0x204C670, GUOBJECTARRAY 0xA0C19C0), `PDA_CONTEXT_STABLE manager=37764:1616`, prewarm `ms=203`, `SHADOW_BEGIN_3000MS`/`PDA_SHADOW_ACTIVE`/`SHADOW_RESTORED reason=closed` ms=3063/`PDA_SHADOW_DONE`; 0 Lua/AOB/ACCESS/Crash; `EnvRestored=true`, `SavedOriginalUnchanged=true`, `RuntimeClean=true`, `CleanupErrors=[]` | Скриншоты не снимались (SkipDeskDive); Steam UE4SS Alpha3 — NOT RUN; закрытие/принятие владельцем остаётся |

### 3.3 Матрица 16 комбинаций конфигурации на точном SHA `2bf5cd2` (GOG hidden)

Статусы только для `2bf5cd2b0abbbd0d8ce8e51f9be71eb4ded95d1d`; каждая строка —
отдельный v2-слот с восстановлением GOG-окружения. `AutoShadow=0` — no-write
smoke (`PDA_AUTO_DISABLED`, без prewarm/shadow); `AutoShadow=1` — полный
теневой цикл `PDA_PREWARM_OK` → `SHADOW_BEGIN` → `PDA_SHADOW_ACTIVE` →
`SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`.

| Edition | AutoShadow | ShadowSeconds | Diagnostics | Статус на `2bf5cd2` | Доказательство |
|---|---:|---:|---:|---|---|
| ASI | 1 | 3 | 1 | **PASS** | G-106i, 164,0 с, GOG hidden, `other=false`, восстановлено |
| ASI | 0 | 3 | 0 | **PASS (no-write)** | G-106j, 37,7 с, `completed`, 0 ошибок, восстановлено |
| ASI | 0 | 3 | 1 | **PASS (no-write)** | G-106k, 38,8 с, `PDA_DIAG` 6, 0 ошибок, восстановлено |
| ASI | 0 | 5 | 0 | **PASS (no-write)** | G-106l, 45,7 с, 0 ошибок, восстановлено |
| ASI | 0 | 5 | 1 | **PASS (no-write)** | G-106m, 37,7 с, `PDA_DIAG` 6, 0 ошибок, восстановлено |
| ASI | 1 | 3 | 0 | **PASS** | `cycle_done`, 166,5 с, workdir `…212047`, окружение восстановлено |
| ASI | 1 | 5 | 0 | **PASS** | `cycle_done`, 115,1 с (от ready 103,3 с), workdir `…032621`, `Space` wake, окружение восстановлено |
| ASI | 1 | 5 | 1 | **PASS** | `cycle_done`, 160,1 с, `SHADOW_BEGIN_5000MS`, `PDA_SHADOW_DONE`, workdir `…212728` |
| UE4SS | 0 | 3 | 0 | **PASS (no-write)** | `completed`, 47,1 с, workdir `…211453` |
| UE4SS | 0 | 3 | 1 | **PASS (no-write)** | `completed`, 47,1 с, `PDA_DIAG` 6, workdir `…211549` |
| UE4SS | 0 | 5 | 0 | **PASS (no-write)** | `completed`, 47,2 с, workdir `…211859` |
| UE4SS | 0 | 5 | 1 | **PASS (no-write)** | `completed`, 46,1 с, `PDA_DIAG` 6, workdir `…211954` |
| UE4SS | 1 | 3 | 0 | **PASS** | `cycle_done`, 113,0 с (от ready 92,4 с), workdir `…032155`, `Space` wake, окружение восстановлено |
| UE4SS | 1 | 3 | 1 | **PASS** | G-106e, GOG hidden, 174,3 с, 3 строки моста, восстановлено |
| UE4SS | 1 | 5 | 0 | **PASS** | `cycle_done`, 119,2 с (от ready 97,4 с), workdir `…033040`, `Space` wake, восстановлено |
| UE4SS | 1 | 5 | 1 | **PASS** | `cycle_done`, 116,6 с (от ready 95,5 с), workdir `…033247`, `Space` wake, `PDA_DIAG` 19, восстановлено |

**Итого GOG hidden `2bf5cd2`: 16/16 PASS** (8 `AutoShadow=0` no-write
smoke + 8 `AutoShadow=1` полный цикл; все `other_stalker_seen=false`, 0 ошибок
Lua/AOB/`ACCESS_VIOLATION`, окружение восстановлено). Промежуточные неудачи
характера harness: `P`/`Esc` wake-клавиши иногда оставляли открытым реальный
КПК/`other_view` → корректный `PDA_SHADOW_DEFER` → `PDA_SHADOW_TIMEOUT`
(fail-closed, без записи; окружение восстановлено); после перехода на
`Space`-wake (`-WakeEnter`) все 4 оставшихся/повторных цикла прошли.
Неудачные попытки не являются PASS и сохранены в workdir/логах.
Отдельно Steam ASI visible остаётся PARTIAL/BLOCKED (G-202f/g; DeskDive
сессия была paused при физическом вводе владельца — обходить паузу нельзя).

> Важно: внешние результаты EXT-01…EXT-07 взяты из read-only отчёта
> ExpSystemRanks (ESR-076) и не являются `GAME-PASS` этого репозитория; они
> используются как исходные данные для PDAR-001 до собственного
> воспроизведения.

### 3.4 Матрица 16 комбинаций конфигурации Alpha 3 (`643ab12`, опубликованный test1 artifact, GOG hidden)

Точный runtime `643ab12` (`PDA-Ready-1.2-Alpha3-UE4SS-test1.zip` `d731355c…` /
`PDA-Ready-1.2-Alpha3-ASI-test1.zip` `335c80ed…`), GOG 2.1.0 hidden,
~100-модовый профиль, TurnQueue v2, `WakeEnter` (Space). Каждая строка —
отдельный слот с восстановлением runtime/сейвов/логов
(`GOGSavesRestored/SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/UeLogRestored/
RuntimeClean/PreExistingRestored=true`, `Leftovers=[]`, `CleanupErrors=[]`,
`GameAlive=false`, 0 crash-каталогов). `AutoShadow=0` — no-write smoke
(`Phase=completed`, `PDA_AUTO_DISABLED`, prewarm/shadow=0); `AutoShadow=1` —
полный цикл `PDA_PREWARM_OK` → `SHADOW_BEGIN_{3,5}000MS` → `PDA_SHADOW_ACTIVE`
→ `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`.

| ID / Edition | AutoShadow | ShadowSeconds | Diagnostics | Статус | Доказательство (workdir, ключевые поля) |
|---|---:|---:|---:|---|---|
| G-211a ASI | 1 | 3 | 1 | **PASS** | `pda_matrix_ASI_a1_s3_d1_20261225-154636`: `cycle_done` 90,2 с; prewarm=1; shadow 3 с closed/done=1; tick=1; diag=16; CSV 17; WS max 21 556,6 / private 14 898,3 МБ |
| G-211b ASI | 0 | 3 | 0 | **PASS (no-write)** | `pda_matrix_ASI_a0_s3_d0_20261225-155418`: `completed` 58,4 с; `auto_disabled=true`; prewarm/shadow=0; tick=0; CSV 11; WS 21 004,2 / private 10 271,9 МБ |
| G-211c ASI | 0 | 3 | 1 | **PASS (no-write)** | `pda_matrix_ASI_a0_s3_d1_20261225-155524`: `completed` 57,8 с; auto_disabled=true; diag=10; prewarm/shadow=0; CSV 11; WS 20 956,7 / private 10 245,6 МБ |
| G-211d ASI | 0 | 5 | 0 | **PASS (no-write)** | `pda_matrix_ASI_a0_s5_d0_20261225-155942`: `completed` 57,9 с; auto_disabled=true; prewarm/shadow=0; CSV 11; WS 21 474,8 / private 10 872,2 МБ |
| G-211e ASI | 0 | 5 | 1 | **PASS (no-write)** | `pda_matrix_ASI_a0_s5_d1_20261225-160047`: `completed` 57,6 с; auto_disabled=true; diag=10; prewarm/shadow=0; CSV 11; WS 21 354,0 / private 10 635,0 МБ |
| G-211f ASI | 1 | 3 | 0 | **PASS** | `pda_matrix_ASI_a1_s3_d0_20261225-154455`: `cycle_done` 92,4 с; prewarm=1; shadow 3 с closed/done=1; tick=0; diag=0; CSV 18; WS 22 063,2 / private 15 112,2 МБ |
| G-211g ASI | 1 | 5 | 0 | **PASS** | `pda_matrix_ASI_a1_s5_d0_20261225-154814`: `cycle_done` 93,9 с; prewarm=1; `SHADOW_BEGIN_5000MS` closed/done=1; tick=2; CSV 18; WS 22 138,4 / private 15 133,5 МБ |
| G-211h ASI | 1 | 5 | 1 | **PASS** | `pda_matrix_ASI_a1_s5_d1_20261225-154956`: `cycle_done` 100,6 с; prewarm=1; shadow 5 с closed/done=1; tick=1; diag=17; CSV 19; WS 21 934,4 / private 15 210,1 МБ |
| G-211i UE4SS | 0 | 3 | 0 | **PASS (no-write)** | `pda_matrix_UE4SS_a0_s3_d0_20261225-155145`: `completed` 69,0 с; auto_disabled=true; prewarm/shadow=0; CSV 13; WS 21 562,8 / private 10 865,6 МБ |
| G-211j UE4SS | 0 | 3 | 1 | **PASS (no-write)** | `pda_matrix_UE4SS_a0_s3_d1_20261225-155302`: `completed` 67,8 с; auto_disabled=true; diag=10; prewarm/shadow=0; CSV 13; WS 21 499,7 / private 10 784,8 МБ |
| G-211k UE4SS | 0 | 5 | 0 | **PASS (no-write)** | `pda_matrix_UE4SS_a0_s5_d0_20261225-155710`: `completed` 68,0 с; auto_disabled=true; prewarm/shadow=0; CSV 13; WS 21 601,6 / private 10 871,5 МБ |
| G-211l UE4SS | 0 | 5 | 1 | **PASS (no-write)** | `pda_matrix_UE4SS_a0_s5_d1_20261225-155826`: `completed` 68,0 с; auto_disabled=true; diag=10; prewarm/shadow=0; CSV 13; WS 21 580,2 / private 10 877,2 МБ |
| G-211m UE4SS | 1 | 3 | 0 | **PASS** | `pda_matrix_UE4SS_a1_s3_d0_20261225-154314`: `cycle_done` 92,7 с; prewarm=1; shadow 3 с closed/done=1; tick=1; diag=0; CSV 18; WS 21 679,4 / private 14 735,6 МБ |
| G-211n UE4SS | 1 | 3 | 1 | **PASS** | `pda_matrix_UE4SS_a1_s3_d1_20261225-153341`: `cycle_done` 89,5 с (fromReady 64,4); prewarm=1; shadow 3 с closed/done=1; tick=0; diag=13; CSV 17; WS 21 647,7 / private 15 112,9 МБ |
| G-211o UE4SS | 1 | 5 | 0 | **PASS** | `pda_matrix_UE4SS_a1_s5_d0_20261225-153946`: `cycle_done` 96,2 с; prewarm=1 (1 транзиентный `PDA_PREWARM_DEFER schedule_reject`); `SHADOW_BEGIN_5000MS` closed/done=1; tick=1; CSV 18; WS 21 480,4 / private 15 189,7 МБ |
| G-211p UE4SS | 1 | 5 | 1 | **PASS** | `pda_matrix_UE4SS_a1_s5_d1_20261225-154131`: `cycle_done` 95,7 с; prewarm=1; shadow 5 с closed/done=1; tick=0; diag=14; CSV 18; WS 21 252,9 / private 15 143,9 МБ |

**Итого Alpha 3 GOG hidden: 16/16 PASS** (8 no-write + 8 полный цикл;
`conflict=0`, `timeout=0`, `crash_dirs=0`, 0 Lua/AOB/reflection/ACCESS/Crash
во всех 16; runtime/сейвы восстановлены). Транзиентные `PDA_TICK_SLOT_REJECT`
(1–2 в части прогонов) и 1 `PDA_PREWARM_DEFER schedule_reject` пережиты,
циклы завершены; не FAIL. Предыдущие попытки `G-205a/b`, `G-206a/b` (CI stage
artifacts) сохранены. Отдельный Steam cycle G-210a PASS.

### 3.5 2ч+ soak Alpha 3 (`643ab12`, GOG hidden)

| ID | Окружение | Сборка/конфиг | Сценарий | Статус | Доказательство/результат |
|---|---|---|---|---|---|
| G-212a | GOG 2.1.0 hidden, UE4SS 3.0.1 Beta #0, ~100 модов, TurnQueue v2 | Alpha 3 test1 UE4SS `d731355c…` (`643ab12`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `WakeEnter`; workdir `pda_matrix_UE4SS_a1_s3_d1_20261225-160222` | 2ч+ soak: `DurationSec=7230` после `PDA_READY` (hidden) | **PASS (GAME-PASS 2ч+ soak; 1 цикл, 0 ошибок)** | `READY` 30,1 с; `Phase=completed`, `elapsed=7260,6 с` (2:01:00,6), `from_ready=7230,5 с`, процесс жив, `other_stalker_seen=false`; `PDA_READY`/`PDA_DISCOVERY_OK`/3 reflection/`PDA_CONTEXT_STABLE`/`AUTO_QUEUED`/`PDA_PREWARM_OK`/`SHADOW_BEGIN_3000MS`/`SHADOW_MODE_BACKGROUND`/`PDA_SHADOW_ACTIVE`/`SHADOW_RESTORED reason=closed`/`PDA_SHADOW_DONE`=1; `PDA_CONTEXT_LOST=0`, tick reject=0, timeout=0, conflict=0, prewarm_reject=0; `PDA_DIAG state=` 1438, `PDAReady.log` 1484 строки/133 823 Б; `UE4SS_new.log` 1689 строк/134 776 Б, 0 Lua/AOB/reflection/ACCESS/Crash; CSV 1363 сэмпла: steady-state (ready>=180 с, n=1323) private 13 406,6→13 810,4 МБ (min 13 345,2/max 14 078,3, mean 13 598,0; 30-мин mean 13 402,5→13 513,8→13 601,3→13 850,2→13 818,6 — плато), WS 18 953,4→12 040,2 МБ (min 11 599,8/max 18 980,5; пик всего 20 979,2), threads 190→193, handles 9142→9071; CPU delta 26 388,3 с/7260 с (весь процесс); окружение восстановлено (`GOGSavesRestored=true`, `PreExistingRestored=true`, `RuntimeClean=true`, `GameAlive=false`, `CleanupErrors=[]`), GOG runtime восстановлен на Alpha 2 test1 (`PDANativeCore.dll` `6aeaf91f…`). Ограничения: hidden, D1 (не отдельный D0-тест idle-скана), FPS не измерялся; отдельный death-respawn PDAR-027 не выполнялся |

## 4. Журнал обновлений матрицы

- 2026-12-25 (итерация 28, soak Alpha 3): **G-212a PASS** — 2ч+ soak
  (`pda_matrix_UE4SS_a1_s3_d1_20261225-160222`, GOG hidden ~100 модов,
  `643ab12` test1 UE4SS, A1 S3 D1): `Phase=completed`, 7260,6 с (2:01:00,6),
  from_ready 7230,5 с, `PDA_SHADOW_DONE`/closed=1, tick reject=0,
  `PDA_CONTEXT_LOST`=0, conflict/timeout=0, 1438 `PDA_DIAG`, 0 ошибок
  Lua/AOB/ACCESS/Crash, CSV 1363 (steady private 13 406,6→13 810,4 МБ,
  max 14 078,3; WS 18 953,4→12 040,2 МБ; handles 9142→9071; плато без
  утечки), окружение/сейвы восстановлены. Ограничения: hidden, D1, без FPS.
  Баллы 81/100 без изменений.
- 2026-12-25 (итерация 28, матрица Alpha 3): **G-211a–p — 16/16 PASS**
  (GOG hidden, ~100 модов, опубликованный Alpha 3 test1 artifact `643ab12`):
  8/8 `AutoShadow=1` полный цикл (ASI/UE4SS × S3/S5 × D0/D1; все
  `cycle_done`, prewarm=1, shadow 3/5 с closed/done, conflict/timeout=0,
  0 ошибок) и 8/8 `AutoShadow=0` no-write (`completed`, `PDA_AUTO_DISABLED`,
  prewarm/shadow=0, 0 ошибок); транзиентные tick reject 0–2 и 1
  `PDA_PREWARM_DEFER schedule_reject` пережиты; runtime/сейвы восстановлены.
  Баллы 81/100 без изменений.
- 2026-12-25 (итерация 28, видимые целевые Alpha 3): добавлены G-207a–e
  (видимый цикл/КПК baseline 1.1 с crash-наблюдением без wake и PASS с wake;
  Alpha 2 test1 visible PASS с 14 transient tick reject/4,36 с shadow_end;
  Alpha 3 test1 UE4SS visible PASS 0 tick reject/3,11 с; Alpha 3 ASI visible
  PASS 1 tick reject/3,00 с; FMTX/FJ `display reused - no rebuild`),
  G-208a–f (попытки и PASS целевой ветки `PDA_SHADOW_SKIP real_open` в
  prewindow на Alpha 3 UE4SS visible: `PDA_SHADOW_SKIP real_open` 1,
  `shadow_begin/active/done`=0; ранее `AUTO_SKIP existing_pda` G-208c/d),
  G-209a–c (D0+смена мира/контроллера после загрузки сохранения: UE4SS и
  ASI visible PASS; `PDA_CONTEXT_LOST`=1, prewarm=2, shadow_done=2, новый
  контроллер в том же manager; 13/1 транзиентных tick reject; 0 ошибок),
  G-210a (Steam 2.1.5 visible ASI PASS, динамические RVA, shadow 3063 мс,
  окружение восстановлено). PDAR-030: single-cycle A/B не показал регрессии
  Alpha 3; закрытие требует длительного видимого теста/решения владельца.
  Баллы 81/100 без изменений.
- 2026-12-25: **OFF-039** — опубликован тестовый prerelease Alpha 3 test1
  `v1.2-alpha3-test1-643ab12` (annotated tag → `0933721`, CI push 51761658761
  success; release id 497177399, prerelease=true, draft=false, test candidate
  not final release): ASI ZIP 33 388 Б `335c80ed…`, UE4SS ZIP 36 226 Б
  `d731355c…`, Source 567 839 Б `e4e59d9d…`, SHA256SUMS 399 Б `015a3f9b…`,
  notices 1 687 Б `eb552c81…`; все 5 публичных URL проверены без авторизации
  (HTTP 200/размер/SHA256), runtime-корень `Stalker2/`, пустой combo-маркер,
  core `57eb3501…`; локальные/D-копии 12 файлов + `.url`; старые релизы не
  изменялись; PDAR-статусы и баллы 81/100 без изменений.

- 2026-12-25: **G-206c/G-206d** — попытки целевого `PDA_SHADOW_SKIP real_open`
  на Alpha 3 (`643ab12`, hidden GOG ~100 модов, D1, P каждые 2 с с
  `AUTO_QUEUED`): обе **INVALID/harness timing miss**, не product FAIL
  (workdirs `…20261225-121330`, `…20261225-121528`). В G-206c prewarm
  63 156 мс → `SHADOW_BEGIN_3000MS` 63 219 мс (окно ~63 мс), P обработан после
  shadow begin; в G-206d `SENT_P_PDA_PREWINDOW` 89,5 с → `prewindow_missed`
  90,9 с. `PDA_SHADOW_SKIP real_open`/`AUTO_SKIP` не появились; conflict/
  timeout=0, 0 ошибок Lua/AOB/ACCESS/Crash; runtime/сейвы восстановлены.
  Ветка остаётся host/CI-покрытой; нужен видимый/ручной сценарий/waiver.

- 2026-12-25: **G-206b** — Alpha 3 UE4SS D0 hidden smoke (`643ab12`,
  ~100 модов, `Diagnostics=0`, workdir
  `pda_matrix_UE4SS_a1_s3_d0_20261225-120816`) — **PASS `cycle_done_idle`**
  113,5 с (87,5 от ready; 20 с idle после `PDA_SHADOW_DONE`):
  `PDA Native Core 1.2 Alpha 3`, config D0, context stable/prewarm/shadow
  `closed`/done, 1 транзиентный tick reject, conflict/timeout=0, `PDA_DIAG`=0/
  `PDA_PERF`=0 (D0), `PDA_CONTEXT_LOST`=0 за idle, 0 ошибок Lua/AOB/ACCESS/
  Crash; runtime/сейвы восстановлены. Баллы 81/100 без изменений.

- 2026-12-25: **G-206a** — Alpha 3 ASI hidden smoke (`643ab12`, UE4SS
  profile ~100 модов, D1, workdir `pda_matrix_ASI_a1_s3_d1_20261225-120609`) —
  **PASS `cycle_done`** 109,6 с: `PDA Native Core 1.2 Alpha 3`,
  `PDA_ADAPTER=ASI`, context stable 77 594 мс, prewarm 172 мс,
  `SHADOW_BEGIN_3000MS`/`PDA_SHADOW_ACTIVE`/`SHADOW_RESTORED reason=closed`
  (`shadow_end ms=3047`)/`PDA_SHADOW_DONE`; 1 транзиентный tick reject,
  conflict/timeout=0, 0 ошибок Lua/AOB/ACCESS/Crash; runtime/сейвы
  восстановлены. PDAR-027/028/029/032 не CLOSED; баллы 81/100 без изменений.

- 2026-12-25: **G-205a/G-205b** — hidden smoke dev Alpha 3 (`643ab12`,
  UE4SS, GOG ~100 модов, D1): попытка 1 `…021749` — `PDA_PREWARM_OK`
  (`prewarm ms=485`) достигнут, но hidden HUD/`OpenViews` не поднялся
  (`PDA_SHADOW_DEFER hud_not_ready` → `PDA_SHADOW_TIMEOUT`), harness timeout
  223 с, 0 конфликтов/ошибок, окружение восстановлено (PARTIAL/BLOCKED, не
  product FAIL). Попытка 2 `…022203` — **PASS `cycle_done`**: `PDA Native
  Core 1.2 Alpha 3`, context stable 64 469 мс, prewarm 390 мс, shadow
  `since_ready_ms=163188`, `SHADOW_BEGIN_3000MS`/`PDA_SHADOW_ACTIVE`/
  `SHADOW_RESTORED reason=closed` (`shadow_end ms=3734`)/`PDA_SHADOW_DONE`,
  tick reject/conflict/timeout=0, 0 ошибок Lua/AOB/ACCESS/Crash; FMTX/FJ
  строили страницы в теневом окне; runtime/сейвы восстановлены. Статусы
  PDAR-027/028/029/031/032/033 не CLOSED; Alpha3 не публиковался; баллы
  81/100 без изменений.

- 2026-12-25: **OFF-037/OFF-038** — независимая D04-ревизия Alpha 3
  (`cc53fc7..643ab12`, Qwen4 Max): **PASS WITH CONDITIONS** (новых P0/P1/P2
  нет; PDAR-027/028/029 подтверждены); N-01/N-02 зарегистрированы как
  PDAR-031/032; исправления `64b5c01` (верификатор принимает опциональный
  пустой combo-маркер; CI package-job добавляет маркер до verify; PDAR-027
  дополнен N-02); локально verify PASS с пустым/без маркера и FAIL с непустым;
  CI push `51684649073` success, dispatch `51684704207` success
  (`stage-asi/ue4ss combo marker is empty`, `NATIVE BUILD VERIFY: PASS`).
  Addendum Qwen4 Max: N-01/N-02 **FIXED**, новая процессная P3 N-03
  (незакоммиченные статусы) → **PDAR-033**, исправлена коммитом/пушем
  `82a2027`; runtime-SHA остаётся `643ab12`; баллы 81/100 без изменений.
  Отчёты: `quality/results/2026-12-25-D04-ai-security-review-alpha3-643ab12.md`,
  `...-addendum.md`.

- 2026-12-25: **OFF-036** — dev `1.2 Alpha 3` (`643ab12`, PDAR-027/028/029):
  CI push `51683141653` success (108 host, 71 Lua, native verify PASS);
  dispatch `51683248984` success; stage-артефакты Alpha3 ZIP 34 080 Б
  `ca6ad6ea…` / 36 297 Б `ebcda2c1…` проверены, содержат `Stalker2/` и пустой
  `PDAReadyComboMarker.pak` 0 Б; core 63 488 Б `57eb3501…`. PDAR-027/028/029
  FIXED-SOURCE+HOST-PASS/CI, не CLOSED; новый prerelease не публиковался.
  Отчёт `quality/results/2026-12-25-iteration-25-alpha3-dev-p3-fixes.md`;
  баллы без изменений (81/100).

- 2026-12-25: **G-204v** — видимый baseline 1.1 с приватным DeskDive
  (workdir `pda_baseline11_UE4SS_a1_s3_d0_20261225-015720`): prewarm достигнут
  (01:59:14.958), shadow request 01:59:15.850 → native
  `SHADOW_DEFER_HUD_NOT_READY`; DeskDive выдал `Clean capture unavailable while
  another DeskDive window or capture is active` и `session is currently
  paused`; ввод не прошёл, harness `visible_input_error` (204,0 с), не product
  FAIL. Окружение/сейвы восстановлены, приватный DeskDive остановлен;
  внешний блокер — активные DeskDive UI/MCP (PID 33916/37024) и paused-сессия;
  обход paused/локального Confirm не выполнялся. Видимый A/B ждёт свободный
  DeskDive/видимый запуск владельцем; баллы без изменений.

- 2026-12-24: **G-204a2** — baseline 1.1 hidden-прогон №2 (workdir `pda_baseline11_UE4SS_a1_s3_d0_20261224-221940`):
  new world 22:20:52 → `PLAYER_CONTEXT` 22:21:05 → `AUTO_QUEUED stable=12`
  22:21:17 → `PREWARM_CALL_REQUEST_END` 22:21:19.194 = **27,0 с** после new
  world; FMTX/FJ tabs added; shadow request 22:21:20 принят native, но
  `SHADOW_DEFER_HUD_NOT_READY` (open_num=0) 80 с, Lua watchdog/requeue-orphan;
  harness timeout 175,6 с, PARTIAL (не product FAIL). Сравнение с Alpha 2
  (~22–24 с): 1.1 в hidden не быстрее; гипотеза о медленном prewarm Alpha 2
  не подтверждена. Runtime/сейвы восстановлены, 0 конфликтов/crash/ACCESS;
  1× `Ref was not function` (не локализовано). Нужен видимый A/B; баллы без
  изменений.

- 2026-12-24: **G-204a** — baseline 1.1 hidden-прогон (workdir `pda_baseline11_UE4SS_a1_s3_d0_20261224-221458`):
  `FAST_PREPARE_BEGIN`→`AUTO_QUEUED stable=12`→`PREWARM_CALL_REQUEST_END`
  22:16:51.667 (25,1 с после new world), FMTX/FJ tabs added; shadow request
  принят native, но `SHADOW_DEFER_HUD_NOT_READY` и harness остановился до HUD.
  PARTIAL, не PASS/FAIL; prewarm timing сопоставим с Alpha 2 (~22–24 с).
  Runtime/сейвы восстановлены, 0 ошибок Lua/AOB/ACCESS/Crash; G-204a2
  (полный цикл 1.1) поставлен в очередь. Баллы без изменений.

- 2026-12-24: зарегистрирован **PDAR-030** (Issue #10) и запланирован
  **G-204 (NOT RUN)** — A/B baseline 1.1 против 1.2 Alpha на одном
  профиле/сохранении; владелец исправил сравнение: не мост 0.4.0, а
  ощущение, что 1.1 стабильнее 1.2 («1.2.1»); ESRZR-007 в мосте снят.
  Гипотеза для проверки: 1.2 дольше достигает `PDA_CONTEXT_STABLE`/prewarm
  (23–65 с) из-за нативного скана, 1.1 — быстрый Lua `FAST_PREPARE_MS=100`.
  Баллы без изменений.

- 2026-12-24 (итерация 22): по запросу владельца combo-маркер переименован в
  уникальный `PDAReadyComboMarker.pak` (0 Б), чтобы не было конфликта правила
  Vortex с `ESR-ZoneRanking-Bridge` (`VortexComboMarker.pak`); опубликован
  test3 `v1.2-alpha1-test3-3aca70d` (release id `496143394`, tag→`88cc696`,
  `prerelease=true`, test candidate not final release): ASI 32 299 Б
  `4527d62e…`, UE4SS 35 137 Б `bd6e2d9f…`, Source 441 214 Б `334331cd…`;
  OFF-030 — упаковка/публичные URL HOST-PASS (HTTP 200/размер/SHA256),
  локальные/D-копии + `.url`; test1/test2 сохранены. По логу Vortex test2
  установился как `ue4sscombo` (`instructions=6`) и развернул ядро в GOG;
  test3 заменяет его ради устранения лишнего конфликта; PDAR-021 остаётся
  не CLOSED до проверки владельцем; баллы без изменений 79/100 (B7 1/5,
  2 балла приостановлены). Отчёт:
  `quality/results/2026-12-24-iteration-22-unique-combo-marker-test3.md`.
- 2026-12-24 (итерация 21): **PDAR-021** — 3 GOG-теста владельца на
  prerelease `v1.2-alpha1-test-3aca70d` (UE4SS, Vortex) провалены из-за
  упаковки: Vortex выбрал `stalker2heartofchornobyl-scripts` и не развернул
  `PDANativeCore.dll`; `PDAReady.log` только `PDA_BOOTSTRAP_FAILURE UE4SS
  CORE_LOAD`, prewarm/shadow не выполнялись; `G-202l` **FAIL (упаковка/Vortex,
  не native crash)**. Причина подтверждена по Vortex log/extension; добавлен
  `tools/package_native_vortex.py` (пустой `VortexComboMarker.pak` + directory
  entries), опубликован **новый** prerelease `v1.2-alpha1-test2-3aca70d`
  (release id `496108852`, tag→`13cfc63`, `prerelease=true`, test candidate,
  not final release): ASI 32 295 Б `33d1f4ae…`, UE4SS 35 133 Б `9f18f26f…`,
  Source 430 475 Б `3e7efaa2…`; OFF-029 — упаковка/публичные URL HOST-PASS
  (HTTP 200/размер/SHA256), условия combo-установщика проверены офлайн;
  test1 и его папки сохранены, но заменены. 2 балла B7 за упаковку/prerelease
  приостановлены до подтверждения установки владельцем; итог **79/100 (79%)**;
  ожидается удаление test1 в Vortex, установка test2, GOG-тест 10–15 мин и
  проверка `PDA_READY`/`PDA_PREWARM_OK` в логе. Отчёт:
  `quality/results/2026-12-24-iteration-21-pdar-021-vortex-packaging-fix-test2.md`.
- 2026-12-24 (итерация 20): предрелизная сборка 1.2 Alpha 1 для Vortex —
  опубликован **GitHub prerelease** `v1.2-alpha1-test-3aca70d`
  (tag→`c1c6eb6`, runtime `3aca70d`, release id `496084951`,
  `prerelease=true`, явная пометка «TEST CANDIDATE — NOT FINAL RELEASE»):
  ASI ZIP 32 788 Б `6ff0a343…`, UE4SS ZIP 35 005 Б `dac89e2e…`, Source ZIP
  413 323 Б `ca586b10…`, `SHA256SUMS.txt`, `THIRD_PARTY_NOTICES.md`; все 5
  публичных ассетов проверены без авторизации (HTTP 200, размер/SHA256
  совпали). `verify_native_build.py` PASS на распакованных CI-артефактах
  (PE x64, SSP 33/1/2, общее ядро `790a64ab…`, layout root `Stalker2/`).
  Локальные проверенные копии + `.url` в
  `Downloads/PDA-Ready-1.2-Alpha1-test-3aca70d` и
  `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-test-3aca70d\`;
  прежняя папка `2bf5cd2` не тронута. Владелец тестирует GOG 10–15 мин и
  вынесет вердикт; стабильный релиз/Nexus не публиковались. +2 B7
  (`PDA-WI-009` 1→3/5), итог **81/100 (81%)**; B7 3/5 (остаются финальные
  ворота/явное одобрение стабильного релиза). Отчёт:
  `quality/results/2026-12-24-iteration-20-prerelease-v1.2-alpha1-test-3aca70d.md`.
- 2026-12-24 (итерация 19): добавлен **G-202k — PASS (Steam 2.1.5 visible
  15 мин, `3aca70d`)**: владелец сам нажал клавишу, `Phase=success` 904,0 с,
  цикл завершён на 203,3 с (`keys=0`), `PDA_SHADOW_DONE`/`SHADOW_RESTORED
  reason=closed`, 3 `PDA_REFLECT_FUNCTION`, 3 `PDA_CONTEXT_STABLE`,
  `PDAReady.log` 241 строка все CRLF, `PDA_DIAG` 174, 15 транзиентных
  `PDA_TICK_SLOT_REJECT` пережиты, 0 ошибок Lua/AOB/reflection/ACCESS,
  `FMTX` 156/169 cells live `source game`, окружение восстановлено.
  G-202i/G-202j сохранены как неудачные harness-попытки (не зачтены).
  Условное решение владельца («если всё ок считаем выполненным»): 15-мин
  Steam-прогон успешен — оставшиеся пункты считаются выполненными; G-108c
  early stop (4496,1 с) считается выполнением 2ч-вопроса.
  Закрыты `PDAR-018/019/020` (принят финальный отчёт Muse Ember 1.1 по
  `3aca70d`) и `PDAR-001` (owner decision/waiver: положительный Steam
  100-модовый цикл выполнен; исходный GOG 101-профиль/негативный REPRO 1.1
  не воспроизводились — ограничение зафиксировано). Полная матрица/
  производительность/Steam ASI отдельно не измерялись (owner waiver). +1 B6
  (`PDA-WI-008b` 16/16), итог **79/100 (79%)**; B7 1/5 (релизная упаковка/
  prerelease/публичные URL/явное одобрение владельца — NOT DONE).
- 2026-12-24 (итерация 18): **G-202i/G-202j** — две видимые 15-минутные
  попытки Steam 2.1.5 UE4SS на `3aca70d` с текущим ~100-модовым Steam-профилем:
  - **G-202i:** ошибка тайминга harness (P отправлен до splash), игра
    осталась на титульном экране; продукт без ошибок, окружение восстановлено;
  - **G-202j:** P отправлен после появления окна (14:19:39), игра дошла до
    экрана загрузки (совет №77), но к 14:22:53 вернулась/осталась на титульном
    экране; HUD/мир не загрузились (`hud_not_ready` → `PDA_SHADOW_TIMEOUT`),
    полный теневой цикл не выполнен; 0 ошибок Lua/AOB/reflection/ACCESS,
    `UE4SS.log` 3 строки моста, `PDAReady.log` 18 043 Б; окружение
    восстановлено (`SavedOriginalUnchanged=true`, `RuntimeClean=true`,
    `EnvRestored=true`).
  - **Условие владельца «если всё ок» не выполнено** для полного Steam-цикла;
    `Steam 2.1.5 (3aca70d)`, матрица, производительность и `PDAR-001`
    остаются открытыми; владелец отдельно принял G-108c early stop как
    выполненный 2ч-вопрос. Баллы 78/100 без изменений. Подробности —
    `quality/results/2026-12-24-iteration-18-steam-visible-15min-attempts.md`.
- 2026-12-24 (итерация 17): добавлен **G-108c — PASS (owner-approved
  early-stop soak)** на `3aca70d` (UE4SS GOG hidden, полный профиль +
  `PDALifecycleProbe`, `AutoShadow=1, Diagnostics=1`): `Phase=owner_early_stop`,
  **4496,1 с от ready** (~74,9 мин; всего 4530,9 с), 942 строки лога все
  CRLF, 0 ошибок Lua/AOB/reflection/ASSERT, полный теневой цикл после
  загрузки мира, `PDA_DIAG` 895, `live=1 stable=452`; private 14 572→14 956
  МБ без монотонной утечки (рост в пределах прежнего 2ч baseline), WS
  20 323→14 103 МБ, threads 191, handles 9075–9086; сохранения/окружение
  восстановлены. Полные 7200 с не выдержаны: остановка по решению
  владельца после проверки >30 мин без тенденций утечки/деградации
  (вспомогательный монитор harness не сработал на 30-й мин, снимок снят
  вручную на ~74-й мин; ошибка harness, не продукт). Баллы 78/100 без
  изменений; Steam/ASI/матрица/производительность и PDAR-001 OPEN/P1
  остаются.
- 2026-12-24 (итерация 16): добавлены **OFF-026 — финальная D04-дельта-ревизия
  `3aca70d`** (Muse Ember 1.1, read-only: **PASS WITH CONDITIONS**, новых
  P0/P1/P2 нет, `PDAR-018/019/020` исправлены в объёме дельты; отчёт
  `quality/results/2026-12-24-D04-ai-security-review-3aca70d-delta.md`,
  CI 51551636305 — 89 host/71 Lua/verify PASS, SSP 33/1/2), а также
  **G-108a** (UE4SS GOG hidden PASS, 125,5 с, 62 строки лога все CRLF,
  transient `PDA_TICK_SLOT_REJECT`+`PDA_PREWARM_DEFER` пережит, 3 строки
  моста, 0 ошибок) и **G-108b** (ASI GOG hidden PASS, 138,5 с, 65 строк
  все CRLF, 0 ошибок), окружение восстановлено. Владелец ранее принял
  отчёт по `173ef9f` — `PDAR-011/015/016` CLOSED; `PDAR-018/019/020` ждут
  принятия финального отчёта владельцем; внешние ворота Steam 2.1.5/soak/
  полная матрица на `3aca70d` и PDAR-001 OPEN/P1 остаются; баллы 78/100
  без изменений.
- 2026-12-24 (итерация 15): добавлена **OFF-025 — независимая
  D04-дельта-ревизия `2bf5cd2..173ef9f`** (Muse Ember 1.1, отдельная
  модель/агент, read-only; отчёт
  `quality/results/2026-12-24-D04-ai-security-review-173ef9f-delta.md`):
  **PASS WITH CONDITIONS**, новых P0/P1/P2 нет; `PDAR-015/016/011`
  исправлены в объёме дельты, но не CLOSED до принятия отчёта владельцем;
  остаточные наблюдения R-04/R-05/R-06 зарегистрированы как
  PDAR-018/019/020 (OPEN P3); внешние ворота Steam 2.1.5/2ч+ soak/полная
  матрица на `173ef9f`, PDAR-001 OPEN/P1; баллы **78/100** без изменений.
- 2026-12-24 (итерация 14, GOG hidden):
  - **G-107a — PASS** на dev-SHA `173ef9f` (UE4SS artifact ZIP
    `9707a6c6…`), GOG 2.1.0 hidden-desktop, полный локальный 13-модовый
    профиль + `PDALifecycleProbe`, `AutoShadow=1, ShadowSeconds=3,
    Diagnostics=1`, `-WakeEnter` (Space), mode cycle: `cycle_done`, 124,5 с,
    `PDAReady.log` 62 строки все CRLF, полный цикл `PDA_PREWARM_OK` →
    `SHADOW_BEGIN_3000MS` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED
    reason=closed` → `PDA_SHADOW_DONE`, 3 строки моста, 0 ошибок, окружение
    восстановлено (`*Restored=true`, `RuntimeClean=true`, `Leftovers=[]`,
    `CleanupErrors=[]`, `GameAlive=false`). Это игровое подтверждение
    исправлений `PDAR-015` (лог), `PDAR-016` (канонический Lua-путь) и
    `PDAR-011` (SSP/cookie) для UE4SS/GOG-сценария; независимая
    D04-дельта-ревизия всё ещё требуется, пункты не CLOSED.
  - **G-107a-fail — FAIL harness (не продукт):** попытка
    `…111621` на том же артефакте: ядро/мост стартовали (ready 35,1 с, 3
    bridge lines, 0 ошибок), но `pda_matrix_wake2.ps1` без `-WakeEnter` упал
    на формировании массива клавиш (`PostKey` получил `System.Object[]`),
    не зачтена; окружение полностью восстановлено.
  - **G-107b — PASS (ASI, GOG hidden):** artifact ASI ZIP `d96775fe…`,
    работа `pda_matrix_ASI_a1_s3_d1_20261224-112950`: `cycle_done`, 130,8 с
    (ready 23,5 с, fromReady 107,3 с, 7 wake-раундов); `PDAReady.log`
    64 строки все `CRLF`, `PDA_ADAPTER=ASI`, полный цикл `PDA_PREWARM_OK` →
    `SHADOW_BEGIN_3000MS` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED
    reason=closed` → `PDA_SHADOW_DONE`, `PDA_DIAG` 22, 0 ошибок; окружение
    восстановлено (`*Restored=true`, `RuntimeClean=true`, `Leftovers=[]`,
    `CleanupErrors=[]`, `GameAlive=false`). Баллы не менялись (**78/100**);
    независимая D04-дельта-ревизия, Steam/soak нового SHA и PDAR-001
    остаются открытыми.
- 2026-12-24 (итерация 13): добавлены **OFF-023** (исправления D04-остатка
  `PDAR-011/015/016` в исходниках `173ef9f`: 89 host, 65 Lua, native
  build/verify PASS; CI push 51541357061 и dispatch 51541657978; artifact
  ASI/UE4SS с корнем `Stalker2/`, SHA256 зафиксированы) и **OFF-024**
  (Windows host-load smoke `173ef9f` через Python ctypes: ядро/ASI/bootstrap
  загружаются без fastfail, worker стартует и пишет стартовые строки; не
  игровой тест). Runtime-артефакт `2bf5cd2` и его игровые доказательства не
  менялись; исправления **не CLOSED** до независимой D04-дельта-ревизии и
  игровой проверки нового SHA. Баллы не менялись (**78/100**).
- 2026-12-24 (10:24): добавлен **G-106p — PASS длительного пост-простойного
  контроля** (`2bf5cd2`, workdir `…100505`): UE4SS, полный локальный 13-модовый
  профиль + `PDALifecycleProbe`, `AutoShadow=0, Diagnostics=1`, 2+2 цикла,
  простой **900,4 с**; после простоя тот же экземпляр `406818:143213` открыт и
  закрыт без задержки (`OPEN` t_s=1090/`CLOSE` 1098, повторно 1111/1120),
  `post_context_stable=true` (`live=1 stable=239`), 0 ошибок Lua/AOB/
  CrashContext, окружение восстановлено. Закрытие остатка G-106c; баллы не
  менялись (**78/100**); PDAR-001 остаётся OPEN/P1. Неудачные попытки harness
  `…095129`, `…095537`, `…100003` остановлены до зондов, не зачтены, окружение
  восстановлено.
- 2026-12-24 (09:35): добавлен **OFF-022 — D04 принят владельцем**:
  отчёт/условия приняты для Alpha 1.2, выдан ограниченный waiver P3
  `PDAR-011/015/016` (не разрешение на релиз и не на будущие сборки; записи
  реестра сохранены). CI-hardening: раннеры `ubuntu-24.04`, apt-пакеты
  запинены (`lua5.4=5.4.6-3build2`, `liblua5.4-0=5.4.6-3build2`,
  `lld=1:18.0-59~exp2`, `lld-18=1:18.1.3-1ubuntu1`), добавлены 2 Lua-проверки
  fallback-ветки (**63 Lua passed, 0 failed**), 89 host, native verify PASS;
  CI run 51527179114 на `c2625d1` — success; неудачные промежуточные
  CI-раны 51526577188/51526891493 сохранены. Runtime и артефакты `2bf5cd2` не
  менялись; +1 B7 (`PDA-WI-009` 1/5), итого **78/100 (78%)**; релизные ворота
  и `PDAR-001` остаются открытыми, релиз не публиковался.
- 2026-12-24 (08:25): добавлен **G-106o — PASS финального 2ч+ soak
  `2bf5cd2`** (workdir `…062304`, полный локальный 13-модовый профиль +
  `PDALifecycleProbe`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`):
  мир загружен (`world_loaded=true`, FJSTART player found/page built), HUD
  разбужен одним `Space`, полный цикл `PDA_PREWARM_OK`→`SHADOW_BEGIN_3000MS`→
  `PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`;
  7200,2 с после ready (7223,1 с всего); 1349 CSV-сэмплов; 0 ошибок
  Lua/AOB/`ACCESS_VIOLATION`/CrashContext; `other_stalker_seen=false`;
  1 транзиентный `PDA_TICK_SLOT_REJECT` пережит; окружение восстановлено
  (сохранения при cleanup отличались и восстановлены из pre-test backup;
  итог `GOGSavesRestored=true`, `RuntimeClean=true`, `Leftovers=[]`).
  Неудачные harness-попытки сохранены и не зачтены: `…043537` (нет HUD
  wake → `PDA_SHADOW_TIMEOUT`, не продукт), `…044247` (ошибка PowerShell
  чтения лога на 83 мин), `…061314` (`ready_timeout` из-за read-sharing),
  `…044029` (короткий cycle-контроль PASS 109,4 с). +1 B6
  (`PDA-WI-008b` 14→15/16; B6 18→19/20), итого **77/100 (77%)**;
  остаются исходный 101-модовый профиль ESR-076, принятие D04 владельцем,
  Steam hidden/полная матрица при необходимости и PDAR-001 OPEN/P1; релиз
  не публиковался.
- 2026-12-24 (04:30): добавлен **G-106n — PASS короткого пост-простойного
  контроля** (`2bf5cd2`, workdir `…041553`): 2 pre + 2 post цикла, простой
  240,3 с; после простоя тот же экземпляр открыт с 5-й попытки (`OPEN`
  t_s=790) и закрыт (`CLOSE` t_s=797/818), `post_context_stable=true`,
  0 ошибок Lua/AOB, окружение восстановлено. Ограничение harness: wake
  `P,P,Esc,Esc` до готовности S2AE не загрузил мир; wake повторён вручную,
  первый зонд закрыл оставшийся реальный КПК, далее чистые циклы. Баллы не
  менялись (**76/100**); D04, 101-профиль, финальный 2ч+ soak/метрики и
  PDAR-001 остаются открытыми. Предшествующий запуск harness 04:04:20
  (`…040420`) остановлен до готовности UI, в зачёт не пошёл, окружение
  восстановлено.
- 2026-12-24 (03:51): добавлен **G-202h — PASS видимого Steam 2.1.5 ASI**
  (`2bf5cd2`, workdir `…034729`): приватный DeskDive (изолированный HOME),
  `-AutoFocus`, `key p` после S2AE auto-load; `SHADOW_MODE_FOREGROUND` →
  `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `Phase=success`,
  `EnvRestored=true`, `SavedOriginalUnchanged=true`, `RuntimeClean=true`;
  вместе с G-202e (UE4SS) оба загрузчика Steam подтверждены видимыми циклами.
  +1 B6 (`PDA-WI-008b` 13→14/16; B6 18/20), итого **76/100**; D04, 101-профиль,
  финальный soak/метрики, G-106c и PDAR-001 остаются открытыми.
- 2026-12-24 (до 03:36): GOG hidden матрица `2bf5cd2` завершена — **16/16 PASS**
  (8 AutoShadow=0 no-write + 8 AutoShadow=1: ASI `1,3,1` 164 с; ASI `1,3,0`
  166,5 с; ASI `1,5,1` 160,1 с; ASI `1,5,0` 115,1 с; UE4SS `1,3,1` G-106e
  174,3 с; UE4SS `1,3,0` 113,0 с; UE4SS `1,5,0` 119,2 с; UE4SS `1,5,1`
  116,6 с; остальные 8 — AutoShadow=0 smoke 37,7–47,2 с). Неудачные попытки
  характера harness (`P`/`Esc`/`Enter` wake оставляли реальный КПК/`other_view`
  → `PDA_SHADOW_DEFER`→`PDA_SHADOW_TIMEOUT`, fail-closed) сохранены;
  после перехода на `Space`-wake (`-WakeEnter`) все повторы PASS. Взвешенный
  прогресс повышен на +1 (B6: 16→17, всего **75/100**) за полную матрицу
  конфигураций на точном SHA; D04/Steam ASI/101-профиль/финальный soak/PDAR-001
  остаются открытыми; релиз не публиковался.
- 2026-12-23 (переход на TurnQueue v2, 19:20–19:55): harness переведены на v2;
  приватный DeskDive проверен с изолированным HOME (слот-smoke PASS:
  `PRIVATE_DESKDIVE_PID=3468`, status ready, observe ok, stopped true) после
  выявления конфликта `runtime.lock` с общим MCP; Steam Saved-манифест
  восстановлен (219/219, 94 `CrashReportClient.ini` восстановлены
  байт-в-байт). Видимый Steam ASI: G-202f — ошибка фокуса/ввода (Edge вместо
  игры), окружение восстановлено; G-202g — фокус получен, ядро дошло до
  `PDA_READY`/`PDA_CONTEXT_STABLE`/`AUTO_QUEUED`/`PDA_PREWARM_OK`/
  `PDA_SHADOW_DEFER hud_not_ready`, S2AE Continue dispatched, но HUD не
  подтверждён (`PDA_SHADOW_TIMEOUT`, `PDA_DIAG_OPENVIEWS count=0`), остановлено
  с `EnvRestored=true`/`SavedOriginalUnchanged=true`; Steam ASI — PARTIAL/
  BLOCKED. Отмечен инцидент ESR-Bridge 19:24 (штатная Steam-установка вне
  закрепления, процессы завершились сами); helper v2 корректно удержал
  `wait-foreign` без lock. Баллы без изменения (74/100).

- 2026-12-23 (итерация 8, продолжение 2): добавлен **G-202e — PASS**:
  видимый Steam 2.1.5 / UE4SS 2.1.5 на `2bf5cd2` (с временным фиксом сигнатур
  2.1.5, восстановлен), `-UserDir` одним аргументом, DeskDive-нажатие `P`,
  полный цикл `PDA_READY`→reflection→`PDA_CONTEXT_STABLE`→`AUTO_QUEUED`→
  `PDA_PREWARM_OK`→`PDA_SHADOW_DEFER hud_not_ready` (загрузка)→
  `SHADOW_BEGIN_3000MS`→`SHADOW_MODE_FOREGROUND`→`SHADOW_OPEN_MEMBER`→
  `PDA_SHADOW_ACTIVE`→`SHADOW_RESTORED reason=closed`→`PDA_SHADOW_DONE`;
  3 строки моста, 0 ошибок Lua/AOB/`ACCESS_VIOLATION`, `ProcessLocalScriptFunction`
  найден; `EnvRestored=true`, 219/219 при завершении скрипта. G-203 обновлён на
  PARTIAL/NOT RUN (Steam ASI, 101-профиль, полная матрица, финальный soak ещё
  не выполнены). Баллы не менялись (74/100; новые результаты зачтены в
  доказательства, но Steam-ворота в целом/ASI/финальные тесты ещё открыты).

- 2026-12-23 (итерация 8, продолжение): добавлены G-106g (старый harness без
  wake до prewarm — `timeout`, ошибка harness, не продукт), G-106h (`2bf5cd2`,
  GOG hidden + `PDATestDriver`: полный авто-цикл PASS, прямое выполнение
  `PDAShadowTest`/`PDAShadowAbort` через реальный UE4SS-мост `DONE ok=true|err=nil`,
  `SHADOW_REFUSE controller_used`/`SHADOW_ABORT_IDLE`, окружение восстановлено;
  PDAR-017 CLOSED, Issue #3 закрыт), G-202d (Steam 2.1.5 видимый с корректным
  `-UserDir`: ядро/reflection/context/prewarm/3 строки моста подтверждены, но
  простой на титульном экране без ввода → корректный `PDA_SHADOW_DEFER
  hud_not_ready`→`PDA_SHADOW_TIMEOUT`; после `P` мир загрузился, полный цикл не
  выполнен; окружение восстановлено 219/219). G-403 обновлён на PASS для GOG
  hidden команд; баллы не менялись (74/100); Steam полный видимый цикл — NOT PASS.

- 2026-12-23 (итерация 8): добавлены OFF-019/OFF-020 (CI/verify/артефакты
  `a626406` и `2bf5cd2`, 89 host/59→61 Lua, ZIP/PE SHA256), OFF-021
  (независимая D04-ревизия Muse Ember 1.1: FAIL→PASS WITH CONDITIONS→дельта
  PASS WITH CONDITIONS, без принятия владельцем); G-106d (`a626406`, GOG hidden
  PASS, 170,2 с), G-106f (harness без wake — `cycle_timeout`, не продукт),
  G-106e-neg (`2bf5cd2`, fail-closed conflict PASS), G-106e (`2bf5cd2`, GOG
  hidden PASS 174,3 с, 3 строки `Native console command bridged`, 0 ошибок);
  G-202c (Steam 2.1.5 видимый — PARTIAL/BLOCKED: ядро/prewarm достигнуты, но
  `-UserDir` передан неверно, HUD не появился, DeskDive `paused` оператором;
  выявлен PDAR-017, исправлен `2bf5cd2`; окружение восстановлено 219/219).
  Баллы не менялись (74/100); PDAR-001 OPEN/P1; полная матрица/Steam/финальный
  soak — NOT RUN/BLOCKED.

- 2026-12-23 (итерация 7): добавлена G-106c (900,5 с простоя + повторное
  открытие, `5f875f3`, полный профиль) — **PARTIAL/наблюдение**: до/после
  простоя один и тот же экземпляр `W_PDABookView_C` (`NEW=1`, `GONE=0`), во
  время простоя событий КПК нет (кратковременный не-КПК объект `OpenViews`);
  пост-простойное закрытие не подтвердилось, `probe_fail`, `live=0` в хвосте;
  предварительный запуск harness — ошибка harness (не продукт); оба прогона
  без ошибок Lua/AOB, окружение восстановлено. Баллы не менялись (74/100).
- 2026-12-23 (итерация 6): добавлены OFF-018 (CI/verify/артефакты `5f875f3`
  с диагностикой видов), G-106a (чистый 2ч+ soak GOG 2.1.0 full-local профиля
  на `de3b6ba`, **PASS**, 7200,5 с, 1360 CSV-сэмплов, 0 ошибок/крашей,
  `other_stalker_seen=false`), G-106b (30-мин диагностика `5f875f3`,
  **PASS-наблюдение**: 25 открытий, `NEW=1`, `GONE=0`, один экземпляр
  `W_PDABookView_C`); обновлены G-402b, G-105, G-404 (PARTIAL: GOG 2ч+ soak
  PASS, Steam NOT RUN), G-405 и G-406 (PARTIAL: CSV памяти/процесса без чужих
  процессов, не производительность); PDAR-001 остаётся OPEN/P1.
- 2026-12-23 (итерация 5, старая схема скриптов без DeskDive по указанию
  владельца): добавлены G-104f–j на `de3b6ba` — UE4SS `5/0` (с реальным
  `PDA_TICK_SLOT_REJECT`→`PDA_PREWARM_DEFER`→`PDA_PREWARM_OK`), ASI `5/1` и
  `3/0`, no-write smoke `AutoShadow=0, Diagnostics=1` для UE4SS/ASI; все PASS,
  окружение восстановлено. Матрица конфигов остаётся PARTIAL (не все 16
  комбинаций); 2ч+ soak NOT RUN из-за параллельного Stalker2 другого агента и
  нехватки свободной RAM; метрики G-104f/g/h/j загрязнены (`other_stalker_seen`).
- 2026-12-23 (итерация 4): DeskDive MCP закреплён в `AGENTS.md`/`docs/TESTING.md`
  (`05e7f44`); видимый GOG-прогон остановлен паузой `physical_takeover`
  (не PASS, окружение восстановлено). Добавлены OFF-015 (73 host), OFF-016
  (56 Lua), OFF-017 (CI/артефакты `de3b6ba`); G-104 заменён на G-104a–e
  (команды/`Diagnostics=1` на `17a37bf` и `de3b6ba`), G-104c2 — REPRO PDAR-002
  (исправлен `de3b6ba`, Issue #2 закрыт); G-402/G-402b обновлены; добавлены
  G-105a (baseline 1.1, 540 с, внешний REPRO не воспроизведён), G-105b
  (`de3b6ba`, 540 с, `Diagnostics=1`, **PASS (короткий soak 540 с)**; PDAR-001 остаётся OPEN/P1), G-406 — частичные
  метрики; PDAR-001 остаётся OPEN/P1; 2ч+ soak, Steam и полная матрица —
  NOT RUN/BLOCKED.
- 2026-12-22 (итерация 3): OFF-010→47 host-проверок; OFF-011/013 обновлены на
  CI 51158200283/51158223745 (`e650438`); OFF-012 дополнен FName ctor
  (`0x1FDBD2E` GOG / `0x204C670` Steam); добавлен OFF-014; G-103 заменён на
  G-103a (UE4SS 3 с), G-103b (ASI 3 с), G-103c (UE4SS 5 с) — PASS на
  GOG hidden-desktop с имитацией ввода и CI-артефактом `e650438`; G-103d —
  fail-closed negative при внешнем открытии КПК в окне; G-103e — наблюдение
  пустого `OpenViews`/`hud_not_ready` без ввода; G-402/G-405 — PARTIAL.
  PDAR-001 (G-105), команды (G-104/G-403), Steam (G-202b/G-203) и soak
  (G-404) остаются NOT RUN/BLOCKED.
- 2026-12-22: добавлены OFF-007b (CI на `7648ddb`, run 51113050399) и OFF-009
  (workflow_dispatch run 51113074901, artifact id 17569843991 проверен —
  корень `Stalker2/`, 4 файла).
- 2026-12-22 (итерация 2): добавлены OFF-010…OFF-013 (host tests, native CI
  build/verify, статический скан паттернов GOG 2.1.0/Steam 2.1.5, Lua 45/45);
  G-101/G-102 — GOG hidden-desktop smoke PASS (discovery/layout/config/loader для
  UE4SS и ASI на CI-артефакте `b569d62`, окружение восстановлено); G-103…G-105 —
  NOT RUN; G-202b — BLOCKED hidden-desktop/UE4SS (попытка, окружение
  восстановлено). Полный shadow/prewarm и PDAR-001 regression остаются NOT RUN.
- 2026-12-22: создана матрица; OFF-001…OFF-007 зафиксированы (OFF-001/005 —
  аудит; OFF-002/003/004/007 — HOST-PASS локально и в CI run 51112413207 на
  `ef1072a`; OFF-006 — BLOCKED: исходники не найдены; OFF-008 — NOT RUN);
  снимок окружения и внешние данные ESR-076 внесены; собственные игровые
  прогоны — NOT RUN/BLOCKED.

- 2026-12-24 (итерация 23): добавлены **OFF-031** (Alpha 2 dev `30c0a61`:
  CI push [51607913163](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51607913163)
  success — 101 host, 71 Lua, native build/verify PASS; первый run 51607739252
  на `6626732` FAIL pacing-теста `SH_CONFLICT`, сохранён), **OFF-032**
  (dispatch [51608200459](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51608200459)
  success — ASI stage 33 881 Б `66f3ced6…`, UE4SS 36 098 Б `fd8b3757…`, core
  63 488 Б `28cdb51b…`, SSP 35/1/2, `verify_native_build.py` PASS; host-load
  smoke PASS без игры), **OFF-033** (`cc53fc7`, PDAR-026 fix: CI push 51611611562
  success — 108 host, 71 Lua, native verify PASS; dispatch 51611757583 success —
  ASI stage 33 886 Б `56a8c364…`, UE4SS 36 103 Б `f8ec5118…`, core 63 488 Б
  `6aeaf91f…`, SSP 35/1/2) и **G-202m** (GOG hidden Alpha 2 `30c0a61` на
  ~100-модовом профиле — **FAIL `cycle_timeout`/REPRO PDAR-026**, 337,9 с без
  `PDA_CONTEXT_STABLE`, 68× `PDA_DIAG live=0 stable=0`, мир/HUD работали,
  0 ошибок/крашей, окружение/test3 восстановлены). PDAR-026 — FIXED-SOURCE +
  HOST-PASS/CI, не CLOSED; **G-202o PASS** (`cc53fc7`, GOG hidden ~100-модовый
  профиль, `AutoShadow=1/3/D1`, исправленный wake-loop): `cycle_done` 93,9 с
  (70,5 с от ready), `PDA_CONTEXT_STABLE since_ready_ms=65078`,
  `PDA_PREWARM_OK` (`prewarm ms=110`), `SHADOW_BEGIN_3000MS`/
  `PDA_SHADOW_ACTIVE`/`SHADOW_RESTORED reason=closed` (`shadow_end ms=3094`)/
  `PDA_SHADOW_DONE`; 1 транзиентный `PDA_TICK_SLOT_REJECT`; 0 ошибок
  Lua/AOB/ACCESS/Crash, `PDA_DIAG` 14, metrics 18, окружение/test3
  восстановлены (`PreExistingRestored=true`); FMTX/FJ успели добавить
  вкладки/построить страницы в теневом окне. Это позитив после G-202m
  (`30c0a61` fail) и G-202n (context/prewarm без цикла из-за wake-harness).
  PDAR-026 — FIXED-SOURCE + HOST-PASS/CI + GAME-PASS сценария, Issue #9 не
  закрыт до D04-ревизии/принятия; **G-202p PASS** (`cc53fc7`, GOG hidden
  ~100-модовый профиль, D1, `-OpenPdaOnHud`): P нажат после HUD до prewarm →
  `PDA_DIAG_OPENVIEWS count=2` (HUD+реальный КПК) → `AUTO_SKIP existing_pda
  controller=284828:82261`; `prewarm_ok=0`, `SHADOW_*`/conflict/timeout
  отсутствуют, 0 ошибок Lua/AOB/ACCESS/Crash, окружение/test3 восстановлены;
  PDAR-023 — GAME-PASS ветки `AUTO_SKIP existing_pda` (ветка
  `PDA_SHADOW_SKIP real_open` в prewindow отдельно не упражнялась).
  **G-202q PASS** (`cc53fc7`, GOG hidden ~100 модов, `Diagnostics=0`,
  `-Cycle -WakeEnter -IdleAfterDoneSec 20`, workdir
  `pda_matrix_UE4SS_a1_s3_d0_20261224-185428`): `cycle_done_idle` 107,6 с
  (84,1 от ready), полный цикл `PDA_CONTEXT_STABLE`→`PDA_PREWARM_OK`→
  `SHADOW_*`→`PDA_SHADOW_DONE`, затем 20 с idle: процесс жив,
  `PDA_CONTEXT_LOST`=0, 0 ошибок/конфликтов/timeout, `PDA_DIAG`=0/`PDA_PERF`=0
  (D0), 0 Lua/AOB/ACCESS/Crash, окружение/test3 восстановлены; оговорка: D0-лог
  не содержит `scan=0`, отдельный CPU worker не измерялся. PDAR-022/023/026 —
  FIXED-SOURCE + HOST-PASS/CI + GAME-PASS соответствующих сценариев/ветки, не
  CLOSED до D04/принятия; PDAR-024/025 (Issues #7/#8, OPEN); PDAR-021 не
  CLOSED. Steam Alpha 2 — NOT RUN. **G-202r PASS** (`cc53fc7`, GOG hidden ASI,
  `PDA_ADAPTER=ASI`, ASI stage `56a8c364…`, ~100-модовый профиль, D1):
  `cycle_done` 104,4 с (80,4 от ready), `PDA_CONTEXT_STABLE since_ready_ms=74734`,
  `PDA_PREWARM_OK` (`prewarm ms=235`), `SHADOW_BEGIN_3000MS`/`SHADOW_MODE_BACKGROUND`/
  `PDA_SHADOW_ACTIVE`/`SHADOW_RESTORED reason=closed` (`shadow_end ms=3000`)/
  `PDA_SHADOW_DONE`; tick reject=0, conflict/timeout=0, 0 ошибок Lua/AOB/ACCESS/
  Crash, `PDA_DIAG` 16, metrics 20 (WS max 20 872 МБ, private max 14 928 МБ),
  окружение/test3 восстановлены (`PreExistingRestored=true`). **OFF-034
  D04-дельта-ревизия `3aca70d..cc53fc7`** (Qwen4 Max, отдельный агент/вендор; Muse Ember 1.1
  недоступна в регионе) — **PASS WITH CONDITIONS**, новых P0/P1/P2 нет;
  P3 R-07/R-08/R-09 зарегистрированы как **PDAR-027/028/029** (OPEN, план до
  стабильного релиза). Условия: принятие отчёта владельцем, целевые игровые
  сценарии (D0+смена мира, `PDA_SHADOW_SKIP real_open` prewindow,
  respawn/смена контроллера, GOG ASI), внешние ворота (Steam/матрица/soak/
  производительность) не заменены. Ревизия не разрешает релиз. Баллы 79/100
  без изменений; Alpha 2 не публиковался.

## Обновление итерации 29 (2026-12-25): PDAR-022/023 CLOSED после проверки критериев

- **PDAR-022 (Issue #5) CLOSED**, **PDAR-023 (Issue #6) CLOSED** по итогам
  проверки критериев на Alpha 3 `643ab12`: host/CI green, D0 idle/смена
  мира, GOG visible prewindow skip/AUTO_SKIP, Steam ASI cycle, матрица 16/16
  и 2ч+ soak; ограничения покрытия зафиксированы в реестре (D0 `scan=0`/CPU
  worker не измерялись; Steam prewindow отдельно не запускался). G-208f,
  G-209b/c, G-211a–p, G-212a сохраняют силу evidence; статусы регистра
  обновлены. Runtime `643ab12`, баллы 81/100 без изменений; stable/Nexus не
  одобрены.
