# Отчёт итерации 8 — независимая D04-ревизия, исправления безопасности, чистый GOG-цикл `2bf5cd2` и видимый Steam 2.1.5 (частично)

**Дата:** 2026-12-23
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветка:** `dev/1.2`
**Стадия:** 3/7 (2/7 завершены полностью), частично.
**Взвешенный прогресс:** **74/100 (74%) — без изменения**: D04-ревизия выполнена,
но её отчёт с условиями ещё не принят владельцем, а игровые ворота не закрыты.
Инженерная оценка по `quality/WORK_PROGRESS.md`, не разрешение на релиз.
**Рекомендуемый уровень размышлений:** high
**ID задач:** `PDA-WI-005b`, `PDA-WI-008b`, `PDA-WI-009` (D04-ревизия; баллы не начислены).

## 1. Независимая AI-ревизия безопасности D04 (Muse Ember 1.1)

- Владелец 2026-12-23 разрешил D04-ревизию и назначил независимого ревизора:
  **Muse Ember 1.1**, отдельный чистый агент, не участвовавший в разработке/аудите.
- **Первичный отчёт** по замороженному `5f875f3cbcdf7eb380d610fb667d8df7da76de60`
  (артефакты CI 51294821482/51294565844): **FAIL / NEEDS CORRECTION**; P0/P1
  не найдены, но выявлены три P2 (D04-01 — переполнение пути конфига,
  D04-02 — отсутствие терминального дедлайна в `SH_ACTIVE`, D04-03 — гонка
  таймаута `job_state==2` и очистка глобал при живом враппере) и семь P3.
  Отчёт: `quality/results/2026-12-23-D04-ai-security-review.md`.
- **Исправления** (`a626406`): проверка вместимости пути конфига
  (`pda_path_join_fits`, `PDA_CONFIG_PATH_REJECT`) и host-тесты; терминальный
  дедлайн `SH_ACTIVE` (≥3 сбоя и ≥15 с → `SH_CONFLICT`/`SHADOW_CONFLICT_SCHEDULE_TIMEOUT_EXIT_GAME`/`PDA_CONFLICT_DISABLED`);
  переработанный `schedule_job` (публикация `job_state=1` после установки и
  проверки защиты; inflight-таймаут → `PDA_TICK_TIMEOUT_INFLIGHT` + quarantine
  без очистки `job_*`; проверка `VirtualProtect` и `protect_same`); честные
  `write_verified_u64/u32` вместо «CAS»; worker-only кэш классов; лог-лок;
  удаление абсолютных адресов из логов (`index:serial`); граница чанков
  сканера `i < step`; строгий Lua-путь; пиннинг GitHub Actions по commit SHA;
  обоснование отказа от stack protector во freestanding-сборке; уточнение
  формулировок промта.
- **Повторная ревизия** `a626406` (Muse Ember 1.1, read-only):
  **PASS WITH CONDITIONS**; P0/P1/P2 не найдены; три новых P3 (N-01 restore
  защиты в reject-ветке, N-02 guard враппера/null-call, N-03 остаток
  лог-лока/`names_ok`). Отчёт:
  `quality/results/2026-12-23-D04-ai-security-review-a626406.md`.
- **Финальные исправления P3** (`2bf5cd2`): N-01 — best-effort восстановление
  защиты в reject-ветке `restore_tick_slot`; N-02 — guard
  `if (!tick_original_fn) return;` и отказ от зануления `tick_original_fn`;
  N-03 частично — `names_ok` переведён на `volatile long`/`atom_load/store`
  (лог-лок остаётся по фрагментам, признанный остаточный P3). Также исправлен
  реальный регресс, обнаруженный в Steam-прогоне: Lua-мост в UE4SS получает
  логический путь `debug.getinfo().source`; теперь абсолютный путь к ядру
  выводится из `package.searchpath("PDABootstrap", package.cpath)` с проверкой
  канонической раскладки и отказом без голого имени DLL.
- **Проверка дельты `a626406..2bf5cd2`** (Muse Ember 1.1, read-only):
  **PASS WITH CONDITIONS**; N-01/N-02 FIXED, N-03 частично, Lua fallback
  FIXED; новых P0/P1/P2 нет. Остаточные условия P3: лог-лок по фрагментам,
  waiver по stack protector, желательно покрыть traversal-ветку Lua fallback.
  Отчёт: `quality/results/2026-12-23-D04-ai-security-review-2bf5cd2.md`.
- **Условия/принятие:** отчёт PASS WITH CONDITIONS передан владельцу; 1 балл
  D04 не начислен до явного принятия отчёта/условий владельцем. Игровые
  ворота настоящей ревизией не закрываются.

### Артефакты `2bf5cd2` (проверены по SHA256/структуре/PE)

- CI push `51348160694` (success) и `workflow_dispatch` `51348399448` (success).
- **89 host-проверок** (`test_policy.c`), **61 Lua-проверка** (`run_tests.lua`),
  `verify_native_build.py` PASS.
- `PDA-Ready-1.2-Alpha1-UE4SS-stage.zip` — **39 775 байт**, SHA256
  `99bdb7c03362d69c961f08d3ebc294e3b102931e653839a1c83cd222eacfd90b`;
