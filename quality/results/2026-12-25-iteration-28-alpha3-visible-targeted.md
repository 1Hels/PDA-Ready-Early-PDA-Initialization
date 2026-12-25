# Итерация 28 — целевые и видимые сценарии Alpha 3 (`643ab12`): A/B 1.1/Alpha2/Alpha3, prewindow skip, D0 world/controller change, ASI/Steam, матрица 16/16, 2ч+ soak

**Дата:** 2026-12-25
**Стадия:** 3/7 (завершены 2/7)
**Взвешенный прогресс:** 81/100 (81%) без изменения баллов; веса не менялись; B7 3/5.
**Рекомендуемый уровень размышлений:** высокий.

## 1. Условия

- GOG 2.1.0, ~100-модовый профиль владельца, UE4SS 3.0.1 Beta #0, runtime Alpha 3
  `643ab12` (артефакт prerelease `PDA-Ready-1.2-Alpha3-UE4SS-test1.zip`,
  SHA256 `d731355cb2a4e05d412e30a2e4b519d15ef732f287c7b9ec93b481d07b0bfe29`),
  TurnQueue v2 (`OpenCode-PDA`), приватный `deskdive.exe mcp --headless`
  (изолированный HOME; общий MCP/UI не затрагивались).
- Бэкап/восстановление runtime-файлов, GOG-сейвов, `S2AE.cfg`, `mods.txt`,
  логов; после каждого прогона: `GOGSavesRestored=true`,
  `PreExistingRestored=true`, `RuntimeClean=true`, `GameAlive=false`.
- Наблюдение/скриншоты — приватный DeskDive (`desktop_observe`); ввод —
  удерживаемые клавиши (140 мс) после Win32-фокуса на окно своей игры:
  одиночные DeskDive `key`-тапы игра не успевала опросить (Space на стартовом
  экране сработал, но P/Escape в игровом мире — нет; удержание клавиши
  сработало: PDA открылся; это ограничение harness, не продукта).
- Стартовый экран GOG «Для продолжения нажмите любую кнопку» требует ввода:
  без него мод инициализируется/прогревается в стартовом контексте, но
  игровой мир не загружается. Harness шлёт Space (удержание 140 мс) после
  `Startup auto-load native Continue press dispatched` (S2AE.log), повторяя
  каждые 7 с до появления HUD (`PDA_DIAG_OPENVIEWS count>=1` / shadow).

## 2. Видимый цикл Alpha 3 UE4SS + открытие/закрытие PDA

- **G-207b (workdir `pda_vis_alpha3_UE4SS_20261225-141636`) — PASS видимого
  цикла.**
  - `READY` 29.23 с от запуска; `PDA_CONTEXT_STABLE` 88.005 с (ready+58.77);
    `AUTO_QUEUED` 88.008; `PDA_PREWARM_OK` 88.270; `SHADOW_BEGIN_3000MS`
    88.409 (окно 139 мс); `PDA_SHADOW_ACTIVE` 88.549; `SHADOW_RESTORED
    reason=closed` 91.605 (ms=3110); `PDA_SHADOW_DONE` 91.607.
  - Никаких `PDA_SHADOW_DEFER`, conflict/timeout, tick reject=0; 0 ошибок
    Lua/AOB/ACCESS/Crash; 0 crash-каталогов.
  - Через 8 с после цикла: `hud_after_cycle` (в игре HUD),
    удерживаемый P → `pda_open` (PDA открыт: вкладки Карта, Журнал, Заметки,
    Улучшения, Статистика, Рейтинг, Сообщения, Фракции, Chronicle; FMTX/FJ
    вкладки на месте), P → `pda_closed` (HUD). В `UE4SS_new.log`:
    `[FMTX native] PDA open: 8 tabs, 8 pages...`, `[FJ native] PDA open...`,
    `[FMTX] display reused - no rebuild`, `[FJ native] state...`;
    `[FMTX] PDA closed - display kept`; при реальном открытии FMTX/FJ не
    пересобирали страницы повторно (следствие прогрева/теневого окна).
  - Метрики: 19 CSV-сэмплов, WS max 21 534,5 МБ, private max 15 138,5 МБ
    (видимый запуск, один прогон; не замена soak/профилированию).
  - Runtime/сейвы восстановлены (`RuntimeClean=true`, `PreExistingRestored=true`).

