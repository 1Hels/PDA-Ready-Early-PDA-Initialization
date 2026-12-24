# Отчёт итерации 16 — финальные P3-исправления `3aca70d`, независимая ревизия Muse Ember 1.1 и GOG hidden-циклы

**Дата:** 2026-12-24
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветка:** `dev/1.2`
**Проверенный dev-SHA:** `3aca70ddd99ad750b351f345b2ef7dad11cdd492`
(коммиты `3aca70d` поверх `57d4fed`/`173ef9f`)
**Предыдущий проверенный dev-SHA:** `173ef9f` (G-107a/b); `2bf5cd2` —
прежний внутренний кандидат (не изменялся)
**Стадия:** 3/7 (полностью завершены 2/7)
**Взвешенный прогресс:** **78/100 (78%) — без изменения**; веса не менялись
**Рекомендуемый уровень размышлений:** high

## 1. Решение владельца и постановка

- Владелец 2026-12-24 принял отчёт Muse Ember 1.1 по дельте
  `2bf5cd2..173ef9f` (`PASS WITH CONDITIONS`) и согласился с планом:
  закрыть `PDAR-011/015/016`, исправить остаточные P3 `PDAR-018/019/020` в
  следующем dev-SHA, провести финальную ревизию Muse Ember 1.1 и игровые
  проверки. `PDAR-011/015/016` переведены в **CLOSED** (FIXED-SOURCE +
  HOST-PASS + GOG hidden G-107a/G-107b + принятый отчёт D04).
- **Задача итерации:** исправить `PDAR-018` (R-04 жизненный цикл слотов
  лога), `PDAR-019` (R-05 строгость Lua-проверки пути), `PDAR-020` (R-06
  проверка SSP-токена всех трёх PE), подтвердить CI, GOG hidden-циклы
  UE4SS/ASI и независимую финальную ревизию.

## 2. Что исправлено в `3aca70d`

- **PDAR-018 (R-04), `source/native/pda_core.c`:** обработка слотов лога
  перенесена под `log_slot_lock`; idle-слоты (`len==0`) переиспользуются
  любым потоком со сбросом `tid`/`len`; mid-line слоты (`len>0`) не
  крадутся; порядок захвата `log_slot_lock → log_lock`; завершённая строка
  по-прежнему пишется одним `WriteFile` под `log_lock`. Теоретические
  остатки (16 одновременных mid-line потоков, TID reuse после аварийного
  завершения потока, отдельный конкурентный стресс-тест) задокументированы
  ревизором как не блокирующие дельту.
- **PDAR-019 (R-05), `source/native/ue4ss_main.lua`:**
  `is_absolute_windows_path` (drive-absolute/UNC), `has_dot_component` по
  всем компонентам полного пути (включая `<mod>`), проверка `dll`/`src` до
  regex, немедленный отказ для абсолютного некорректного source без
  fallback к bootstrap; голого имени DLL нет. В `tests/lua/run_tests.lua`
  добавлены 6 negative-проверок: `<mod>=".."`, drive-relative bootstrap,
  абсолютный direct-source с `/./` и доступным каноническим cpath.
- **PDAR-020 (R-06), `source/native/build.sh` и
  `tools/verify_native_build.py`:** ASM-grep проверяет
  `__security_cookie`/`__security_check_cookie` для `pda_core.c`,
  `pda_asi_loader.c`, `pda_ue4ss_loader.c` и отсутствие check в
  `pda_security.c`; верификатор ищет guard-рутину в `.text` каждого
  финального PE и считает прямые `call` к ней: **core=33, ASI=1,
  bootstrap=2**. CSPRNG-энтропия cookie и ручная MSVC-сборка остаются
  необязательными усилениями (решение владельца до стабильного релиза), не
  блокируют дельту.

## 3. CI, артефакты и финальная независимая ревизия

- **CI push `3aca70d`:** [run 51551636305](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51551636305)
  — success: **89 host, 71 Lua passed, 0 failed, `NATIVE BUILD OK`,
  `NATIVE BUILD VERIFY: PASS`**, SSP guard/calls 33/1/2.
