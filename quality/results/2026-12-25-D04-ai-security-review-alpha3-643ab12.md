# Независимая AI security-ревизия D04 — дельта dev 1.2 Alpha 3 (`PDA Ready / Early PDA Initialization`)

**Дата:** 2026-12-25
**Ревизор:** Qwen4 Max (`opencode-go/qwen4-max`), отдельный чистый сеанс-субагент.
**Замороженный runtime-SHA:** `643ab12b4a162cb4b02a0197a86400f172246dbe` (`643ab12`).
**HEAD ветки `dev/1.2` на момент ревизии:** `df314f21ea8df16d892b91983e2fe57ce876b15f` (`df314f2`, docs-only); worktree чист.
**Область дельты:** `cc53fc742aa80017a68f3f98fc503bbba4311280..643ab12` + docs `df314f2`.

**Заявление о независимости (с ограничением):** ревизор не участвовал в разработке
Alpha 3 (разработчик — другая модель/агент) и не участвовал в её аудите; проверка
выполнена в новом чистом сеансе только по исходникам/диффу/артефактам/публичному
API. **Ограничение:** эта же модель выполняла предыдущую D04-ревизию Alpha 2,
породившую R-07/R-08/R-09; настоящая проверка — верификация исправлений
собственных прежних находок по фактическому коду, а не саморевизия своих
исправлений. Полная независимость «другой вендор» соблюдена относительно
разработчика, но не относительно автора исходных находок; это раскрыто для
решения владельца о принятии (аналогично прецеденту недоступности Muse Ember 1.1).

## 1. Методология и ограничения

**Выполнено (read-only):**
- `git log/rev-parse/status/diff/show`: полный diff `cc53fc7..643ab12` (18 файлов)
  и `643ab12..df314f2` (9 файлов, только документация); подтверждено, что после
  `643ab12` runtime-код/тесты/workflow/бинарники не менялись (diff по
  `source/native/*.c/h`, `tests`, `tools`, `.github` — пуст).
- Построчное чтение изменённого `pda_core.c` в контексте: автомата
  `shadow_worker_step` (SH_IDLE/PREWARM/WAIT_START), `read_openviews_ex`/
  `resolve_openviews_prop`, обоих кэшей, `worker_real_pda_open`,
  `diagnostics_update`, `job_start`/`job_tick`/`do_restore`, планировщика
  `schedule_job`/`pda_tick_wrapper`/quarantine, `worker_thread`,
  `PDA_StartWithEdition`, Lua-моста, `name_to_ascii`/`classify_class`/
  `findprop_off`/`binding_is_pda_view`.
- Grep-анализ всех вызовов `read_openviews`/`worker_read_openviews`/
  `worker_real_pda_open` и потоковой принадлежности; поиск остаточных
  `scan.pda_any_seen`/`sh.ov_*`/`pda_auto_skip_for_real_open` по всему
  репозиторию.
- Полное чтение `.github/workflows/ci.yml`, `tools/package_native_vortex.py`,
  `tools/verify_native_build.py`; diff `build.sh`/`PDAShadowConfig.txt`/
  `ue4ss_main.lua`.