- **G-207a (workdir `pda_vis_baseline11_UE4SS_20261225-135532`) — FAIL/CRASH
  baseline 1.1 (не Alpha 3; ограничение harness: не был отправлен wake).**
  - Baseline 1.1 (`ab5956d8…`), видимый запуск на том же ~100-модовом
    профиле; Space не отправлялся, игра оставалась на стартовом экране.
    Мод дошёл до `START 1.1RC1`, `AUTO_QUEUED`, `PREWARM_CALL_REQUEST_END`,
    `SHADOW_REQUEST_START`, native `SHADOW_REQUEST_ACCEPTED` →
    `SHADOW_DEFER_HUD_NOT_READY`; на 161,2 с процесс завершился.
    Crash-отчёт: `EXCEPTION_ACCESS_VIOLATION` (чтение по низкому адресу),
    callstack GameThread в модуле `UE4SS` (без публикации адресов/offsets).
    Lua/AOB/reflection ошибок в `UE4SS.log` нет; runtime/сейвы восстановлены.
  - Это наблюдение относится к известному PDAR-001 (baseline 1.1 не
    рекомендуется на многомодовом профиле) и/или условиям стартового экрана;
    для корректного A/B требуется повтор baseline 1.1 с wake и Alpha 2 test1
    по той же методике (см. раздел 4).

## 3. `PDA_SHADOW_SKIP real_open` в prewindow (PDAR-023) — PASS