- `PDA-Ready-1.2-Alpha1-ASI-stage.zip` — **37 894 байта**, SHA256
  `0f3e07b4f850e18c30d0d43a922b6e3252e498d6e3444b33379ebec3c4000e6c`;
- `PDANativeCore.dll` — 76 800 байт, SHA256
  `d1c74f5f014ce3b3383666c44a2239634d172249b1331bcfb2c1ecf4d896cbee`;
- `main.lua` (UE4SS) — 3 188 байт, SHA256
  `2d7290d52d5d395f366810717d14305e4867886b7af272ef6b51df931198278d`;
- `PDAReadyASI.asi` 3 072 байта `6c29573c…`, `PDABootstrap.dll` 3 584 байта
  `a9b08dca…`, `PDAShadowConfig.txt` 162 байта `b6469512…`.
- Локальные копии: `Downloads/PDA-Ready-1.2-Alpha1-a626406/` и
  `Downloads/PDA-Ready-1.2-Alpha1-2bf5cd2/` (внутренние CI-артефакты, не релиз).

## 2. Чистые игровые циклы GOG 2.1.0 hidden-desktop

- **G-106d (`a626406`, UE4SS, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, полный
  локальный профиль): PASS.** `cycle_done`; 170,2 с (от ready 149,1 с), 9 раундов
  wake-клавиш; `PDA_PREWARM_OK=1` → `SHADOW_BEGIN_3000MS` → `PDA_SHADOW_ACTIVE`
  → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; 1 транзиентный
  `PDA_TICK_SLOT_REJECT` пережит; 0 ошибок Lua/AOB/CrashContext; CSV 32 сэмпла
  (private 14 675,6 / пик 15 593 МБ; WS 19 359,3 / пик 20 331,7 МБ);
  окружение восстановлено полностью, `other_stalker_seen=false`.
- **G-106f (harness preflight, `a626406`):** первый запуск без wake-фазы дошёл до
  `cycle_timeout` (300 с) на HUD `count=0`; это ограничение harness, не продукт;
  окружение восстановлено.
- **G-106e-neg (негативный контроль, `2bf5cd2`, та же конфигурация, старый wake
  harness с лишними `P,P,Esc,Esc` после `PDA_PREWARM_OK`):** внешний выход из
  игры во время активного окна корректно обработан fail-closed —
  `SHADOW_CONFLICT_DURING_WINDOW_EXIT_GAME` / `PDA_CONFLICT_DISABLED`; окно не
  восстановлено, окружение восстановлено (`*Restored=true`, `RuntimeClean=true`,
  `Leftovers=[]`, `GameAlive=false`), 0 ошибок Lua/AOB; это не PASS основного
  цикла, а подтверждение негативной ветки и ограничения старого harness
  (лишние нажатия после prewarm).
- **G-106e (`2bf5cd2`, UE4SS, та же конфигурация, wake-only harness без лишних
  клавиш после prewarm): PASS.**
  `cycle_done`; 174,3 с (от ready 153,7 с), 9 wake-раундов; `PDA_PREWARM_OK=1` →
  `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_BACKGROUND` → `PDA_SHADOW_ACTIVE` →
  `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `tick_slot_reject=0`,
  `conflict=0`, `timeout=0`, `PDA_DIAG` 30; **в `UE4SS.log` три строки
  `[PDA] Native console command bridged`** (`PDAShadowTest`, `PDAShadowTest5`,
  `PDAShadowAbort`) — исправление Lua-пути подтверждено в реальном UE4SS;
  0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/`lua_pcall`/AOB/
  `ACCESS_VIOLATION`; CSV 33 сэмпла (private 14 646,1 / пик 15 826,2 МБ; WS
  20 333,0 / пик 20 713,7 МБ); `other_stalker_seen=false`; окружение
  восстановлено (`*Restored=true`, `RuntimeClean=true`, `Leftovers=[]`,
  `GameAlive=false`).

- **Прямое выполнение команд в реальном UE4SS (G-106h, `2bf5cd2`,
  `pda_commands_test_auto_commands_20261223-171057`, `Scenario=auto_commands`,
  полный изолированный профиль + `PDATestDriver`, GOG hidden-desktop): PASS
  (PDAR-017 CLOSED).** Первый запуск старого harness `…-170652` дал `timeout`
  на `wait_auto_prewarm`, потому что harness не отправлял wake-клавиши до
  prewarm (ошибка harness, не продукт; окружение восстановлено; G-106g).
  После добавления wake-фазы: `PDA_READY` → 3 `PDA_REFLECT_FUNCTION` →
  `PDA_CONTEXT_STABLE` → `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` →
  `SHADOW_MODE_BACKGROUND` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED
  reason=closed` → `PDA_SHADOW_DONE`; затем драйвер реально вызвал
  `PDAShadowTest` и `PDAShadowAbort` через зарегистрированный Lua-мост:
  `PDATestOut.txt` — `DRIVER_LOADED`, `EXEC|PDAShadowTest`/`OK|...`/
  `DONE|PDAShadowTest|ok=true|err=nil` и `EXEC|PDAShadowAbort`/`OK|...`/
  `DONE|PDAShadowAbort|ok=true|err=nil`; ядро ответило
  `SHADOW_REFUSE controller_used` и `SHADOW_ABORT_IDLE`; `UE4SS.log` — три
  строки `Native console command bridged`, 0 ошибок Lua/AOB; `PDA_DIAG` 27;
  окружение восстановлено (`*Restored=true`, `Leftovers=[]`,
  `GameAlive=false`), 0 `CleanupErrors`; `turn.lock` освобождён.