- **Внутренний dispatch** на `3aca70d`: run `51551851855` — success;
  artifact ZIP: ASI **32 788 Б** SHA256
  `6ff0a3431c6fb2b7bcb7ceab2021f7ae40181a75fe8915ca3615af28fdd41b6e`;
  UE4SS **35 005 Б** SHA256
  `dac89e2ecca4f87662ffb55d179da2bc72e39fb0345a8ac4acb75b3b27e1aefd`;
  корень `Stalker2/`. Stage: `PDANativeCore.dll` 60 928 Б
  `790a64ab9ade358ecba2e13aaec8ff0bf6177f117f3a1f92bc09bb500e777a68`
  (одинаков в ASI/UE4SS); `PDAReadyASI.asi` 4 096 Б `f2aa6ea0…`;
  `PDABootstrap.dll` 4 608 Б `f1f1ea84…`; `main.lua` 4 148 Б
  `a1f084281c0873a6bdd95155c9f5e86c3f72e4476bb05064fa56aa131e81df07`.
- **Windows host-load smoke `3aca70d` (не игра, temp-копии):**
  `PDANativeCore.dll` load OK, `PDA_Status()=0`, `PDA_StartWithEdition(2)=1`,
  далее `3` (fail-closed вне игры), лог 3 стартовые строки;
  `PDAReadyASI.asi` — `PDA_ADAPTER=ASI`, worker/лог, процесс жив;
  `PDABootstrap.dll` — load OK; без fastfail.
- **Финальная независимая D04-дельта-ревизия Muse Ember 1.1**
  (`173ef9f..3aca70d`, read-only; отчёт
  `quality/results/2026-12-24-D04-ai-security-review-3aca70d-delta.md`):
  **PASS WITH CONDITIONS**, новых P0/P1/P2 и блокирующих P3 нет;
  `PDAR-018/019/020` — FIXED в объёме дельты; прежние
  `PDAR-011/015/016`/fail-closed/тонкие загрузчики/детерминизм не
  ослаблены. Ревизор сверил локальные артефакты, `main.lua == HEAD`,
  SSP-счётчики 33/1/2 и `71 Lua = 65 + 6`; CI/игру сам не перезапускал.
  Условия: принятие отчёта владельцем для закрытия `PDAR-018/019/020`,
  игровое подтверждение `3aca70d` (выполнено ниже), внешние ворота
  Steam/soak/матрица/производительность.

## 4. GOG 2.1.0 hidden-desktop циклы `3aca70d` (TurnQueue v2)

- **G-108a — UE4SS PASS (GAME-PASS для сценария):**
  artifact UE4SS `dac89e2e…`, полный локальный 13-модовый профиль +
  `PDALifecycleProbe`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`,
  `-WakeEnter` (Space), mode cycle; workdir
  `pda_matrix_UE4SS_a1_s3_d1_20261224-121041`:
  - `cycle_done`, 125,5 с (ready 34,5 с, fromReady 91,0 с,
    `keys_rounds=5`);
  - `PDAReady.log` 62 строки, все `CRLF` (`BareLF=0`, `NUL=0`);
  - `PDA_DISCOVERY_OK`, 3 `PDA_REFLECT_FUNCTION`,
    `PDA_ASSET_REGISTRY_OK/PATH_OK/LOADED`, `PDA_CONTEXT_STABLE`,
    `AUTO_QUEUED`; 1 транзиентный `PDA_TICK_SLOT_REJECT` /
    `PDA_PREWARM_DEFER schedule_reject` пережит → `PDA_PREWARM_OK` →
    `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_BACKGROUND` → `SHADOW_OPEN_MEMBER`
    → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` →
    `PDA_SHADOW_DONE`; `PDA_DIAG` 18, `PDA_DIAG_OPENVIEWS` 2, 0
    `PDA_PREWARM_REJECT`/timeout/conflict/исключений;
  - `UE4SS.log`: 3 строки `[PDA] Native console command bridged`
    (`PDAShadowTest/Test5/Abort`), 0 `Ref was not function`/`SNAPSHOT_ERROR`/
    ошибок `main.lua`/`lua_pcall`/AOB/`ACCESS_VIOLATION`;
  - сохранения и окружение восстановлены (`GOGSavesRestored=true`,
    `SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/UeLogRestored/
    PdaLogRemoved/RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`,
    `GameAlive=false`, `other_stalker_seen=false`); 24 CSV (private 14 829,8
    / пик 15 893,8 МБ; WS 16 702,9 / пик 17 946,5 МБ; hidden, не
    производительность).