- Локальные артефакты `C:\Users\РусланПК\AppData\Local\Temp\opencode\pda_alpha3_643ab12_artifacts\`:
  пересчёт SHA256 всех файлов, статический PE-анализ production-функциями
  `verify_native_build.py` (`parse_pe`, `ssp_guard_call_count`, маркеры/
  запрещённые токены), in-memory без записи файлов; проверка ZIP (`testzip`,
  корни, побайтовое равенство извлечённым стадиям, маркер 0 Б, отсутствие
  исходников/логов/вложенных ZIP); равенство core между редакциями; равенство
  `main.lua`/конфигов исходникам HEAD.
- Публичный GitHub API (read-only, без авторизации): runs `51683141653`/
  `51683248984` (head_sha, event, conclusion), jobs push-прогона (все шаги
  success), artifacts dispatch-прогона (id, размеры, серверные sha256-digest),
  releases (последний публичный — Alpha 2 test1), Issue #10 (open).
- Чтение `quality/DEFECT_REGISTER.md` (PDAR-027/028/029/030, история),
  `TEST_MATRIX.md` (OFF-036, G-204a/a2/v), `WORK_PROGRESS.md`, `WORK_ITEMS.md`,
  `ACCEPTANCE.md`, отчёта итерации 25, `source/native/README.md`, `README.md`,
  `CHANGELOG.md`, предыдущего D04-отчёта Alpha 2.
- Статический подсчёт host-проверок: 109 вхождений `CHECK(` в `test_policy.c`
  минус макрос = **108**; `tests/` в дельте не изменялись.

**Не проверялось / недоступно:**
- Сырые CI-логи (скачивание требует авторизации; `gh` отсутствует). Цифры
  «108 host, 71 Lua, NATIVE BUILD VERIFY: PASS» приняты из записей `quality/`
  и сверены: job-шаги push-прогона независимо подтверждены success через
  публичный API; 108 — статически; Lua-файл не менялся с проверенного baseline
  Alpha 2 (71 переносится).
- Host-тесты локально не компилировались/не запускались (запрет сборки);
  игра/DeskDive/сборка/сеть для изменений не использовались. Игровые записи
  G-202*/G-204* приняты из `quality/` как записи тестового агента, не
  независимое воспроизведение.
- Поведение Vortex с ASI/UE4SS-зеркалом offline не проверялось (UNVERIFIED,
  как и в Alpha 2).
- Изменений в репозиторий/артефакты/quality не вносилось; единственный
  артефакт ревизии — настоящий отчёт (передаётся координатору для сохранения).

## 2. Таблица находок

**Новых P0/P1/P2 не выявлено.** Два наблюдения P3 (не блокируют дельту):

| ID | Severity | Локализация | Суть | Доказательство | Рекомендация |
|---|---|---|---|---|---|
| N-01 | P3 | `tools/verify_native_build.py:14-25, 181-187`; `.github/workflows/ci.yml:134-137` | Production-верификатор не принимает combo-маркер в стадиях: `EXPECTED_ASI/UE4SS` без `.pak`, проверка «only runtime files» отвергает `.pak`. CI зелёный, т.к. verify выполняется **до** добавления маркера; скачанное CI-зеркало Alpha 3 (с маркером) нельзя проверить production-верификатором as-is | Запуск верификатора на извлечённых стадиях падает на layout; in-memory прогон его же функций с допуском маркера — 34/34 OK | Допускать опциональный пустой маркер в layout-проверках верификатора (как в `package_native_vortex.read_stage`) либо документировать процедуру проверки зеркал; зарегистрировать как P3-наблюдение |
| N-02 | P3 | `quality/DEFECT_REGISTER.md:712-713` (PDAR-027) | План исправления PDAR-027 содержал «добавить host-тест и целевой игровой сценарий»; host-тест не добавлен (`tests/` не изменялись, 108 проверок), в записи «выполнено» это не отражено и не superseded явно. Статус не CLOSED, критерий закрытия (CI/игровая проверка либо waiver) не нарушен, но трассируемость план→факт неполна | Diff `cc53fc7..643ab12 -- source/native/tests` пуст; статический подсчёт 108 | Явно дополнить запись: host-тест для поведения автомата в ядре неприменим/заменён статической ревизией + целевым игровым сценарием respawn (NOT RUN), либо добавить тест при возможности; не закрывать до выполнения критерия |

## 3. Подтверждение исправлений PDAR-027/028/029

### PDAR-027 (R-07) — **ПОДТВЕРЖДЕНО в исходниках (FIXED-SOURCE), не CLOSED**
- `scan.pda_any_seen` полностью удалён: поле `ScanState` (`pda_core.c:1013-1016`),
  сброс в `scan_start` (1043), установка в `scan_step` (бывш. 1124); остаточных
  ссылок в коде нет.
- `SH_IDLE` (`pda_core.c:1966-1980`): auto-skip теперь требует **только**
  `worker_real_pda_open(&live_snap.manager)` — реальный `W_PDABookView_C` в
  `OpenViews` (двойное чтение, `capture_binding` + класс каждой entry).
  Собственный предпрогретый вид (не в `OpenViews` после восстановления) больше
  не подавляет prewarm нового контроллера; короткого замыкания `||` нет.
- Fail-closed сохранён: `consumed_has`/`consumed_add` (лимит 64 →
  `REFUSE_CONTROLLER_LIMIT` → терминальный `SH_CONFLICT`), skip только
  `want_auto && !want_manual`, consumption до prewarm (1988) исключает циклы
  повторов; дедлайны 30/120 с не изменены. `job_start`/`PDA_SHADOW_SKIP
  real_open`/ветки PREWARM/WAIT_START не изменены; авторитетная game-thread
  проверка `pda_plan_shadow_insert` остаётся барьером перед любой записью.
  `pda_auto_skip_for_real_open` сохранена в политике и используется только с 0
  (plan-based, `pda_core.c:1796`); 5 host-проверок функции не изменялись.
- Игровой сценарий respawn/смена контроллера после цикла — **NOT RUN**.

### PDAR-028 (R-08) — **ПОДТВЕРЖДЕНО в исходниках (FIXED-SOURCE), не CLOSED**
- Общие поля `sh.openviews_prop_off`/`ov_prop_known`/`ov_cls` удалены из
  `ShadowState` и запись из `job_start` удалена; остаточных `sh.ov_*` в коде
  нет.
- Введены `ovprop_game_cache`/`ovprop_worker_cache` (`pda_core.c:1419-1420`);
  `resolve_openviews_prop` и `read_openviews_ex` принимают кэш явно; обёртки
  `read_openviews` (game) и `worker_read_openviews` (worker) — единственные
  точки доступа.
- **Потоковая принадлежность проверена по всем вызовам:** game-кэш используется
  только в `do_restore` (1729, 1748), `job_start` (1768, 1839), `job_tick`
  (1866) — все выполняются исключительно внутри `shadow_job` через
  `pda_tick_wrapper` на game-thread; worker-кэш — только
  `worker_real_pda_open` (1490; вызовы 1972/2009/2045 из `shadow_worker_step`)
  и `diagnostics_update` (1539; вызов только из `worker_thread:2226`). Иных
  потоков, читающих `OpenViews`, нет: Lua-мост лишь постит `cmd_slot` (atomic
  CAS), ASI/loader вызывает `PDA_Start*`. Кросс-поточных чтений/записей кэша
  нет, в т.ч. в quarantine-сценарии inflight-job.
- Проверки не ослаблены: `valid_binding` менеджера, `size==16/dim==1/
  off<manager_size`, count≤capacity≤64, выравнивание указателя, двойное чтение
  entries и заголовка, fail-closed возврат 0 — идентичны прежним
  (`read_openviews_ex:1438-1470`). Новых аллокаций/хендлов нет (два статических
  struct).
- Игровая проверка смены мира — **NOT RUN**.

### PDAR-029 (R-09) — **ПОДТВЕРЖДЕНО (FIXED-SOURCE + HOST-PASS/CI), не CLOSED**
- `ci.yml:134-137`: шаг создания пустого `PDAReadyComboMarker.pak` в **обеих**
  стадиях после verify и **перед** upload внутри `package` job; `: >` fail-closed
  при отсутствии стадии (bash `-e`). Пиновые SHA actions, `permissions: contents:
  read`, pinned apt, hygiene-проверки сохранены.
- `package_native_vortex.py:46-51`: опциональный маркер принимается **только
  пустым** (непустой → `SystemExit`), удаляется перед сверкой точного состава,
  `write_zip` канонически пересоздаёт его (0 Б) и перепроверяет после записи;
  `combo_conditions_ok` сохранён; `--version` по умолчанию `1.2-Alpha3`.
- **Фактические артефакты подтверждают:** оба ZIP содержат
  `Stalker2/Binaries/Win64/PDAReadyComboMarker.pak` 0 Б (SHA256 пустого файла
  `e3b0c442…`), корень только `Stalker2/`, состав точный; серверные digest
  артефактов GitHub API совпадают с локальными ZIP побайтово.
- Ограничение: реальная установка зеркала через Vortex не проверялась (offline
  UNVERIFIED); наблюдение N-01 (верификатор не принимает маркер в layout).

## 4. Сверка артефактов / CI / SHA / документации

| Объект | Заявлено | Проверено ревизором | Итог |
|---|---|---|---|
| HEAD / worktree | `df314f2`, dev/1.2, чист | `git rev-parse`/`status` | **ДА** |
| Freeze после `643ab12` | docs-only | diff `643ab12..df314f2` по runtime/tests/tools/.github пуст | **ДА** |
| ASI stage ZIP | 34 080 Б, `ca6ad6ea…b6cd` | локальный SHA256 + digest artifact API 17808205557 | **ДА** |
| UE4SS stage ZIP | 36 297 Б, `ebcda2c1…3fcf` | локальный SHA256 + digest artifact API 17806718820 | **ДА** |
| `PDANativeCore.dll` | 63 488 Б, `57eb3501…c1ab`, одинаков | SHA256 обеих копий, побайтовое равенство | **ДА** |
| `PDAReadyASI.asi` / `PDABootstrap.dll` | не менялись | `f2aa6ea0…` / `f1f1ea84…` байт-идентичны проверенным Alpha 2 | **ДА** |
| Combo-маркер | 0 Б в обеих стадиях/ZIP | 0 Б, `e3b0c442…`, в ZIP и extracted | **ДА** |
| PE/экспорты/SSP/маркеры | PE32+ x64, 6 экспортов, SSP | production `parse_pe`/`ssp_guard_call_count`: x64 все 3, экспорты точные, SSP **35/1/2**, `luaopen_PDABootstrap`, импорт core в ASI; все 23 обязательных маркера incl. `PDA Native Core 1.2 Alpha 3`; маркер Alpha 2 отсутствует; запрещённые profile/bcrypt-токены отсутствуют | **PASS (34/34)** |
| `main.lua`/конфиги | равенство исходникам | побайтово равны HEAD; `AutoShadow=1/ShadowSeconds=3/Diagnostics=0`; `enabled.txt` пуст | **ДА** |
| Push CI 51683141653 | success, 108 host/71 Lua/verify PASS | API: head_sha `643ab12`, event push, conclusion success; все шаги jobs success; 108 подтверждено статически; Lua-файл не менялся | **ДА** (сырые логи недоступны) |
| Dispatch CI 51683248984 | success, артефакты | API: head_sha `643ab12`, workflow_dispatch, success; 3 артефакта, digest совпадают | **ДА** |
| Публикация Alpha 3 | не публиковался | API releases: последний — `v1.2-alpha2-test1-cc53fc7`; Alpha 3 release/tag отсутствует | **ДА** |
| Реестр | 027/028/029 FIXED-SOURCE+HOST-PASS/CI, не CLOSED; 030 OPEN | записи прочитаны; Issue #10 open; ложных CLOSED/GAME-PASS нет | **ДА** |
| Матрица/прогресс | OFF-036 HOST-PASS; G-204a/a2 PARTIAL, G-204v INVALID/BLOCKED; 81/100 без изменений; стадия 3/7 | TEST_MATRIX/WORK_PROGRESS/WORK_ITEMS/ACCEPTANCE/итерация 25/README/CHANGELOG согласованы; прежние доказательства сохранены | **ДА** |
| Отражение ограничений | игровые сценарии Alpha 3 NOT RUN; stable/Nexus не одобрены | явно во всех документах и итерации 25 | **ДА** |

## 5. Остаточные риски и условия до стабильного релиза

1. **Игровые ворота Alpha 3 не выполнены и ревизией не заменяются:**
   respawn/смена контроллера после цикла (PDAR-027), D0+смена мира/
   `PDA_CONTEXT_LOST` (PDAR-022), `PDA_SHADOW_SKIP real_open` prewindow
   (PDAR-023), Steam/ASI-матрица, полная матрица конфигов, 2ч+ soak,
   производительность/память — NOT RUN на `643ab12`. Доказательства `cc53fc7`
   на Alpha 3 автоматически не переносятся.
2. **PDAR-030 (OPEN, P2, Issue #10):** видимый A/B 1.1 vs 1.2 заблокирован
   внешним DeskDive-конфликтом/paused-сессией (G-204v INVALID/BLOCKED, не
   продукт); hidden A/B не подтвердил гипотезу более быстрого prewarm 1.1.
3. **PDAR-024/025** — OPEN/BLOCKED; **PDAR-022/023/026/027/028/029** — не
   CLOSED до принятия/критериев.
4. **Предсуществующие остаточные риски** (дельтой не изменены): D0-watch
   семантика при живых bindings; quarantine-inflight разделение `sh.*`; worker-
   вызовы FName/GMalloc с SEH; кэш offset keyed по указателю класса без
   инвалидации (fail-closed mitigations сохранены); waiver-усиления Alpha 1.2
   (CSPRNG cookie, MSVC, per-TU SSP, junction/symlink, стресс-тест лога).
5. **N-01/N-02 (P3):** согласовать верификатор с маркером в зеркалах;
   дополнить трассируемость плана PDAR-027 (host-тест не добавлен — явно
   зафиксировать замену/обоснование).
6. Публичная доставка — только через `package_native_vortex.py`/Release с
   проверкой URL/SHA256; CI-зеркала — внутренние. Stable/Nexus — только после
   игровых ворот и явного одобрения владельца.

## 6. Вердикт D04 по дельте `cc53fc7..643ab12` (+docs `df314f2`): **PASS WITH CONDITIONS**

В объёме дельты **нет новых P0/P1/P2 находок**. Исправления PDAR-027/028/029
подтверждены построчным анализом исходников, статическими PE/ZIP-проверками
production-функциями верификатора (34/34 OK) и независимой сверкой с публичным
GitHub API (runs success на точном SHA, серверные digest артефактов совпадают
с локальными). Прежние исправления и fail-closed не ослаблены; runtime
заморожен; документация не содержит ложных CLOSED/GAME-PASS/публикаций; баллы
обоснованно не начислялись. Два новых наблюдения P3 (N-01/N-02) не блокируют
дельту.

**Условия:** принятие отчёта владельцем (с учётом раскрытого ограничения
независимости); регистрация N-01/N-02; выполнение целевых игровых сценариев и
внешних ворот на точном SHA `643ab12` перед допуском как полностью игрово
проверенного кандидата; PDAR-027/028/029 не CLOSED до выполнения критериев
реестра.

**Настоящая ревизия не заменяет игровые проверки, не является разрешением на
публикацию/stable/Nexus, не закрывает PDAR-030 и не начисляет баллы.**