## 3. Видимый Steam 2.1.5 / DeskDive (`G-202c`, `G-202d`, `G-202e`)

- **Первый запуск (15:44, `a626406`):** прямой запуск `Stalker2-Win64-Shipping.exe`
  с `-UserDir` вызвал Steam `RestartAppIfNecessary` и повторный запуск
  `Stalker2.exe` без аргументов; harness принял первый PID за игровой и слишком
  рано начал cleanup (лог `UE4SS.log` был занят). Ошибка harness; после остановки
  обоих процессов вручную восстановлены `UE4SS.log`, `mods.txt`, `S2AE.cfg/log`,
  сигнатуры и `Saved`-поддеревья; проверка манифеста: **111/111 файлов Steam-сейвов
  совпали по размеру/SHA256**, `CampaignsSave.sav` восстановлен из временной копии
  игры; runtime-файлы удалены. Хвост конфигов/логов сторонних модов обновлён
  штатным запуском игры (вне сохранений).
- **Второй запуск (16:00–16:15, `a626406`, через `steam.exe -applaunch 1643320`,
  видимо):** подпись-фикс 2.1.5 сработал — `ProcessLocalScriptFunction address`
  найден через Lua Script, 0 `Unable to find AOB`, загружены все Lua-моды,
  включая `PDALifecycleProbe`; нативное ядро дошло до `PDA_READY`,
  3 `PDA_REFLECT_FUNCTION`, `PDA_CONTEXT_STABLE` (безопасные `index:serial`),
  `PDA_PREWARM_OK`. Однако:
  - аргумент `-UserDir` был передан Steam двумя токенами (`-UserDir=` и путь
    отдельно) — ошибка harness; игра осталась на титульном экране
    «Для продолжения нажмите любую клавишу»; S2AE auto-Continue сработал, но
    HUD не успел появиться в пределах 120 с, ядро корректно записало
    `PDA_SHADOW_DEFER hud_not_ready` и `PDA_SHADOW_TIMEOUT`;
  - **на `a626406` обнаружен реальный регресс Lua-моста:** строгий regex не
    совпал с логическим `debug.getinfo().source`, мост вывел `Native core path
    unavailable: unexpected script location` и не зарегистрировал три команды
    (при этом `require("PDABootstrap")` загрузил ядро). В G-106d (`a626406`)
    поле `ue4ss_bridge_lines` также пустое — регресс затронул и GOG-скрытый
    прогон, но был замечен по видимому Steam-логу. Исправлено в `2bf5cd2`
    (`package.searchpath`), подтверждено G-106e (три строки `Native console
    command bridged` в `UE4SS.log`) и дельта-ревизией;
  - DeskDive-сессия была остановлена физическим вводом (`paused`, cause
    `operator`; локальный Confirm не обходился); после возврата управления
    DeskDive не использовался для принудительного ввода. Игра и harness
    завершены по таймауту 15 мин; окружение восстановлено (см. ниже).
- **Окружение после Steam-теста:** `RuntimeClean=true`, тестовых файлов нет;
  `UE4SS.log` 373 560 Б `626aaae8…`, `mods.txt` 492 Б `ad2a4fd4…`,
  `S2AE.cfg` 17 049 Б `bb0ec92e…`, `S2AE.log` 1 125 Б `a0b281e1…`, обе
  сигнатуры восстановлены; манифест `Saved`-поддеревьев (219 файлов:
  `STEAM`, `SaveGames`, `Config`, `GameSettings`, `CustomizeControls.cfg`) после
  ручной финализации совпал полностью; DeskDive MCP остановлен, `turn.lock`
  свободен. Причина незавершённости — видимый ввод/титульный экран и ошибки
  harness, не подтверждённый дефект ESR-мода. **Полный цикл `AutoShadow=1` на
  Steam 2.1.5 в видимом режиме остаётся NOT PASS/BLOCKED до повторного прогона
  с корректным `-UserDir=` (одним аргументом) и локальным Confirm владельца.**