- **G-208f (workdir `pda_vis_alpha3prewin6_UE4SS_20261225-144316`) — PASS
  целевой ветки `PDA_SHADOW_SKIP real_open`.**
  - `READY` 28.302 с; wake Space ×4 до HUD; `PDA_CONTEXT_STABLE` 89.398 с
    (ready+61.096); `AUTO_QUEUED` 89.444; в тот же момент отправлен
    удерживаемый P (`CLIENT_SEND_P_AFTER_AUTO_QUEUED` 89.450).
  - После P — 3 с лёгких относительных движений мыши (n=10, ±2 px,
    `PREWINDOW_JIGGLE_DONE` 91.245), чтобы реальное открытие КПК успело
    завершиться, пока auto-shadow откладывается по
    `PDA_SHADOW_DEFER recent_or_invalid_input_stamp` (5 записей в
    `PDAReady.log`). В `PDAReady.log`: `PDA_PREWARM_OK` 91.307,
    **`PDA_SHADOW_SKIP real_open` 91.302**; `SHADOW_BEGIN_*`/`PDA_SHADOW_ACTIVE`/
    `PDA_SHADOW_DONE` отсутствуют (0), `auto_skip_existing_pda=0`,
    conflict/timeout=0, tick reject=0, 0 ошибок Lua/AOB/ACCESS/Crash.
  - Визуально: `prewindow_result.jpg` — открытый КПК (Карта/вкладки, включая
    Фракции/Chronicle); FMTX/FJ зафиксировали реальное открытие
    (`[FMTX native] PDA open: 8 tabs...`, `[FJ native] PDA open...`,
    `[FJ native] state...`), FMTX построил 196 ячеек после открытия
    (`cells: 196 built` build #1) и закрытие (`PDA closed - display kept`);
    `PDA_DIAG_OPENVIEWS`/`PDA_DIAG_VIEW` не успели попасть в лог до остановки
    (D1-диагностика пишет раз в 5 с) — целевой маркер ядра и скриншот есть.
  - Runtime/сейвы восстановлены; отчёт/логи в workdir.
- **Предыдущие попытки (сохранены, не product FAIL):**
  - G-208a `…142453`: P отправлен на `AUTO_QUEUED`, но без удержания
    «свежего ввода»: `PDA_SHADOW_DEFER recent_or_invalid_input_stamp` →
    `SHADOW_BEGIN` через 0,25 с; КПК реально открылся уже в теневом окне
    (`FMTX PDA open` 26.727), что дало `SHADOW_RESTORED reason=foreground_input`;
    `PDA_SHADOW_SKIP`=0, 0 ошибок. Это штатная fail-safe реакция на ввод.
  - G-208b `…142802`: триггер по неверному маркеру не сработал, P не
    отправлялся; `controller_timeout` 6 мин; 0 ошибок. INVALID harness.
  - G-208c `…143445`: P отправлен слишком рано (за 3,24 с до stable):
    КПК уже в `OpenViews` к `SH_AUTO` → **`AUTO_SKIP existing_pda`**
    (ветка PDAR-023 подтверждена на Alpha 3 визуально; prewarm=0, 0 ошибок).
  - G-208d `…143651`: P за 2,34 с до stable → снова
    **`AUTO_SKIP existing_pda`**; 0 ошибок. INVALID для целевой ветки
    `PDA_SHADOW_SKIP real_open`, но валидный PASS ветки `AUTO_SKIP existing_pda`.
  - G-208e `…143855`: HUD-маркер появился одновременно с `PDA_CONTEXT_STABLE`,
    P не отправлялся; `prewindow_timeout` 160 с; prewarm/shadow PASS без
    ошибок, целевая ветка не упражнялась. INVALID harness.

## 4. D0 + смена мира/контроллера после цикла (`PDA_CONTEXT_LOST` → новый цикл)

- **G-209a (workdir `pda_vis_alpha3d0wc_UE4SS_20261225-144908`, D0) —
  INVALID harness (не продукт):** первый цикл до `PDA_SHADOW_DONE` PASS
  (prewarm 88.112 с, shadow 88.240→91.542, 0 ошибок, tick=0), затем пауза →
  «Загрузить» → F; появился диалог подтверждения «Несохранённый прогресс
  будет утерян. F Принять», который harness не подтвердил; `PDA_CONTEXT_LOST`
  не наблюдался, второй цикл не начат; timeout 120 с, окружение восстановлено.
  Исправлено в harness (повторное F + авто-Space на повторном стартовом
  экране), повтор — G-209b.

- **G-209b (workdir `pda_vis_alpha3d0wc2_UE4SS_20261225-145344`, UE4SS, D0,
  `AutoShadow=1, ShadowSeconds=3, Diagnostics=0`) — PASS D0+смена
  мира/контроллера после цикла.**
  - Первый цикл: `PDA_CONTEXT_STABLE manager=37716:1609 controller=284828:82261
    pawn=315587:92470`, `AUTO_QUEUED`, `PDA_PREWARM_OK 386761:129823`,
    `SHADOW_BEGIN_3000MS`/`PDA_SHADOW_ACTIVE`/`SHADOW_RESTORED reason=closed`/
    `PDA_SHADOW_DONE` (elapsed 90.235 с; 0 ошибок, tick=0).
  - После 8 с: пауза (`Escape`) → «Загрузить» → F → диалог подтверждения →
    F (`WC_LOAD_TRIGGERED` 107.074 с). Через 1.83 с — **`PDA_CONTEXT_LOST`**
    (108.901 с). Далее новый контекст: `PDA_CONTEXT_STABLE manager=37716:1609
    controller=191204:219591 pawn=163027:229373 engine=37475:1538` (менеджер
    тот же, контроллер/пешка новые), `AUTO_QUEUED`, `PDA_PREWARM_OK
    72571:276915`, `PDA_SHADOW_DEFER hud_not_ready` (загрузочный экран),
    13× `PDA_TICK_SLOT_REJECT` (транзиентные, пережиты), затем после
    авто-Space harness (`WC_WAKE_SPACE`) — `SHADOW_BEGIN_3000MS`/
    `SHADOW_MODE_FOREGROUND`/`PDA_SHADOW_ACTIVE`/`SHADOW_RESTORED
    reason=closed`/`PDA_SHADOW_DONE` (второй цикл, 225.089 с).
  - Итог: `context_lost=1`, `prewarm_ok=2`, `shadow_begin_3000=2`,
    `shadow_done=2`, tick reject=13, conflict/timeout=0, 0 ошибок
    Lua/AOB/ACCESS/Crash, crash=0; `GOGSavesRestored=true`,
    `PreExistingRestored=true`, `RuntimeClean=true`, `GameAlive=false`.
  - **Значение для PDAR-027:** после цикла новый контроллер в том же
    `manager=37716:1609` получил новый prewarm (`PDA_PREWARM_OK
    72571:276915`) и новый shadow-цикл, а не `AUTO_SKIP existing_pda` по
    старому прогретому виду. Это прямое игровое подтверждение устранения
    R-07 (`scan.pda_any_seen`) для смены контроллера после цикла (через
    загрузку сохранения; отдельный death-respawn сценарий не выполнялся —
    см. раздел 7).

- **G-209c (workdir `pda_vis_alpha3asiwc_ASI_20261225-152802`, ASI, D0,
  `AutoShadow=1, ShadowSeconds=3, Diagnostics=0`) — PASS ASI D0+смена
  мира/контроллера после цикла.**
  - `PDA_ADAPTER=ASI`, `PDA_CONFIG_FILE=PDAShadowConfig.txt`; первый цикл
    `manager=37716:1609 controller=284828:82261 pawn=315155:92451` →
    prewarm/target `390350:132693`, shadow closed/done; пауза/загрузка/F/F;
    **`PDA_CONTEXT_LOST`** (113.369 с); второй контекст `manager=37716:1609
    controller=191433:219692 pawn=163232:229472`, `PDA_PREWARM_OK
    70662:278027`; `PDA_SHADOW_DEFER hud_not_ready` + `recent_or_invalid_input_stamp`
    после `WC_WAKE_SPACE` → `SHADOW_BEGIN_3000MS`/`PDA_SHADOW_ACTIVE`/
    `SHADOW_RESTORED reason=closed`/`PDA_SHADOW_DONE`.
  - Итог: `context_lost=1`, `prewarm_ok=2`, `shadow_done=2`, tick reject=1,
    conflict/timeout=0, 0 ошибок Lua/AOB/ACCESS/Crash, crash=0;
    runtime/сейвы восстановлены (`RuntimeClean=true`, `PreExistingRestored=true`).

## 5. Видимый A/B PDAR-030: 1.1 baseline vs Alpha 2 test1 vs Alpha 3 test1

Одинаковая методика: GOG 2.1.0, ~100-модовый профиль, видимый запуск
`-windowed -ResX=1280 -ResY=720`, приватный DeskDive (наблюдение/скриншоты),
удерживаемые клавиши после Win32-фокуса, Space-пробуждение стартового экрана,
ожидание полного auto-цикла, затем P (открыть КПК) → наблюдение → P (закрыть)
→ наблюдение. По одному прогону на сборку (single-cycle A/B; не длительный
soak/не оценка субъективных фризов вне цикла).

| Сборка | Готовность от запуска | Context stable / prewarm от ready | Shadow | Завершение/наблюдение | Ошибки/краши |
|---|---:|---:|---|---|---|
| **1.1 baseline** `pda_vis_baseline11b_UE4SS_20261225-150946` | 72.16 с (READY `START 1.1RC1`) | prewarm request end 50.64 с; native accept 50.65 с | defer HUD → begin 54.67 с; closed 57.69 с (3.0 с) | `SHADOW_CLOSED_RESTORED`; P open/close (скриншоты КПК/ HUD); FMTX/FJ `display reused - no rebuild`; 26 CSV, WS max 21 690.8 МБ, private max 15 034.8 МБ | 0 Lua/AOB/ACCESS/crash; tick reject не применим/не считался |
| **Alpha 2 test1** (`cc53fc7`) `pda_vis_alpha2_UE4SS_20261225-151634` | 36.40 с | 58.28 с / prewarm 58.65 с (ms=125) | begin 58.78 с; closed 63.15 с (`shadow_end ms=4359`) | `PDA_SHADOW_DONE`; P open/close (скриншоты КПК/HUD); FMTX `display reused - no rebuild`, FJ state/emblems; 20 CSV, WS max 21 777.0 МБ, private max 14 781.8 МБ | 14× `PDA_TICK_SLOT_REJECT` (транзиентные), 0 conflict/timeout/ошибок/Lua/AOB/ACCESS/Crash |
| **Alpha 3 test1** (`643ab12`) `pda_vis_alpha3_UE4SS_20261225-141636` | 29.23 с | 58.77 с / prewarm 59.04 с (ms=156) | begin 59.18 с (окно 139 мс); closed 62.37 с (`shadow_end ms=3110`) | `PDA_SHADOW_DONE`; P open/close (скриншоты КПК с вкладками Фракции/Chronicle/HUD); FMTX/FJ `display reused - no rebuild`; 19 CSV, WS max 21 534.5 МБ, private max 15 138.5 МБ | 0 tick reject, 0 conflict/timeout/ошибок/Lua/AOB/ACCESS/Crash |

- **Вывод по PDAR-030 (ограниченный):** в одинаковом видимом цикле Alpha 3
  не показала регрессии относительно 1.1/Alpha 2: цикл завершён, КПК
  открылся/закрылся, реальное открытие не вызвало пересборку FMTX/FJ
  (`display reused`), ошибок/крашей нет; Alpha 3: 0 транзиентных
  `PDA_TICK_SLOT_REJECT` и `shadow_end` 3.11 с против 14 reject и 4.36 с у
  Alpha 2 test1 (транзиентные reject'ы Alpha 2 пережиты, не FAIL).
  Субъективные фризы/«вкладки не прогреты» из сообщения владельца в одном
  видимом цикле не воспроизведены; для закрытия PDAR-030 нужен длительный
  видимый тест/вердикт владельца (single-cycle A/B недостаточен).
- **Отдельное наблюдение baseline 1.1 (G-207a, `pda_vis_baseline11_UE4SS_20261225-135532`):**
  при запуске без wake-ввода (игра оставалась на стартовом экране «Для
  продолжения нажмите любую кнопку» ~161 с) процесс завершился
  `EXCEPTION_ACCESS_VIOLATION` (чтение по низкому адресу), callstack
  GameThread в модуле `UE4SS` (без публикации адресов/offsets); crash-отчёт
  сохранён в рабочей папке; Lua/AOB/reflection ошибок в `UE4SS.log` нет;
  runtime/сейвы восстановлены. С wake-вводом baseline 1.1 (G-207b) полный
  цикл и КПК прошли без ошибок. Наблюдение сохранено как возможное проявление
  известного PDAR-001 (1.1 на многомодовом профиле), не как Alpha 3 дефект;
  для PDAR-001/030 требуется отдельная оценка/подтверждение.

- **Alpha 3 ASI visible (G-207e, `pda_vis_alpha3asi_ASI_20261225-152242`) —
  PASS:** `PDA_ADAPTER=ASI`, `PDA_CONFIG_FILE=PDAShadowConfig.txt`,
  `READY` 13.4 с; context stable 77.14 с от ready; prewarm 156 мс; shadow
  begin 77.59 с, `SHADOW_RESTORED reason=closed` ms=3000, `PDA_SHADOW_DONE`;
  1 транзиентный `PDA_TICK_SLOT_REJECT`; 0 ошибок/AOB/ACCESS/Crash; P
  open/close (скриншоты КПК/HUD), FMTX `display reused - no rebuild`;
  20 CSV, WS max 22 059.3 МБ, private max 15 124.3 МБ; runtime/сейвы
  восстановлены.

## 6. Steam 2.1.5 + ASI Alpha 3 (G-210a)

- **G-210a (workdir `pda_steam_visible2_ASI_a1_s3_d1_20261225-153118`) —
  PASS видимого цикла Steam 2.1.5 ASI (test candidate runtime `643ab12`).**
  - Запуск через Steam `-applaunch 1643320 -UserDir=<temp userdir> -windowed
    -ResX=1280 -ResY=720`; зарегистрированы Steam-лончер, `Stalker2.exe`
    (wrapper), `Stalker2-Win64-Shipping.exe` (child); `UserDirArgumentForwarded=true`;
    `SavedOriginalUnchanged=true`, `RuntimeClean=true`, `EnvRestored=true`,
    `CleanupErrors=[]`.
  - `PDAReady.log`: `PDA Native Core 1.2 Alpha 3`, `PDA_ADAPTER=ASI`,
    `PDA_DISCOVERY_OK` (динамические Steam-2.1.5 RVA: TICK `0x6A7BCA`,
    FNAME `0x204D520`, PROCESS `0x212C7B8`, GMALLOC `0x9FBE700`, VIEWFN
    `0x2FC619A`, FNAME_CTOR `0x204C670`, `PDA_REFLECTION_NAMES_OK`, 3
    `PDA_REFLECT_FUNCTION`), `PDA_CONTEXT_STABLE manager=37764:1616
    controller=284864:82257 pawn=315865:92566`, `AUTO_QUEUED`,
    `PDA_PREWARM_OK 377799:131036` (`prewarm ms=203`),
    `PDA_SHADOW_DEFER hud_not_ready` (затем после wake Space),
    `SHADOW_BEGIN_3000MS`/`SHADOW_MODE_FOREGROUND`/`PDA_SHADOW_ACTIVE`/
    `SHADOW_RESTORED reason=closed` (`shadow_end ms=3063`)/`PDA_SHADOW_DONE`.
  - 0 Lua/AOB/ACCESS/Crash; `PDA_TICK_SLOT_REJECT count=0`; `S2AE_new.log`
    сообщает `initialized with errors` для Steam 2.1.5, но auto-load отработал;
    ввод Space выполнен Win32 held-key (не приватный DeskDive; этот прогон
    `-SkipDeskDive`, скриншоты не снимались; видимый рабочий стол). Это
    ограничение harness/наблюдения, не продукта.
- **Steam UE4SS Alpha 3:** в этой сессии не запускался (см. раздел 7).

## 7. Матрица 16 комбинаций конфигурации Alpha 3 (`643ab12`, GOG hidden) — PASS 16/16

- Точный опубликованный runtime: `PDA-Ready-1.2-Alpha3-UE4SS-test1.zip`
  SHA256 `d731355cb2a4e05d412e30a2e4b519d15ef732f287c7b9ec93b481d07b0bfe29`
  и `PDA-Ready-1.2-Alpha3-ASI-test1.zip`
  SHA256 `335c80edb1c2b4d30e542943bb46bbc9c1e4b8007bebcf0f498ef332f160db61`;
  GOG 2.1.0 hidden desktop, ~100-модовый профиль, TurnQueue v2, `WakeEnter`
  (Space), каждый слот с backup/restore.
- **8/8 `AutoShadow=1`** (ASI/UE4SS × ShadowSeconds 3/5 × Diagnostics 0/1,
  workdirs `pda_matrix_{ASI,UE4SS}_a1_s{3,5}_d{0,1}_20261225-*`):
  - все `cycle_done`, `prewarm_ok=1`, `PDA_SHADOW_ACTIVE`=1,
    `SHADOW_RESTORED reason=closed`=1, `PDA_SHADOW_DONE`=1;
    `SHADOW_BEGIN_3000MS` для S3 и `SHADOW_BEGIN_5000MS` для S5;
  - `conflict=0`, `timeout=0`, `crash_dirs=0`, 0 ошибок Lua/AOB/
    reflection/ACCESS/Crash; `tick_slot_reject` 0–2 (транзиентные,
    пережиты; 1 `PDA_PREWARM_DEFER schedule_reject` в UE4SS S5 D0 пережит);
  - `ready` (elapsed до `PDA_READY`) 89,5–100,6 с; `PDA_DIAG` 0 для D0 и
    13–17 для D1; CSV 17–19 сэмплов; WS max 21 252,9–22 138,4 МБ, private
    max 14 735,6–15 210,1 МБ;
  - все окружения восстановлены (`GOGSavesRestored/SaveCfgUnchanged/
    S2AeRestored/ModsTxtRestored/UeLogRestored/RuntimeClean/
    PreExistingRestored=true`, `Leftovers=[]`, `CleanupErrors=[]`,
    `GameAlive=false`).
- **8/8 `AutoShadow=0`** (ASI/UE4SS × ShadowSeconds 3/5 × Diagnostics 0/1):
  - все `Phase=completed` (duration 45 с после ready; 57,6–69,0 с),
    `PDA_AUTO_DISABLED`, `auto_disabled=true`, `prewarm_ok=0`,
    `shadow_begin_3000/5000=0`, `shadow_active=0`, `shadow_done=0`,
    `conflict=0`, `timeout=0`, `crash_dirs=0`, 0 ошибок;
  - `PDA_DIAG` 0 для D0 и 10 для D1; CSV 11–13 сэмплов; WS max
    20 956,7–21 601,6 МБ, private max 10 245,6–10 877,2 МБ; окружения
    восстановлены.
- Детальная таблица 16 строк — `quality/TEST_MATRIX.md` §3.4 (G-211a–p).
  Один ранний batch-запуск (`pda_matrix_UE4SS_a1_s5_d0_20261225-153730`)
  завершился harness-ошибкой пути (кодировка кириллицы в batch-скрипте,
  Phase=error, 0 прогонов игры); исправлено на `$env:USERPROFILE`, все 16
  комбинаций затем выполнены. Не считать product FAIL.

## 8. 2ч+ soak и производительность/память Alpha 3 (`643ab12`, GOG hidden)

- **G-212a (workdir `pda_matrix_UE4SS_a1_s3_d1_20261225-160222`) — PASS
  2ч+ soak Alpha 3 UE4SS.**
  - Артефакт: `PDA-Ready-1.2-Alpha3-UE4SS-test1.zip`
    `d731355cb2a4e05d412e30a2e4b519d15ef732f287c7b9ec93b481d07b0bfe29`;
    GOG 2.1.0 hidden desktop, UE4SS 3.0.1 Beta #0, ~100-модовый профиль,
    `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `DurationSec=7230`
    (2 ч 00 мин 30 с после `PDA_READY`), TurnQueue v2, backup/restore.
  - **Время/статус:** `READY` 30,1 с от запуска; `Phase=completed`,
    `elapsed=7260,6 с` (2:01:00,6), `from_ready=7230,5 с` (2:00:30,5);
    процесс жив в конце (`process_alive_at_end=true`), `keys_rounds=12`,
    `other_stalker_seen=false`.
  - **Цикл/стабильность:** `PDA Native Core 1.2 Alpha 3`, `PDA_ADAPTER=UE4SS`,
    `SHADOW_CONFIG auto=true seconds=3 diagnostics=true`,
    `PDA_DISCOVERY_OK`/3 `PDA_REFLECT_FUNCTION`, `PDA_CONTEXT_STABLE` (1),
    `AUTO_QUEUED`, `PDA_PREWARM_OK` (1, `prewarm_defer=0`, `prewarm_reject=0`),
    `SHADOW_BEGIN_3000MS`/`SHADOW_MODE_BACKGROUND`/`PDA_SHADOW_ACTIVE` (1),
    `SHADOW_RESTORED reason=closed` (1), `PDA_SHADOW_DONE` (1);
    `PDA_CONTEXT_LOST=0`, `PDA_TICK_SLOT_REJECT=0`, `PDA_SHADOW_TIMEOUT=0`,
    `SHADOW_CONFLICT`/`PDA_CONFLICT_DISABLED=0`, `PDA_PREWARM_REJECT=0`.
    `PDAReady.log` 1 484 строки / 133 823 Б; `UE4SS_new.log` 1 689 строк /
    134 776 Б, 0 `Ref was not function`/`SNAPSHOT_ERROR`/ошибок `main.lua`/
    `lua_pcall`/AOB/`ACCESS_VIOLATION`/`Fatal error`; `crash_dirs=0` (в
    evidence перенесён только `CrashReportClient.ini`, не дамп/краш);
    `PDA_DIAG state=` 1438, `PDA_DIAG_VIEW` 1, `PDA_DIAG_OPENVIEWS` 2.
    FMTX/FJ heartbeat на протяжении soak: 156 of 169 cells live, PDA closed,
    source game; 0 ошибок.
  - **Память/потоки (CSV, 1363 сэмпла, ~5 с; steady-state от ready >=180 с:
    n=1323):**
    - private: first 13 406,6 → last 13 810,4 МБ; min 13 345,2 / max 14 078,3;
      mean 13 598,0 МБ; по 30-мин корзинам mean: 0–30 мин 13 402,5;
      30–60 13 513,8; 60–90 13 601,3; 90–120 13 850,2; 120–150 13 818,6 МБ —
      выход на плато, признаков монотонной утечки нет. Пик за весь прогон
      (включая старт) 15 189,8 МБ.
    - WS: first 18 953,4 → last 12 040,2 МБ; min 11 599,8 / max 18 980,5;
      mean 13 862,1 МБ; пик за весь прогон 20 979,2 МБ (загрузка мира), затем
      снижение/стабилизация.
    - threads: 190→193 (189–193); handles: 9 142→9 071 (9 053–9 161);
      CPU процесса: delta 26 388,3 с за 7 260 с (≈3,63 среднего ядра на весь
      процесс игры; не изолированный CPU мода).
  - **Окружение:** `GOGSavesRestored=true`, `SaveCfgUnchanged=true`,
    `S2AeRestored=true`, `ModsTxtRestored=true`, `UeLogRestored=true`,
    `RuntimeClean=true`, `PreExistingRestored=true`, `Leftovers=[]`,
    `CleanupErrors=[]`, `GameAlive=false`; GOG runtime восстановлен на
    Alpha 2 test1 (`PDANativeCore.dll` 63 488 Б `6aeaf91f…`).
  - **Ограничения:** soak шёл с `Diagnostics=1` (D1), поэтому не является
    отдельным доказательством остановки idle-скана при D0 (для D0 есть
    G-206b 20 с idle и G-209b/c смена мира/контроллера); FPS/кадровые
    задержки не измерялись (нет инструментального FPS-зонда; PDAR-025
    остаётся OPEN). Soak — hidden desktop, не видимый рабочий стол.

## 9. Итог и оставшиеся проверки/условия

- **Выполнено в итерации 28:** видимые A/B 1.1 / Alpha 2 / Alpha 3
  (single-cycle), `PDA_SHADOW_SKIP real_open` prewindow, D0+смена
  мира/контроллера после цикла (UE4SS+ASI), Steam 2.1.5 ASI visible,
  матрица 16/16 (GOG hidden) и 2ч+ soak (GOG hidden) — все PASS; 0
  ошибок/крашей/конфликтов в целевом объёме; окружения/сейвы восстановлены.
- **Дефекты/статусы:** PDAR-022/023/027 — FIXED-SOURCE+HOST-PASS/CI+
  GAME-PASS целевых сценариев, но **не CLOSED** до закрытия Issue/
  решения владельца; PDAR-030 остаётся OPEN (single-cycle видимый A/B не
  показал регрессии Alpha 3; нужен длительный видимый тест/вердикт);
  PDAR-024/025 остаются OPEN (сторонние вкладки/FPS-наблюдение);
  PDAR-001 OPEN/P1 (наблюдение crash baseline 1.1 на стартовом экране);
  PDAR-028/029/032 не CLOSED до принятия владельцем; stable/Nexus не
  одобрены.
- **Не выполнено/блокеры:** отдельный death-respawn сценарий PDAR-027
  (смена контроллера подтверждена через загрузку сохранения в том же
  manager); Steam UE4SS Alpha 3; длительный видимый тест/вердикт владельца
  по PDAR-030; FPS-метрики; явное одобрение stable/Nexus и закрытие
  Issues владельцем. Новый runtime/артефакты не требовались: опубликован
  test1 prerelease `v1.2-alpha3-test1-643ab12`, runtime `643ab12` не менялся.