- **G-108b — ASI PASS (GAME-PASS для сценария):**
  artifact ASI `6ff0a343…`, GOG штатный ASI-загрузчик (`dsound.dll`,
  Ultimate ASI Loader x64), полный локальный 13-модовый профиль,
  `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, `-WakeEnter` (Space),
  mode cycle; workdir `pda_matrix_ASI_a1_s3_d1_20261224-122121`:
  - `cycle_done`, 138,5 с (ready 24,0 с, fromReady 114,6 с,
    `keys_rounds=7`);
  - `PDAReady.log` 65 строк (harness `lines=64`), все `CRLF` (`BareLF=0`,
    `NUL=0`); `PDA_ADAPTER=ASI`, `PDA_DISCOVERY_OK`, 3
    `PDA_REFLECT_FUNCTION`, `PDA_CONTEXT_STABLE`, `AUTO_QUEUED`,
    `PDA_PREWARM_OK` → `SHADOW_BEGIN_3000MS` → `SHADOW_MODE_BACKGROUND` →
    `SHADOW_OPEN_MEMBER` → `PDA_SHADOW_ACTIVE` →
    `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; `PDA_DIAG` 22,
    `PDA_DIAG_OPENVIEWS` 2, 0 reject/timeout/conflict/исключений; ошибок
    `UE4SS.log` 0 (`bridge_lines=[]` ожидаемо);
  - сохранения и окружение восстановлены (`GOGSavesRestored=true`,
    `SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/UeLogRestored/
    PdaLogRemoved/RuntimeClean=true`, `Leftovers=[]`, `CleanupErrors=[]`,
    `GameAlive=false`, `other_stalker_seen=false`); 26 CSV (private 14 719,7
    / пик 15 944,8 МБ; WS 17 730,8 / пик 19 419,6 МБ).
- После прогонов проверено: GOG runtime/логи/`mods.txt`/backup-файлы
  очищены, `Stalker2*` процессов 0; на момент записи очередь принадлежит
  другому агенту (Codex-DeepSeek), наши слоты освобождены.

## 5. Статусы и что осталось

- **`PDAR-011/015/016` — CLOSED** (решение владельца 2026-12-24; см.
  `DEFECT_REGISTER.md`). **`PDAR-018/019/020`** — FIXED-SOURCE + CI/host +
  GOG hidden G-108a/b PASS + финальная ревизия Muse Ember 1.1
  `PASS WITH CONDITIONS`; **ожидают принятия отчёта владельцем** (после
  принятия могут быть переведены в CLOSED).
- **Документированные остаточные усиления (не блокируют дельту, решение
  владельца до стабильного релиза):** CSPRNG-энтропия cookie и ручная
  MSVC-сборка; per-TU проверка `pda_policy.c`; junction/symlink и trailing
  dot/space вне лексической Lua-проверки; специализированный конкурентный
  стресс-тест лога.
- **Внешние обязательные ворота на `3aca70d`:** Steam 2.1.5 (UE4SS и ASI),
  2ч+ soak и полная 16-комбинационная матрица (на `2bf5cd2`/`173ef9f` эти
  доказательства не переносятся), контроль памяти/производительности вне
  hidden-idle. `PDAR-001` остаётся **OPEN/P1** (исходный 101-модовый
  профиль ESR-076, собственный REPRO/root cause 1.1).
- **Баллы:** без изменений — **78/100 (78%)**; веса прежние; стадия 3/7,
  полностью завершены 2/7; B7 1/5; релизная упаковка/prerelease/публичные
  URL/финальные ворота/явное одобрение владельца не выполнены; публичный
  релиз/Nexus/prerelease не выпускались; `3aca70d` — внутренний dev-SHA, не
  релизный кандидат до принятия ревизии и оставшихся ворот.

## 6. Следующий шаг

1. Принять/отклонить финальный отчёт Muse Ember 1.1 по `3aca70d` (для
   закрытия `PDAR-018/019/020`) и подтвердить решение по остаточным
   усилениям (CSPRNG/MSVC/конкурентный тест — принять как ограничения или
   запланировать отдельно).
2. После принятия — выбрать объём внешних проверок `3aca70d` (Steam 2.1.5
   UE4SS/ASI, GOG/Steam 2ч+ soak, полная матрица, производительность) и
   запускать их по регламенту TurnQueue v2; для `PDAR-001` нужны исходный
   101-модовый профиль ESR-076/материалы либо решение владельца.
3. Публикация prerelease/стабильного релиза — только после зелёных ворот и
   отдельного явного одобрения владельца.