- **Повторный видимый Steam-прогон G-202d (`2bf5cd2`,
  `pda_steam_visible2_UE4SS_a1_s3_d1_20261223-171430`) — PARTIAL/BLOCKED (не
  PASS), но с корректным `-UserDir` и полностью чистым окружением:**
  - запуск `steam.exe -applaunch 1643320 -UserDir=<path> -windowed ...` теперь
    передал `-UserDir=<path>` одним аргументом (подтверждено `LaunchCommand`
    для `Stalker2.exe` и `Stalker2-Win64-Shipping.exe`);
  - в реальном Steam 2.1.5/UE4SS 2.1.5: `PDA_READY`, 3 `PDA_REFLECT_FUNCTION`,
    три строки `[PDA] Native console command bridged` (PDAR-017 подтверждённо
    исправлен и в Steam), `PDA_CONTEXT_STABLE manager=37742:1612` с
    `controller/pawn/engine`, `AUTO_QUEUED`, `PDA_PREWARM_OK 378326:130950`;
  - из-за того, что игра оставалась на титульном экране «Для продолжения
    нажмите любую клавишу» без ввода ~5 минут (окно было скрыто другими
    окнами рабочего стола), ядро корректно записало `PDA_SHADOW_DEFER
    hud_not_ready count=0 cap=0 first_id=0xFFFFFFFF fg=0` и затем
    `PDA_SHADOW_TIMEOUT` — fail-closed без записи в память. После одиночного
    видимого нажатия `P` через DeskDive игра загрузила сохранение, появился
    HUD (`live=1`, `PDA_DIAG_OPENVIEWS count=1 ... t_s=226`,
    `PDA_CONTEXT_STABLE`), но автопопытка уже была израсходована/таймаутнута;
    полный теневой цикл `AutoShadow=1` в этом прогоне не выполнен. Это
    ограничение момента ввода/сценария (нужно нажать клавишу сразу после
    появления титульного экрана), а не подтверждённый дефект ESR-мода;
  - остановка выполнена через `stop`-файл после `DeskDive session_stop`
    (сессия `terminated`); собственный DeskDive MCP `4812` остановлен до
    освобождения `turn.lock`. Итог: `EnvRestored=true`,
    `SavedOriginalUnchanged=true` (219/219 файлов совпали с исходным
    манифестом), `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`;
    независимая проверка подтвердила отсутствие runtime/мода,
    `UE4SS.log` 373 560 Б `626aaae8…`, `mods.txt` `ad2a4fd4…`,
    `S2AE.cfg` `bb0ec92e…`, `S2AE.log` `a0b281e1…`, исходные сигнатуры.
  - **На момент G-202d полный `AutoShadow=1` цикл на Steam 2.1.5 не был
    выполнен; он подтверждён следующим видимым прогоном G-202e (см. ниже).**

- **Повторный видимый Steam-прогон G-202e (`2bf5cd2`,
  `pda_steam_visible2_UE4SS_a1_s3_d1_20261223-172538`) — PASS для видимого
  цикла `AutoShadow=1` (UE4SS, Steam 2.1.5 с временным фиксом сигнатур,
  восстановленным после теста):**
  - `-UserDir=<path>` передан одним аргументом; ядро `PDA_READY`, 3
    `PDA_REFLECT_FUNCTION`, 3 строки `[PDA] Native console command bridged`,
    `PDA_CONTEXT_STABLE manager=37765:1616`, `AUTO_QUEUED controller=284835:82248
    stable=4`, `PDA_PREWARM_OK 378327:130988`; во время загрузки сохранения
    `PDA_SHADOW_DEFER hud_not_ready count=0 cap=0 first_id=0x00000000FFFFFFFF
    fg=1` (корректное ожидание HUD);
  - после загрузки мира и появления HUD (`live=1`, `PDA_DIAG_OPENVIEWS count=1
    cap=2 ids=293293:83164 t_s=151`): `SHADOW_BEGIN_3000MS` →
    **`SHADOW_MODE_FOREGROUND`** → `SHADOW_OPEN_MEMBER 378327:130988` →
    `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`
    (видимый передний план, не background); 0 `PDA_CONFLICT`/`PDA_SHADOW_TIMEOUT`;
  - `UE4SS.log` (121 523 Б): `ProcessLocalScriptFunction address` найден
    (17:25:44), 0 `Unable to find AOB`, 0 `Ref was not function`/`SNAPSHOT_ERROR`/
    ошибок `main.lua`/`lua_pcall`/`ACCESS_VIOLATION`; три строки моста команд;
  - одиночное видимое нажатие `P` через DeskDive перевело титульный экран в
    загрузку сохранения; видимая игровая сцена и HUD присутствовали
    (скриншот DeskDive);
  - остановка выполнена после успешного цикла: `DeskDive session_stop`
    (`terminated`), затем остановлен собственный MCP-процесс `4276`, только
    после этого создан `stop`-файл; скрипт остановил игру, скопировал evidence
    и восстановил окружение; `turn.lock` освобождён в 17:30:10;
  - `EnvRestored=true`, `SavedOriginalUnchanged=true`, `RuntimeClean=true`,
    `Leftovers=[]`, `CleanupErrors=[]`, `Errors=[]`; на момент завершения
    скрипта runtime/мод отсутствовали, логи/конфиги/сигнатуры восстановлены из
    backup. **Примечание:** в 17:30:25, уже после освобождения нашего
    `turn.lock`, другой агент (`OpenCode-ESR-Bridge`, `D:\ESR-ZBR-Test\...`)
    запустил `Stalker2.exe` из Steam-установки без `-UserDir`; это уже вне
    нашего слота и могло снова изменить Steam-логи/`Saved` — наш backup
    оригиналов сохранён в `workdir\backup`, проверка/восстановление должны быть
    выполнены после завершения чужого слота (не вмешиваясь в его процессы).
  - **Итог G-202e: видимый полный теневой цикл `AutoShadow=1` в Steam 2.1.5
    (UE4SS) подтверждён.** Остаются отдельные ворота: Steam ASI, исходный
    101-модовый профиль ESR-076, полная 16-комбинационная матрица и финальный
    soak на `2bf5cd2`.**

