# PDA Ready — Early PDA Initialization

Мод для **S.T.A.L.K.E.R. 2: Heart of Chornobyl**, выполняющий раннюю
инициализацию и прогрев объекта КПК (`W_PDABookView`) до первого открытия,
чтобы уменьшить задержку и «холодную» загрузку страниц интерфейса.

> **Обязательное требование:** для работы мода нужен подходящий загрузчик:
> **актуальный UE4SS, совместимый с установленной версией игры** (для
> UE4SS-редакции), либо **Ultimate ASI Loader x64** (для ASI-редакции).
> Загрузчик не входит в архив мода и устанавливается отдельно. После обновления
> игры (включая патч 2.1.5 от 21.12.2026) сначала обновите/восстановите
> совместимый UE4SS и его сигнатуры; иначе Lua-моды могут не запускаться.
> Мод не заменяет и не чинит UE4SS.

[English version below](#english)

---

## Русский

### Текущий статус репозитория

- Историческая базовая версия **1.1 (RC1)** сохранена в `baseline/1.1/` и
  `runtime/1.1/` (архив 22 334 байта, SHA256
  `ab5956d8de8d9540579300a12ad2d3f05539c838c255ed1a34c612be4db6e0c7`).
  **1.1 RC1 не рекомендуется к установке** до исправления дефекта **PDAR-001**:
  по внешним диагностическим данным ESR-076 зафиксированы падения
  `UE4SS.dll` (`ACCESS_VIOLATION`) и Lua-ошибки при использовании
  `PDALifecycleProbe` вместе с другими UE4SS-модами (включая
  `NoTutorialTab`). Подробности — `quality/DEFECT_REGISTER.md`.
- **1.2 Alpha 1** — внутренний тестовый кандидат, **не публичный релиз**.
  Исходники нативного ядра и загрузчиков находятся в `source/native/`;
  отчёты и результаты проверок — в `quality/`.
- **1.2 Alpha 3 test1 (2026-12-25, тестовый prerelease `v1.2-alpha3-test1-643ab12`, НЕ финальный релиз):** runtime
  `643ab12b4a162cb4b02a0197a86400f172246dbe`; исправлены P3 D04 Alpha 2:
  **PDAR-027** (auto-skip только по реальному `OpenViews`, удалён
  `scan.pda_any_seen`), **PDAR-028** (раздельные per-thread кэши `OpenViews`,
  общие `sh.ov_*` удалены), **PDAR-029** (пустой `PDAReadyComboMarker.pak` в
  CI-стадиях + приём маркера упаковщиком); маркер версии `1.2 Alpha 3`.
  CI push `51683141653` success (108 host, 71 Lua, native verify PASS);
  dispatch `51683248984` success (ASI stage ZIP 34 080 Б `ca6ad6ea…`, UE4SS
  36 297 Б `ebcda2c1…`; оба содержат `Stalker2/` и пустой combo-маркер;
  core 63 488 Б `57eb3501…`). PDAR-027/028/029 —
  FIXED-SOURCE+HOST-PASS/CI, не CLOSED до принятия и целевых игровых
  сценариев. **Тестовый prerelease:**
  https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha3-test1-643ab12
  (test candidate, not final release; release id `497177399`; ASI/UE4SS ZIP,
  Source ZIP, SHA256SUMS, notices; все 5 публичных URL проверены, локальные/
  D-копии созданы); заменяет для тестирования Alpha 2 test1 `cc53fc7`,
  старые релизы не изменялись.
  **D04 Alpha 3** (`cc53fc7..643ab12`, Qwen4 Max): **PASS WITH CONDITIONS**,
  новых P0/P1/P2 нет; N-01/N-02 → PDAR-031/032 исправлены (`64b5c01`:
  верификатор принимает опциональный пустой combo-маркер, CI добавляет его
  до verify; push `51684649073` success, dispatch `51684704207` success);
  addendum подтвердил N-01/N-02 FIXED и выявил N-03 → **PDAR-033**
  (незакоммиченные статусы) — исправлен коммитом `82a2027`; runtime `643ab12`
  не менялся; **владелец принял D04 Alpha 3 + addendum 2026-12-25 для
  внутреннего тестирования с условиями; PDAR-031/033 CLOSED**; PDAR-027/028/
  029/032, игровые сценарии и stable/Nexus остаются. **G-205b PASS**
  базового hidden-цикла Alpha 3 (UE4SS, GOG ~100 модов, D1, `cycle_done`
  208,6 с; 0 tick reject/conflict/timeout/ошибок Lua/AOB/ACCESS/Crash;
  runtime/сейвы восстановлены); G-205a — hidden HUD timeout (PARTIAL/BLOCKED,
  не product FAIL); целевые сценарии/видимый A/B/Steam остаются.
  Дополнительно Alpha 3 hidden: **G-206a PASS ASI** (`cycle_done` 109,6 с;
  prewarm 172 мс, shadow closed 3047 мс, 1 tick reject пережит, 0 ошибок),
  **G-206b PASS UE4SS D0+20s idle** (`cycle_done_idle` 113,5 с; D0, 0 ошибок,
  `PDA_CONTEXT_LOST`=0); runtime/сейвы восстановлены. **Итерация 28 (2026-12-25,
  runtime `643ab12` не менялся):** видимые GOG-сценарии — **G-207c Alpha 3
  UE4SS** и **G-207e Alpha 3 ASI** PASS цикла/КПК (0/1 tick reject, shadow_end
  3110/3000 мс, FMTX/FJ display reused), **G-207b baseline 1.1** с wake PASS
  цикла/КПК, **G-207d Alpha 2 test1** PASS (14 транзиентных tick reject, 4359 мс);
  G-207a baseline 1.1 без wake — crash `EXCEPTION_ACCESS_VIOLATION` в UE4SS на
  стартовом экране (наблюдение PDAR-001, не Alpha 3); **G-208f** PASS
  `PDA_SHADOW_SKIP real_open` prewindow; **G-209b/c** UE4SS+ASI D0 PASS
  (`PDA_CONTEXT_LOST`, новый контроллер в том же manager, prewarm=2,
  shadow_done=2, 0 ошибок); **G-210a Steam 2.1.5 ASI visible** PASS;
  **G-211a–p матрица 16/16 PASS** (GOG hidden, 8 cycle + 8 no-write
  AutoShadow=0); **G-212a 2ч+ soak PASS** (7260,6 с, from_ready 7230,5 с,
  `PDA_SHADOW_DONE`=1, 0 tick reject/конфликтов/timeout/ошибок, CSV 1363:
  private 13,4→13,8 ГБ плато без утечки, WS 19,0→12,0 ГБ). Баллы **81/100
  (81%) без изменений**; PDAR-022/023/027 — GAME-PASS целевых сценариев, но
  **не CLOSED** (Issue/решение владельца); PDAR-030, PDAR-024/025, PDAR-001
  остаются OPEN; PDAR-028/029/032 не CLOSED; stable/Nexus не одобрены.
  Отчёт: `quality/results/2026-12-25-iteration-28-alpha3-visible-targeted.md`.
- **1.2 Alpha 2 test1 (2026-12-24, тестовый prerelease, НЕ финальный релиз):**
  runtime `cc53fc7`; изменения — остановка непрерывного скана `GUObjectArray` в
  idle/`SH_CONFLICT` (PDAR-022), пропуск auto-shadow после реального открытия
  КПК и паритет `shadowSeenRealOpen` 1.1 (PDAR-023), append-only рост
  `GUObjectArray` в скане (PDAR-026), `PDA_PERF`-маркеры при `Diagnostics=1`.
  GOG hidden проверки на `cc53fc7` (~100-модовый профиль): UE4SS базовый цикл
  PASS (G-202o), `AUTO_SKIP existing_pda` PASS (G-202p), `Diagnostics=0` цикл +
  20 с idle PASS (G-202q); ASI PASS (G-202r). D04 дельта-ревизия
  `3aca70d..cc53fc7` (Qwen4 Max, отдельная модель/вендор) — **PASS WITH
  CONDITIONS**, принята владельцем для внутреннего теста; P3 PDAR-027/028/029,
  PDAR-024 и PDAR-025 остаются условиями до стабильного релиза. **PDAR-021
  закрыт** (Issue #4; test3 подтверждён логами и владельцем). Тестовый
  prerelease: https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha2-test1-cc53fc7
  (test candidate, not final release; ASI/UE4SS ZIP + Source ZIP + SHA256SUMS +
  notices; публичные URL проверены); стабильный релиз/Nexus не одобрены.
  Остаются видимый тест владельца GOG/Steam и целевые сценарии (D0+смена мира,
  `PDA_SHADOW_SKIP real_open` prewindow, respawn/смена контроллера). Прогресс
  81/100 (81%), B7 3/5.

### Кандидат 1.2 Alpha 3 (тестовый prerelease, не stable)

- **Runtime:** `643ab12b4a162cb4b02a0197a86400f172246dbe` (маркер `1.2 Alpha 3`);
  **PDAR-027** — в `SH_IDLE` auto-skip только при реальном открытом КПК в
  `OpenViews` (`worker_real_pda_open`), удалён `scan.pda_any_seen`;
  **PDAR-028** — раздельные кэши offset'а `OpenViews` для worker и
  game-thread jobs (`ovprop_worker_cache`/`ovprop_game_cache`), общие
  `sh.ov_*` удалены; **PDAR-029** — CI `package` job добавляет пустой
  `PDAReadyComboMarker.pak` в обе стадии, `package_native_vortex.py` принимает
  пустой маркер в стадии и пересоздаёт канонически. `verify_native_build.py`
  проверяет маркер `1.2 Alpha 3`.
- **Проверки:** CI push [51683141653](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51683141653)
  success (108 host, 71 Lua, native verify PASS); dispatch
  [51683248984](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51683248984)
  success: `PDA-Ready-1.2-Alpha3-ASI-stage` ZIP 34 080 Б
  `ca6ad6ea…`, `PDA-Ready-1.2-Alpha3-UE4SS-stage` ZIP 36 297 Б `ebcda2c1…`;
  оба после извлечения содержат только `Stalker2/` и пустой
  `PDAReadyComboMarker.pak` 0 Б; core 63 488 Б `57eb3501…` одинаков в ASI/
  UE4SS.
- **Статус:** тестовый prerelease `v1.2-alpha3-test1-643ab12`
  (test candidate, not final release; release id `497177399`; 2026-12-25;
  ассеты и публичные URL проверены — см. `quality/TEST_MATRIX.md` OFF-039);
  PDAR-027/028/029 — FIXED-SOURCE+HOST-PASS/CI, не CLOSED до принятия и
  целевых игровых сценариев; PDAR-031/033 CLOSED; PDAR-032 не CLOSED.
  Открытые вопросы: PDAR-030 (видимый A/B 1.1 vs Alpha 2 заблокирован
  DeskDive host conflict/paused; hidden A/B не показал преимущества 1.1),
  PDAR-024/025, PDAR-022/023/026 (не CLOSED), Steam/внешние ворота.

### Кандидат 1.2 Alpha 2 (тестовый prerelease, не stable)

- **Что изменено в runtime (относительно `3aca70d`):**
  - полный скан `GUObjectArray` останавливается после стабилизации контекста
    при `Diagnostics=0`; worker проверяет bindings раз в ~500 мс и
    перезапускает скан при `PDA_CONTEXT_LOST` (новый мир/контроллер);
  - при `Diagnostics=1` сохраняется медленный диагностический монитор
    (`PDA_DIAG`/`PDA_DIAG_VIEW`/`PDA_DIAG_OPENVIEWS`, пауза 20 мс/шаг) и
    добавляются `PDA_PERF event=... ms=...` для замера стабилизации/prewarm/
    shadow;
  - auto-shadow не запускается и не повторяется после реального открытия КПК:
    `AUTO_SKIP existing_pda` в `SH_IDLE` или `PDA_SHADOW_SKIP real_open` в
    prewindow/job_start; ручные команды `PDAShadowTest*` сохраняют контракт;
  - темп worker: 5/25 мс на подготовке, 20 мс для диагностического монитора,
    20 мс в активном shadow, 50 мс в idle/`SH_CONFLICT`;
  - скан допускает append-only рост `GUObjectArray` при неизменных chunks
    (PDAR-026); уменьшение `num`/смена chunks по-прежнему сбрасывают проход
    fail-closed.
- **Ограничения/статус:** **GOG hidden Alpha 2 (`cc53fc7`, ~100-модовый профиль)
  — UE4SS: базовый цикл PASS (G-202o, 93,9 с), `AUTO_SKIP existing_pda` PASS
  (G-202p), `Diagnostics=0` цикл + 20 с idle PASS (G-202q); ASI PASS (G-202r,
  104,4 с, `PDA_ADAPTER=ASI`, context stable 74,7 с, prewarm 235 мс, shadow
  3000 мс), 0 ошибок, окружение/test3 восстановлены.** Целевые сценарии
  D0+смена мира, `PDA_SHADOW_SKIP real_open` в prewindow, respawn/смена
  контроллера и Steam Alpha 2 не выполнялись; независимая D04-дельта-ревизия `3aca70d..cc53fc7` выполнена
  отдельной моделью Qwen4 Max (Muse Ember 1.1 недоступна в регионе) —
  **PASS WITH CONDITIONS**, новых P0/P1/P2 нет; P3 R-07/R-08/R-09
  зарегистрированы как PDAR-027/028/029 (OPEN; условие до stable);
  `PDAR-024` требует кооперации с авторами сторонних модов или waiver
  владельца; `PDAR-025` требует чистого A/B-замера; **решение владельца
  2026-12-24:** D04 принят для внутреннего теста, **PDAR-021 закрыт**, 2 балла
  B7 восстановлены — **81/100 (81%)**, B7 3/5; публикация нового prerelease
  Alpha 2 — после оставшихся hidden-проверок; стабильный релиз/Nexus не
  одобрены.
  не выполнялась; ревизия не разрешает релиз.

### Кандидат 1.2 Alpha 1 (внутренний, не публичный релиз)

- **Архитектура:** единое нативное ядро `PDANativeCore.dll` и два тонких
  загрузчика:
  - **ASI:** `PDAReadyASI.asi` (Ultimate ASI Loader x64) + `PDANativeCore.dll`;
  - **UE4SS:** `PDABootstrap.dll`, `main.lua` (только загрузка ядра и тонкий
    мост команд, без Lua-логики жизненного цикла) + то же ядро.
- **Динамическое обнаружение:** поиск функций и структур игры по проверяемым
  PE-паттернам и runtime-валидации layout, без привязки к SHA256 конкретного
  EXE. При несоответствии layout/паттернов мод безопасно отключается
  (fail-closed).
- **Возможности:** автоматический прогрев и теневое открытие КПК
  (`AutoShadow=0|1`, `ShadowSeconds=3|5`), необязательная диагностика
  (`Diagnostics=0|1`), восстановление состояния после окна, одна попытка на
  подтверждённую личность контроллера, команды `PDAShadowTest` /
  `PDAShadowTest5` / `PDAShadowAbort` в UE4SS-редакции.
- **Проверено на внутреннем кандидате (dev-SHA `3aca70d`; отдельные
  доказательства на `2bf5cd2`):**
  - **Доступен исправленный тестовый prerelease для Vortex:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha1-test3-3aca70d (test candidate, **не** финальный релиз). Он заменяет test1 (Vortex ставил его как `scripts` и не разворачивал `PDANativeCore.dll`, PDAR-021) и test2 (combo-маркер `VortexComboMarker.pak` совпадал по имени с ESR-ZoneRanking-Bridge и вызывал безобидный конфликт). В test3 combo-маркер называется уникально — `Stalker2/Binaries/Win64/PDAReadyComboMarker.pak` (0 Б); runtime-бинарники те же (`3aca70d`).
  - GOG 2.1.0, скрытый рабочий стол (`2bf5cd2`): полная матрица **16/16**
    комбинаций (`ASI`/`UE4SS` × `AutoShadow=0/1` × `ShadowSeconds=3/5` ×
    `Diagnostics=0/1`), окружения восстановлены;
  - GOG 2.1.0, полный локальный 13-модовый профиль + `PDALifecycleProbe`:
    финальный **2ч+ soak** на `2bf5cd2` (7200,2 с после готовности) и
    owner-approved early-stop soak на `3aca70d` (4496,1 с от готовности без
    тенденций утечки/деградации; полные 7200 с не выдержаны), без ошибок
    Lua/AOB/`ACCESS_VIOLATION` и без новых аварийных отчётов; полный теневой
    цикл, окружение и сохранения восстановлены;
  - GOG 2.1.0 hidden-циклы `3aca70d` (UE4SS и ASI) — PASS;
  - Steam 2.1.5, видимый запуск: полные циклы `AutoShadow=1` на **UE4SS**
    (`3aca70d`, 15-минутный прогон на текущем ~100-модовом профиле владельца,
    ручной ввод владельца) и **ASI** (`2bf5cd2`), с временным применением и
    последующим восстановлением фикса сигнатур UE4SS для 2.1.5;
  - автоматическая сборка и проверки CI на `3aca70d`: **89 host-проверок,
    71 Lua-тест**, `verify_native_build.py` PASS;
  - независимые security-ревизии D04 (Muse Ember 1.1): финальная дельта
    `173ef9f..3aca70d` — **PASS WITH CONDITIONS** (P0/P1/P2 нет), отчёт
    принят владельцем 2026-12-24; `PDAR-018/019/020` и ранее
    `PDAR-011/015/016` закрыты с задокументированными ограниченными waiver
    по остаточным усилениям; waiver не является разрешением на публичный
    релиз.
- **Ограничения и известные вопросы:**
  - **`PDAR-001` — CLOSED по решению/waiver владельца (2026-12-24):**
    положительный 15-минутный Steam-цикл `3aca70d` на ~100-модовом профиле
    выполнен; исходный 101-модовый профиль ESR-076, собственное негативное
    воспроизведение 1.1 и root cause не воспроизводились (остаточный риск);
  - полная 16-комбинационная матрица, производительность/память вне
    hidden-idle и Steam ASI на `3aca70d` отдельно не измерялись (owner
    waiver); Steam hidden-desktop/полная матрица, Steam 2ч+ soak и исходный
    101-модовый профиль не выполнены;
  - ограниченные waiver по остаточным P3 и решения владельца для внутреннего
    Alpha 1.2 не закрывают требования стабильного релиза;
  - стабильный релиз и публикация в Nexus не выполнялись; test1 и test2
    заменены исправленным `v1.2-alpha1-test3-3aca70d` (уникальный combo-маркер
    `PDAReadyComboMarker.pak`, PDAR-021, test candidate, not final release);
    прогресс 79/100 (79%), стадия 3/7, полностью завершены 2/7, B7 1/5 (2 балла
    B7 за упаковку/prerelease приостановлены до подтверждения исправленной
    установки владельцем); ожидается повторная GOG-проверка владельца 10–15
    минут и вердикт.
- Подробные отчёты, SHA256 артефактов и статусы ворот — `quality/ACCEPTANCE.md`,
  `quality/TEST_MATRIX.md`, `quality/WORK_PROGRESS.md`, `quality/WORK_ITEMS.md`,
  `quality/DEFECT_REGISTER.md` и `quality/results/`.

### Установка через Vortex

1. Установите подходящий загрузчик: **актуальный UE4SS**, совместимый с вашей
   версией игры (UE4SS-редакция), либо **Ultimate ASI Loader x64**
   (ASI-редакция).
2. Используйте проверенный Vortex-совместимый ZIP, опубликованный только после
   прохождения ворот приёмки и одобрения владельца; внутренние тестовые
   сборки не являются публичным релизом.
3. В Vortex: **Mods → Install from file** → выберите ZIP → включите мод →
   **Deploy**.
4. В корне архива только `Stalker2/`. Состав редакций:
   - **UE4SS:** `Stalker2/Binaries/Win64/PDANativeCore.dll` и
     `Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/` (`enabled.txt`,
     `Scripts/main.lua`, `Scripts/PDABootstrap.dll`, `Scripts/ShadowConfig.txt`);
   - **ASI:** `Stalker2/Binaries/Win64/PDANativeCore.dll`,
     `PDAReadyASI.asi`, `PDAShadowConfig.txt`.
   Исходников, логов, промежуточных файлов и вложенных архивов внутри
   runtime-ZIP нет.

### Настройка

Файл конфигурации:

- **UE4SS:** `Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/ShadowConfig.txt`;
- **ASI:** `Stalker2/Binaries/Win64/PDAShadowConfig.txt`.

Формат файла (пример для тестового сохранения):

```ini
# PDA Shadow Open 1.2 Alpha 2. Test on a disposable save.
AutoShadow=1
ShadowSeconds=3
Diagnostics=0
```

- `AutoShadow=0|1` — автоматический прогрев и теневое окно;
- `ShadowSeconds=3|5` — длительность окна (только 3 или 5);
- `Diagnostics=0|1` — подробные диагностические строки (включать временно).
- Некорректный, неполный или содержащий лишние параметры конфиг отключает
  автоматический режим (fail-closed) и пишет диагностику в лог.

### Команды консоли (диагностика, UE4SS-редакция)

- `PDAShadowTest` — тест 3 секунды.
- `PDAShadowTest5` — тест 5 секунд.
- `PDAShadowAbort` — отмена и восстановление состояния.

Команды доступны через тонкий Lua-мост к нативным экспортам ядра. Запускайте
их только при готовом прогретом кандидате; во время теста не открывайте КПК и
другое UI. Ответы и отказы (`SHADOW_QUEUED`, `SHADOW_REFUSE ...`,
`PDA_SHADOW_DONE`, `SHADOW_ABORT_IDLE`) пишутся в `PDAReady.log`; при
`not_ready`/`reflection_unavailable` повторите команду после стабилизации
контекста.

### Лог

Нативное ядро пишет `Stalker2/Binaries/Win64/PDAReady.log`. Тонкий
UE4SS-мост дополнительно пишет строки о регистрации команд в `UE4SS.log`.
Не публикуйте сырые пользовательские логи, сохранения и адреса памяти; для
отчётов используйте обезличенные сводки и SHA256.

### Совместимость и безопасность

- Проверенные платформы: GOG 2.1.0 и Steam 2.1.5 (в применимом объёме,
  указанном в `quality/TEST_MATRIX.md`); для UE4SS-редакции требуется
  актуальный/исправленный UE4SS, для ASI-редакции — Ultimate ASI Loader x64.
- Мод не обращается к сети, не запускает процессы, не использует реестр и не
  изменяет сохранения; запись ведётся в лог и в проверяемые временные поля
  игры с восстановлением состояния. Перед игровыми тестами делайте резервную
  копию сохранений, конфигов, `mods.txt` и runtime (см. `docs/TESTING.md`).
- Публикация в Nexus и стабильный релиз — только с явного одобрения владельца.

### Ссылки

- Журнал качества: `quality/ACCEPTANCE.md`, `quality/TEST_MATRIX.md`,
  `quality/WORK_PROGRESS.md`, `quality/WORK_ITEMS.md`,
  `quality/DEFECT_REGISTER.md`, `quality/results/`.
- Правила тестирования: `docs/TESTING.md`.
- Архитектура и исходники: `docs/ARCHITECTURE.md`,
  `source/native/README.md`, `source/README.md`.
- План версии и аудит baseline: `docs/NEXT_VERSION_PLAN.md`,
  `quality/results/2026-12-22-baseline-1.1-audit.md`.

---

## English

**PDA Ready — Early PDA Initialization** is a mod for **S.T.A.L.K.E.R. 2: Heart of
Chornobyl** that preloads/prewarms the PDA view (`W_PDABookView`) before the
first open, reducing cold PDA page-load lag.

> **Requirement:** the mod needs a compatible loader: a **current UE4SS build
> compatible with your game version** (UE4SS edition) or **Ultimate ASI Loader
> x64** (ASI edition). The loader is not bundled and must be installed
> separately. After a game update (including patch 2.1.5 from 2026-12-21),
> update/repair UE4SS and its signatures first; otherwise Lua mods may not
> start. This mod does not replace or repair UE4SS.

### Repository status

- Historical baseline **1.1 (RC1)** is preserved in `baseline/1.1/` and
  `runtime/1.1/` (archive 22,334 bytes, SHA256
  `ab5956d8de8d9540579300a12ad2d3f05539c838c255ed1a34c612be4db6e0c7`).
  **1.1 RC1 is not recommended** until **PDAR-001** is resolved: external
  diagnostic runs (ESR-076) recorded `UE4SS.dll` `ACCESS_VIOLATION` crashes and
  Lua errors correlated with `PDALifecycleProbe` in multi-mod UE4SS profiles
  (notably with `NoTutorialTab`). See `quality/DEFECT_REGISTER.md`.
- **1.2 Alpha 1** is an internal test candidate, **not a public release**.
  Native core and loader sources are in `source/native/`; reports and test
  evidence are in `quality/`.
- **1.2 Alpha 3 test1 (2026-12-25, test-candidate prerelease `v1.2-alpha3-test1-643ab12`, NOT final release):** runtime
  `643ab12b4a162cb4b02a0197a86400f172246dbe` (version marker `1.2 Alpha 3`);
  fixes P3 D04 Alpha 2: PDAR-027 (auto-skip only on real `OpenViews` via
  `worker_real_pda_open`, removed `scan.pda_any_seen`), PDAR-028 (per-thread
  `OpenViews` offset caches for worker/game jobs, removed shared `sh.ov_*`),
  PDAR-029 (CI package job adds empty `PDAReadyComboMarker.pak` to both stage
  mirrors; `package_native_vortex.py` accepts an empty stage marker and
  re-adds it canonically). CI push `51683141653` success (108 host, 71 Lua,
  native verify PASS); dispatch `51683248984` success (ASI stage ZIP 34,080 B
  `ca6ad6ea…`, UE4SS 36,297 B `ebcda2c1…`; both extract to `Stalker2/` with
  empty combo marker; core 63,488 B `57eb3501…`). PDAR-027/028/029 are
  FIXED-SOURCE+HOST-PASS/CI, not CLOSED pending owner-accepted review and
  targeted game scenarios. Test prerelease:
  https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha3-test1-643ab12
  (test candidate, not final release; release id `497177399`; ASI/UE4SS ZIP +
  Source ZIP + SHA256SUMS + notices; all 5 public URLs verified; local/D
  copies created); supersedes Alpha 2 test1 for testing, old releases unchanged.
  **Iteration 28 (2026-12-25, runtime unchanged):** visible GOG A/B/PDA cycles
  1.1 baseline (with wake) / Alpha 2 test1 / Alpha 3 UE4SS+ASI — PASS (Alpha 3
  0/1 transient tick rejects, shadow_end 3110/3000 ms; Alpha 2 14 rejects,
  4359 ms; baseline 1.1 without wake crashed with UE4SS `EXCEPTION_ACCESS_VIOLATION`
  at the startup screen — PDAR-001 observation, not Alpha 3); G-208f PASS
  `PDA_SHADOW_SKIP real_open` in prewindow; G-209b/c PASS D0+world/controller
  change after cycle on UE4SS+ASI (`PDA_CONTEXT_LOST`, new controller in the
  same manager, `prewarm_ok=2`, `shadow_done=2`, 0 errors); G-210a Steam 2.1.5
  ASI visible PASS; **G-211a–p Alpha 3 configuration matrix 16/16 PASS**;
  **G-212a 2h+ soak PASS** (7260.6 s total, `from_ready` 7230.5 s, `PDA_SHADOW_DONE=1`,
  0 tick rejects/conflicts/timeouts/errors, 1438 `PDA_DIAG`, 1363 CSV samples:
  private 13.4→13.8 GB plateau, WS 19.0→12.0 GB, handles 9142→9071, environment
  restored). PDAR-022/023/027 are FIXED-SOURCE+HOST-PASS/CI+GAME-PASS for targeted
  scenarios but **not CLOSED** pending owner/Issue decision; PDAR-030, PDAR-024/025,
  PDAR-001 remain OPEN; PDAR-028/029/032 not CLOSED; stable/Nexus not approved.
  Report: `quality/results/2026-12-25-iteration-28-alpha3-visible-targeted.md`.
- **1.2 Alpha 2 test1 (2026-12-24, test-candidate prerelease, NOT final release):**
  runtime `cc53fc7`; stops continuous `GUObjectArray` scanning in idle/
  `SH_CONFLICT` (PDAR-022), cancels auto-shadow after a real PDA open and
  restores 1.1 `shadowSeenRealOpen` parity (PDAR-023), tolerates append-only
  `GUObjectArray` growth (PDAR-026), adds `PDA_PERF` markers under
  `Diagnostics=1`. GOG hidden checks on `cc53fc7` (~100-mod profile): UE4SS
  base cycle PASS (G-202o), `AUTO_SKIP existing_pda` PASS (G-202p),
  `Diagnostics=0` cycle + 20 s idle PASS (G-202q); ASI PASS (G-202r). D04
  delta review `3aca70d..cc53fc7` (Qwen4 Max, independent model/vendor) —
  **PASS WITH CONDITIONS**, accepted by owner for internal testing; P3
  PDAR-027/028/029, PDAR-024 and PDAR-025 remain conditions until stable
  release. **PDAR-021 closed** (Issue #4). Test prerelease:
  https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha2-test1-cc53fc7
  (test candidate, not final release; ASI/UE4SS ZIP + Source ZIP + SHA256SUMS +
  notices; public URLs verified). Stable release/Nexus not approved. Owner's
  visible GOG/Steam test and targeted scenarios (D0+world change,
  `PDA_SHADOW_SKIP real_open` prewindow, respawn/controller change) remain.
  Progress 81/100 (81%), B7 3/5.

### 1.2 Alpha 2 candidate (dev, not published)

- **Runtime changes vs `3aca70d`:**
  - full `GUObjectArray` scans stop after context stabilisation when
    `Diagnostics=0`; the worker validates cached bindings every ~500 ms and
    restarts scanning on `PDA_CONTEXT_LOST` (new world/controller);
  - `Diagnostics=1` keeps the slow diagnostic monitor (`PDA_DIAG`/
    `PDA_DIAG_VIEW`/`PDA_DIAG_OPENVIEWS`, 20 ms/step) and adds `PDA_PERF
    event=... ms=...` timings for context stabilisation/prewarm/shadow;
  - auto-shadow does not start or retry after a real PDA open: `AUTO_SKIP
    existing_pda` in `SH_IDLE` or `PDA_SHADOW_SKIP real_open` in prewindow/
    job_start; manual `PDAShadowTest*` commands keep their contract;
  - worker sleep: 5/25 ms during preparation, 20 ms for diagnostic monitor,
    20 ms in active shadow, 50 ms in idle/`SH_CONFLICT`;
  - scans tolerate append-only `GUObjectArray` growth with unchanged chunks
    (PDAR-026); `num` decrease or chunk relocation still fail-closed resets the
    pass.
- **Ограничения/status:** **GOG hidden Alpha 2 (`cc53fc7`, ~100-mod profile)
  — base cycle PASS (G-202o, 93.9 s), `AUTO_SKIP existing_pda` PASS (G-202p),
  `Diagnostics=0` cycle + 20 s idle PASS (G-202q), 0 errors, environment/test3
  restored.** Targeted D0+world-change, `PDA_SHADOW_SKIP real_open` prewindow,
  respawn/controller-change and Steam Alpha 2 were NOT run; ASI GOG hidden
  base cycle PASS (G-202r, 104.4 s, `PDA_ADAPTER=ASI`);
  independent D04 delta review `3aca70d..cc53fc7` (independent model Qwen4 Max;
  Muse Ember 1.1 unavailable in region) — **PASS WITH CONDITIONS**, no new
  P0/P1/P2; P3 R-07/R-08/R-09 registered as PDAR-027/028/029 (OPEN), conditions
  until stable; `PDAR-024` needs cooperation with third-party mod authors or
  an owner waiver; `PDAR-025` needs a clean A/B measurement; **owner decision
  2026-12-24:** D04 accepted for internal testing, **PDAR-021 closed**, 2 B7
  points restored — **81/100 (81%)**, B7 3/5; new Alpha 2 prerelease only
  after remaining hidden checks; stable release/Nexus not approved.

### 1.2 Alpha 1 candidate (internal, not a public release)

- **Architecture:** one shared native core `PDANativeCore.dll` with two thin
  loaders:
  - **ASI:** `PDAReadyASI.asi` (Ultimate ASI Loader x64) + `PDANativeCore.dll`;
  - **UE4SS:** `PDABootstrap.dll`, `main.lua` (only loads the core and bridges
    console commands; no lifecycle logic in Lua) + the same core.
- **Dynamic discovery:** verifiable PE pattern resolution and runtime layout
  validation without an EXE SHA256 hash gate; fails closed on mismatch.
- **Features:** automatic prewarm and shadow PDA window (`AutoShadow=0|1`,
  `ShadowSeconds=3|5`), optional diagnostics (`Diagnostics=0|1`), state restore
  after the window, one attempt per verified controller identity, and console
  commands `PDAShadowTest` / `PDAShadowTest5` / `PDAShadowAbort` in the UE4SS
  edition.
- **Verified on the internal candidate (dev SHA `3aca70d`; separate evidence
  on `2bf5cd2`):**
  - **Corrected test-candidate prerelease for Vortex:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha1-test3-3aca70d (test candidate, **not** a final release). It replaces test1 (Vortex misdetected it as scripts-only and did not deploy `PDANativeCore.dll`, PDAR-021) and test2 (its combo marker `VortexComboMarker.pak` had the same filename as ESR-ZoneRanking-Bridge and caused a harmless conflict). Test3 uses the unique marker `Stalker2/Binaries/Win64/PDAReadyComboMarker.pak` (0 bytes); runtime binaries are unchanged (`3aca70d`).
  - GOG 2.1.0 hidden desktop (`2bf5cd2`): full **16/16** configuration matrix
    (`ASI`/`UE4SS` × `AutoShadow=0/1` × `ShadowSeconds=3/5` ×
    `Diagnostics=0/1`), environment restored after every run;
  - GOG 2.1.0 full local 13-mod profile + `PDALifecycleProbe`: final **2h+
    soak** on `2bf5cd2` (7200.2 s after ready) and an owner-approved
    early-stop soak on `3aca70d` (4496.1 s after ready with no leak/
    degradation trend; full 7200 s not reached), no Lua/AOB/`ACCESS_VIOLATION`
    errors and no new crash reports; full shadow cycle, saves/configs/logs
    restored;
  - GOG 2.1.0 hidden cycles on `3aca70d` (UE4SS and ASI) — PASS;
  - Steam 2.1.5 visible runs: full `AutoShadow=1` cycles on **UE4SS**
    (`3aca70d`, 15-minute run on the owner's current ~100-mod profile, manual
    owner key press) and **ASI** (`2bf5cd2`), with the temporary 2.1.5 UE4SS
    signature fix applied and restored;
  - CI build/checks on `3aca70d`: **89 host checks, 71 Lua tests**,
    `verify_native_build.py` PASS;
  - independent D04 security reviews (Muse Ember 1.1): final delta
    `173ef9f..3aca70d` — **PASS WITH CONDITIONS** (no P0/P1/P2), report
    accepted by the owner on 2026-12-24; `PDAR-018/019/020` and earlier
    `PDAR-011/015/016` are closed with documented limited waivers for
    residual hardening; waivers are not a release approval.
- **Known limitations:**
  - **`PDAR-001` — CLOSED by owner decision/waiver (2026-12-24):** a positive
    15-minute Steam cycle on `3aca70d` with the ~100-mod profile was
    completed; the original 101-mod GOG ESR-076 profile, our own negative 1.1
    reproduction and the root cause were not reproduced (residual risk);
  - the full 16-combination matrix, performance/memory outside hidden-idle and
    Steam ASI on `3aca70d` were not measured separately (owner waiver); Steam
    hidden-desktop/full matrix, Steam 2h+ soak and the original 101-mod
    profile were not completed;
  - the limited P3 waivers and owner decisions for internal Alpha 1.2 do not
    satisfy stable-release requirements;
  - no stable release or Nexus publication has been made; test1 and test2
    were superseded by the corrected `v1.2-alpha1-test3-3aca70d` (unique combo
    marker `PDAReadyComboMarker.pak`, PDAR-021, test candidate, not a final
    release); progress is 79/100 (79%), stage 3/7 (2/7 fully complete), B7 1/5
    (2 B7 packaging/prerelease points held pending owner confirmation of the
    corrected install); the owner's repeated 10–15 minute GOG test and verdict
    are awaited.
- Detailed reports, artifact SHA256 and gate statuses: `quality/ACCEPTANCE.md`,
  `quality/TEST_MATRIX.md`, `quality/WORK_PROGRESS.md`, `quality/WORK_ITEMS.md`,
  `quality/DEFECT_REGISTER.md`, `quality/results/`.

### Installation (Vortex)

1. Install a compatible loader: a **current UE4SS compatible with your game
   version** (UE4SS edition) or **Ultimate ASI Loader x64** (ASI edition).
2. Use a verified Vortex-compatible ZIP published only after acceptance gates
   and owner approval; internal test builds are not public releases.
3. Vortex → **Mods → Install from file** → select the ZIP → enable → **Deploy**.
4. The archive root contains only `Stalker2/`. Contents:
   - **UE4SS:** `Stalker2/Binaries/Win64/PDANativeCore.dll`,
     `Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/` (`enabled.txt`,
     `Scripts/main.lua`, `Scripts/PDABootstrap.dll`, `Scripts/ShadowConfig.txt`);
   - **ASI:** `Stalker2/Binaries/Win64/PDANativeCore.dll`,
     `PDAReadyASI.asi`, `PDAShadowConfig.txt`.
   Runtime ZIPs contain no sources, logs, intermediates or nested archives.

### Configuration and console commands

Configuration file:

- **UE4SS:** `Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/Scripts/ShadowConfig.txt`;
- **ASI:** `Stalker2/Binaries/Win64/PDAShadowConfig.txt`.

```ini
# PDA Shadow Open 1.2 Alpha 2. Test on a disposable save.
AutoShadow=1
ShadowSeconds=3
Diagnostics=0
```

`AutoShadow=0|1`, `ShadowSeconds=3|5`, `Diagnostics=0|1`; invalid/extra keys
disable automatic shadow mode (fail-closed).

Console commands (diagnostics, UE4SS edition): `PDAShadowTest` (3 s),
`PDAShadowTest5` (5 s), `PDAShadowAbort` (abort/restore). They bridge to native
exports; use only when a prewarmed candidate is ready and do not open PDA/UI
during a test. Responses are written to `PDAReady.log`; repeat after context
stabilises if `SHADOW_REFUSE not_ready`/`reflection_unavailable` appears.

### Log

The native core writes `Stalker2/Binaries/Win64/PDAReady.log`; the thin UE4SS
bridge registers commands in `UE4SS.log`. Do not publish raw user logs, saves
or memory addresses; use anonymised summaries and SHA256 in reports.

### Compatibility and safety

- Tested platforms: GOG 2.1.0 and Steam 2.1.5 within the scope recorded in
  `quality/TEST_MATRIX.md`; UE4SS edition needs a current/patched UE4SS, ASI
  edition needs Ultimate ASI Loader x64.
- The mod performs no network, process, registry or save-file modification; it
  writes a log and verified temporary game state with restore. Back up saves,
  configs, `mods.txt` and runtime before game tests (see `docs/TESTING.md`).
- Nexus publication and stable release require explicit owner approval.

### Links

- Quality ledger: `quality/ACCEPTANCE.md`, `quality/TEST_MATRIX.md`,
  `quality/WORK_PROGRESS.md`, `quality/WORK_ITEMS.md`,
  `quality/DEFECT_REGISTER.md`, `quality/results/`.
- Testing rules: `docs/TESTING.md`.
- Architecture/sources: `docs/ARCHITECTURE.md`, `source/native/README.md`,
  `source/README.md`.
- Version plan/baseline audit: `docs/NEXT_VERSION_PLAN.md`,
  `quality/results/2026-12-22-baseline-1.1-audit.md`.