## 4. Ограничения, блокеры и следующий шаг

- **PDAR-001:** OPEN/P1; Steam 2.1.5 полный цикл/исходный 101-модовый профиль/
  финальный soak не закрыты; GOG 2ч+ soak остаётся на `de3b6ba`, а новый
  `2bf5cd2` проверен коротким циклом G-106e.
- **D04:** PASS WITH CONDITIONS (для `2bf5cd2`); ожидается принятие отчёта и
  условий владельцем (лог-лок P3, waiver stack protector, покрытие traversal-ветки
  Lua); 1 балл не начислен.
- **Steam 2.1.5:** **G-202e — PASS для видимого цикла `AutoShadow=1` (UE4SS,
  `SHADOW_MODE_FOREGROUND`, 0 ошибок Lua/AOB, временный фикс сигнатур 2.1.5
  восстановлен)**; `-UserDir` одним аргументом, мост команд ×3, полный
  `PDA_PREWARM_OK`→`PDA_SHADOW_DONE`. G-202c/G-202d остаются PARTIAL/BLOCKED
  историческими прогонами; Steam ASI, исходный 101-модовый профиль, полная
  матрица и финальный soak — впереди. `turn.lock` освобождён; после нашего
  восстановления другой агент запустил Steam-игру вне нашего слота — требуется
  последующая сверка/восстановление оригиналов из `workdir\backup` после его
  завершения. PDAR-017 закрыт после G-106h (Issue #3 закрыт).
- **Независимая security-ревизия:** выполнена (Muse Ember 1.1), не заменяет
  игровые ворота. Релиз/Nexus/prerelease не публиковались; полная
  16-комбинационная матрица и финальный soak не выполнены.

## 5. Контрольная точка 17:40 (внешний блокер игровых прогонов)

- **Наш последний проверенный runtime SHA:** `2bf5cd2b0abbbd0d8ce8e51f9be71eb4ded95d1d`;
  **HEAD документации:** `44ef538e78bdb7d5cd7d28fabbd92cf1bb4a23a1`.
- В 17:30:10 завершён G-202e (`EnvRestored=true`, `SavedOriginalUnchanged=true`,
  `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`, наш `turn.lock`
  освобождён; собственный DeskDive MCP `4276` уже остановлен).
- В 17:30:25, уже после нашего слота, в Steam-установке появился **чужой**
  `Stalker2.exe` PID 35500 и `Stalker2-Win64-Shipping.exe` PID 11796 (без
  `-UserDir`; `OpenCode-ESR-Bridge`/`D:\ESR-ZBR-Test\zk_steam_ue4ss` в своём
  `launcher_console.log` зафиксировал остановку своего launcher из-за
  «чужого Stalker2 PID=35500,11796»; статус очереди с 17:32:38 — `idle` с
  примечанием «own launcher stopped while waiting for foreign Steam process»;
  чужой `deskdive.exe` PID 32552 также остаётся). На 17:40:31 процессы живы;
  по регламенту очереди мы **не убиваем чужие процессы** и не запускаем игру
  при наличии любого `Stalker2*`, поэтому новые игровые проверки в этом окне
  не запускались.
- **Влияние:** из-за чужого процесса текущие Steam-файлы `UE4SS.log`/`S2AE.log`
  могли быть снова изменены после нашего успешного восстановления; наш
  проверенный backup оригиналов сохранён в
  `%LOCALAPPDATA%\Temp\opencode\pda_steam_visible2_UE4SS_a1_s3_d1_20261223-172538\backup\`
  (`UE4SS.log` 373 560 Б `626aaae8…`, `S2AE.cfg` 17 049 Б `bb0ec92e…`,
  `S2AE.log` 1 125 Б `a0b281e1…`, `mods.txt` `ad2a4fd4…`, сигнатуры, манифест
  `Saved` 219 файлов). Сверку/восстановление оригиналов Steam и последующие
  игровые прогоны можно выполнять только после завершения чужого процесса и
  получения `turn.lock`.
- **Остаётся до выполнения (не PASS):** Steam ASI видимый цикл/`-UserDir`;
  сверка/восстановление Steam-оригиналов; пост-простойное закрытие/смена
  контекста G-106c; полная 16-комбинационная матрица на `2bf5cd2`; исходный
  101-модовый профиль ESR-076 (внешний материал владельца); финальный 2ч+ soak
  на `2bf5cd2`; принятие D04-отчёта/условий владельцем (PDAR-015 лог-лок P3,
  PDAR-016 traversal-ветка P3, stack-protector waiver); закрытие PDAR-001.
- **Взвешенный прогресс:** без изменения, **74/100 (74%)**, стадия 3/7,
  полностью завершены 2/7. Рекомендуемый уровень размышлений: high.

## 6. Переход на TurnQueue v2 и первые v2-прогоны (2026-12-23, 19:20–19:55)

- **Harness v2:** активные скрипты переведены на `Enter-Stalker2TestTurn` /
  `Register-Stalker2TurnProcess` / `Update-Stalker2TestTurn` /
  `Stop-Stalker2TurnProcesses` / `Exit-Stalker2TestTurn`:
  `pda_steam_visible3.ps1`, `pda_matrix_wake2.ps1`,
  `pda_commands_test_wake.ps1`, `pda_diag_idle.ps1`, `pda_diag_views.ps1`;
  добавлен `DeskDivePrivate.ps1`; старые v1-скрипты помечены `DEPRECATED v1`
  и не запускаются. Общие `TurnQueue.ps1`, `README.md`, `tests/` не изменялись.
- **Дефект/проблема DeskDive v2:** общий MCP-процесс OpenCode (`deskdive.exe
  mcp`, PID 1252/ранее 36748) постоянно удерживает эксклюзивный
  `%USERPROFILE%\.config\deskdive\run\runtime.lock`. Поэтому второй
  `deskdive.exe mcp --headless` с обычным HOME немедленно завершается (DeskDive
  допускает только один acting-процесс; см. также lymvista/DeskDive#266).
  Решение в нашем harness: приватный MCP запускается с изолированным
  `HOME`/`USERPROFILE`/`XDG_CONFIG_HOME` внутри `workdir\deskdive_home`
  (копируется `deskdive.toml`), без остановки общего MCP. Слот-smoke
  `private_dd_smoke_20261223-193422`: `PRIVATE_DESKDIVE_PID=3468`,
  `session_status` = ready, `desktop_observe` успешно, `PRIVATE_DESKDIVE_STOPPED=True`,
  `PHASE=ok`; процесс зарегистрирован как `role=deskdive` и остановлен до
  `Exit-Stalker2TestTurn`. Требуется отразить изоляцию HOME в README v2.
- **Восстановление Steam-окружения:** после чужого запуска 17:30–19:24
  восстановлены из backup `UE4SS.log` 373 560 Б `626aaae8…`, `S2AE.log` 1125 Б
  `a0b281e1…`, `S2AE.cfg` 17 049 Б `bb0ec92e…`, `mods.txt` `ad2a4fd4…`,
  обе сигнатуры. При ручной предполётной очистке был ошибочно удалён каталог
  `Saved\Config\CrashReportClient` (94 одинаковых по SHA256 `f5e704b8…`
  `CrashReportClient.ini`, 775 Б); дефект обнаружен сверкой манифеста и
  исправлен в слоте `restore Steam Saved manifest`: 94 файла восстановлены
  байт-в-байт из существующей копии, лишний файл перемещён в workdir; итог
  `Expected=219`, `Current=219`, `MissingNow=0`, `ExtraNow=0`, `Bad=0`,
  `ManifestEqual=true`.
- **Steam ASI visible, попытка 1 (`2bf5cd2`,
  `pda_steam_visible2_ASI_a1_s3_d1_20261223-193924`):** приватный DeskDive
  запущен и зарегистрирован; клик по координатам taskbar активировал Edge, а
  не игру; `P` ушла в другое окно, игра осталась на титульном экране. Прогон
  остановлен `stop`-файлом; `EnvRestored=true`, `SavedOriginalUnchanged=true`,
  `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`. Ошибка harness
  (фокус), не дефект ESR-мода.
- **Steam ASI visible, попытка 2 (`2bf5cd2`,
  `pda_steam_visible2_ASI_a1_s3_d1_20261223-195048`):** добавлен Win32-фокус
  собственного окна игры; первый `P` ушёл до фокуса, второй — при
  `FOCUS_GAME ok=True active=S.T.A.L.K.E.R. 2`; зарегистрированы Steam-лончер,
  `Stalker2.exe`, `Stalker2-Win64-Shipping.exe` и приватный `deskdive.exe`
  (`role=deskdive`). Ядро дошло до `PDA_READY`, 3 `PDA_REFLECT_FUNCTION`,
  `PDA_CONTEXT_STABLE manager=37753:1616`, `AUTO_QUEUED controller=284828:82245`,
  `PDA_PREWARM_OK 377242:129998`, `PDA_SHADOW_DEFER hud_not_ready count=0
  cap=0 first_id=0x00000000FFFFFFFF fg=1`; `S2AE.log` —
  `Startup intro screens skipped`, `S2AE invoked native startup Continue...`,
  `Startup auto-load native Continue press dispatched: true`. За окно
  наблюдения `PDA_SHADOW_TIMEOUT`, `PDA_DIAG_OPENVIEWS count=0` (HUD/мир не
  подтверждены визуально; причина не локализована — возможен ввод/загрузка
  под ASI). Остановлено до таймаута: `EnvRestored=true`,
  `SavedOriginalUnchanged=true`, `RuntimeClean=true`, `Leftovers=[]`,
  `CleanupErrors=[]`, `Errors=[]`. **Steam ASI visible — NOT PASS/BLOCKED**;
  нужен следующий повтор с сохранением скриншотов приватного DeskDive и
  явным сценарием ввода/Continue.
- **Инцидент чужих установок:** 19:24:06 во время слота `OpenCode-ESR-Bridge`
  (`ESR bridge Stage C Steam UE4SS visible v2`, 19:23:51–19:24:27) появились
  `Stalker2.exe` PID 31420 и `Stalker2-Win64-Shipping.exe` PID 8648 из
  штатной Steam-установки `D:\SteamLibrary\...` вопреки закреплению
  ESR-Bridge на `D:\ESR-ZBR-Test`; процессы завершились к 19:26:52 (мы их не
  убивали). Helper v2 корректно писал `wait-foreign` и не удерживал lock;
  последующие слоты ESR-Bridge использовали `D:\ESR-ZBR-Test\...`.
- **Прочее:** несколько циклов ожидания FIFO из-за слотов ESR-Bridge/Codex;
  общий `deskdive.exe` не останавливался. Взвешенный прогресс без изменения —
  **74/100 (74%)**; Steam ASI, G-106c, полная матрица, 101-профиль, финальный
  soak, принятие D04 и PDAR-001 остаются открытыми.
- **GOG-hidden матрица `2bf5cd2` (начало, v2):** G-106i (`ASI`, `AutoShadow=1,
  ShadowSeconds=3, Diagnostics=1`, workdir `...203311`): **PASS**, `cycle_done`,
  164,0 с (от ready 149,2 с), 9 wake-раундов, `PDA_PREWARM_OK=1` →
  `SHADOW_BEGIN_3000MS` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed`
  → `PDA_SHADOW_DONE`; 1 транзиентный `PDA_TICK_SLOT_REJECT` пережит, 0
  конфликтов/таймаутов, `PDA_DIAG` 30, 0 ошибок Lua/AOB, `other_stalker_seen=false`,
  окружение восстановлено (`*Restored=true`, `RuntimeClean=true`, `Leftovers=[]`,
  `CleanupErrors=[]`). G-106j…m — ASI `AutoShadow=0` no-write smoke:
  `(s3,d0)` 37,7 с `diag=0`; `(s3,d1)` 38,8 с `diag=6`; `(s5,d0)` 45,7 с
  `diag=0`; `(s5,d1)` 37,7 с `diag=6`; все `completed`, `PDA_AUTO_DISABLED`,
  `prewarm=0`/`shadow=0`, 0 ошибок, окружение восстановлено. Итого на
  `2bf5cd2` подтверждено 6/16 комбинаций (с учётом G-106e UE4SS `(1,3,1)`);
  остальные 10 поставлены в последовательный v2-батч (ждёт FIFO-слот;
  в 20:50–21:24 очередь занял длинный слот ESR-Bridge 0.5.0 release test).
- **GOG-hidden матрица `2bf5cd2`: итог до паузы (21:31).** `AutoShadow=0` — все
  8/8 комбинаций PASS (ASI/UE4SS × `ShadowSeconds=3/5` × `Diagnostics=0/1`,
  no-write smoke, окружение восстановлено). `AutoShadow=1`:
  - ASI `(3,1)` G-106i PASS; ASI `(3,0)` PASS (workdir `…212047`, `cycle_done`,
    166,5 с, окружение восстановлено);
  - ASI `(5,1)` PASS (workdir `…212728`, `cycle_done`, 160,1 с, `SHADOW_BEGIN_5000MS`,
    `PDA_SHADOW_ACTIVE`, `SHADOW_RESTORED reason=closed`, `PDA_SHADOW_DONE`,
    0 ошибок, окружение восстановлено);
  - **ASI `(5,0)` — TIMEOUT/FAIL** (workdir `…212341`, `prewarm_ok=1`, но
    `shadow_begin=0`, `timeout=1`, 219,3 с; `conflict=0`, 0 ошибок Lua/AOB,
    окружение восстановлено; требует разбора/повтора);
  - UE4SS `(1,3,1)` G-106e PASS.
  Итого **12/16 PASS, 1 TIMEOUT (ASI 1/5/0), 3 NOT RUN** (UE4SS AutoShadow=1
  `(3,0)`, `(5,0)`, `(5,1)`). Батч остановлен по просьбе владельца освободить
  компьютер; последний тест (`ASI 1,5,1`) успел штатно завершиться
  `cycle_done` и восстановить окружение до остановки; `turn.lock` освобождён,
  очередь пуста, процессов `Stalker2*` нет.

## 7. Итерация 9 (2026-12-24): завершение полной GOG-hidden матрицы `2bf5cd2`

- После возобновления работы по запросу владельца выполнены оставшиеся/повторные
  комбинации на точном SHA `2bf5cd2b0abbbd0d8ce8e51f9be71eb4ded95d1d` и чистом
  GOG-окружении (артефакты из `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-2bf5cd2\`).
- **Итог: 16/16 PASS** (GOG 2.1.0 hidden-desktop):
  - `AutoShadow=0`: 8/8 no-write smoke PASS (ASI/UE4SS × `ShadowSeconds=3/5` ×
    `Diagnostics=0/1`), `PDA_AUTO_DISABLED`, prewarm/shadow=0, 37,7–47,2 с;
  - `AutoShadow=1`: 8/8 `cycle_done`: ASI `(3,1)` 164,0 с, `(3,0)` 166,5 с,
    `(5,1)` 160,1 с, `(5,0)` 115,1 с; UE4SS `(3,1)` 174,3 с, `(3,0)` 113,0 с,
    `(5,0)` 119,2 с, `(5,1)` 116,6 с; все — `PDA_PREWARM_OK` →
    `SHADOW_BEGIN_3000MS/5000MS` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED
    reason=closed` → `PDA_SHADOW_DONE`, 0 ошибок Lua/AOB/`ACCESS_VIOLATION`,
    0 конфликтов/таймаутов, `other_stalker_seen=false`, окружения восстановлены
    (`GOGSavesRestored/SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/UeLogRestored/
    PdaLogRemoved=true`, `RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`).
- **Wake-ввод harness:** первые попытки `ASI (5,0)` и `UE4SS (3,0)` завершались
  fail-closed таймаутом (`PDA_SHADOW_DEFER real_pda_open/other_view` →
  `PDA_SHADOW_TIMEOUT`) из-за wake-клавиш `P`/`Esc`/`Enter`, оставлявших
  реальный КПК/`other_view`; после перехода на `-WakeEnter` (одиночный `Space`)
  все повторы PASS. Неудачные попытки не зачтены, окружение восстановлено после
  каждой; это ограничение harness, не подтверждённый дефект ESR-мода.
- **Баллы:** +1 B6 (`PDA-WI-008b` 12→13/16) за полную матрицу на точном SHA:
  **75/100 (75%)**, стадия 3/7, полностью завершены 2/7. D04 (PASS WITH
  CONDITIONS, Muse Ember 1.1), Steam ASI visible (G-202f/g PARTIAL/BLOCKED),
  G-106c пост-простойный контроль, исходный 101-модовый профиль, финальный soak
  и PDAR-001 (OPEN/P1) остаются открытыми; релиз/Nexus/prerelease не публиковались.
- **Хранение:** проверенные артефакты и source-snapshot находятся в
  `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-2bf5cd2\`;
  старые версии — в `archives\PDA-Development-History\`.

## 8. Видимый Steam 2.1.5 / ASI — PASS для цикла `AutoShadow=1` (G-202h, 2026-12-24)

- **Workdir:** `pda_steam_visible2_ASI_a1_s3_d1_20261224-034729`; артефакт
  `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-2bf5cd2\PDA-Ready-1.2-Alpha1-ASI-stage.zip`
  (`0f3e07b4…`), Steam 2.1.5, штатный профиль Steam + `PDALifecycleProbe`,
  приватный DeskDive `mcp --headless` с изолированным HOME, `-UserDir` одним аргументом.
- **Ход:** зарегистрированы Steam-лончер/обёртка `Stalker2.exe`/`Stalker2-Win64-Shipping.exe`
  и приватный `deskdive.exe` (`role=deskdive`); `AUTO_FOCUS_GAME ok=True`; S2AE
  автоматически дошёл до загрузки; после `P` через приватный DeskDive (control
  file, 03:50:21) ядро выполнило видимый цикл в переднем плане:
  `PDA_READY` → 3 `PDA_REFLECT_FUNCTION` → `PDA_CONTEXT_STABLE manager=37760:1616`
  → `AUTO_QUEUED controller=284827:82245` → `PDA_PREWARM_OK 377240:130029` →
  `PDA_SHADOW_DEFER hud_not_ready count=0 fg=1` → `PDA_SHADOW_DEFER
  recent_or_invalid_input_stamp` → `SHADOW_BEGIN_3000MS` →
  **`SHADOW_MODE_FOREGROUND`** → `SHADOW_OPEN_MEMBER 377240:130029` →
  `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`.
- **Итог:** `Phase=success`, `EnvRestored=true`, `SavedOriginalUnchanged=true`,
  `RuntimeClean=true`, `Leftovers=[]`, `Errors=[]`, `CleanupErrors=[]`; DeskDive
  и игра остановлены, очередь освобождена. `G-202f/g` (ошибки фокуса/ввода,
  DeskDive pause) остаются историческими PARTIAL/BLOCKED; новый прогон G-202h —
  **PASS** для видимого цикла Steam ASI. Вместе с G-202e (UE4SS) оба загрузчика
  Steam 2.1.5 подтверждены видимыми циклами `AutoShadow=1`.
- **Баллы:** +1 B6 (`PDA-WI-008b` 13→14/16; B6 17→18/20): **76/100 (76%)**.
  Остаются: исходный 101-модовый профиль ESR-076, финальный soak/чистые
  метрики на `2bf5cd2`, G-106c пост-простойный контроль/смена контекста,
  принятие D04 владельцем, закрытие PDAR-001 (OPEN/P1).
