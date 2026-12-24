# Итерация 25 (продолжение) — D04 Alpha 3 review/addendum, PDAR-031/032/033, исправления и CI

**Дата:** 2026-12-25
**Стадия:** 3/7 (завершены 2/7)
**Взвешенный прогресс:** **81/100 (81%) — без изменения баллов**; веса не
менялись; B7 3/5.
**Рекомендуемый уровень размышлений:** высокий.

## 1. Независимая D04-дельта-ревизия Alpha 3

- **Runtime SHA:** `643ab12b4a162cb4b02a0197a86400f172246dbe` (`1.2 Alpha 3`).
- **Ревизор:** Qwen4 Max (`opencode-go/qwen4-max`), отдельный чистый
  сеанс-субагент; read-only. Раскрытое ограничение: та же модель выполняла
  предыдущую D04-ревизию Alpha 2 (проверка исправлений собственных прежних
  находок), независимость от разработчика соблюдена.
- **Отчёт:** `quality/results/2026-12-25-D04-ai-security-review-alpha3-643ab12.md`
  — **PASS WITH CONDITIONS**; новых P0/P1/P2 нет; **PDAR-027/028/029
  подтверждены** (построчный анализ + production `parse_pe`/SSP/маркеры/
  ZIP 34/34 + API digest артефактов).
- **Новые P3 (N-01/N-02):** зарегистрированы до исправлений как
  **PDAR-031** (N-01: production-верификатор не принимал combo-маркер в
  CI-стадиях) и **PDAR-032** (N-02: трассируемость плана PDAR-027 — host-тест
  не добавлен, не отражено явно). Коммит регистрации `8a2a08b`.

## 2. Исправления N-01/N-02 и addendum

- **Коммит `64b5c01a95949dd7d198d8420f03cd69aba85a82`:**
  - `tools/verify_native_build.py` принимает опциональный пустой
    `Stalker2/Binaries/Win64/PDAReadyComboMarker.pak` (0 Б; только этот путь;
    непустой/чужой `.pak` → FAIL), отсутствие маркера — PASS как раньше;
  - `.github/workflows/ci.yml` package job: добавление маркера перенесено
    **до** `verify_native_build.py` (Build → Add marker → Verify → Upload),
    поэтому dispatch проверяет стадии с маркером; push native-build job
    сохранён (verify без маркера PASS);
  - `quality/DEFECT_REGISTER.md`: PDAR-027 дополнен явным блоком «Уточнение
    N-02 (PDAR-032)»; регистрация/статусы обновлены.
- **Локальные проверки verifier:** с пустым маркером PASS (включая
  `combo marker is empty`), без маркера PASS, с непустым маркером FAIL (exit 1).
- **CI:** push `51684649073` на `64b5c01` — success (108 host, 71 Lua, native
  verify PASS); dispatch `51684704207` — success (в логе package-job:
  `stage-asi combo marker is empty`, `stage-ue4ss combo marker is empty`,
  `NATIVE BUILD VERIFY: PASS`; артефакты `17807204087` ASI 34 080 Б,
  `17807697868` UE4SS 36 297 Б). Runtime-SHA остаётся `643ab12` (рельс
  исходников/тестов/загрузчиков не менялся; сборка `/Brepro`).
- **Addendum ревизора:** `quality/results/2026-12-25-D04-ai-security-review-alpha3-643ab12-addendum.md`
  — **PASS WITH CONDITIONS**; **N-01 FIXED, N-02 FIXED**; новых P0/P1/P2 нет;
  одна процессная P3 **N-03** (статусы PDAR-031/032 были только в
  незакоммиченных изменениях) → зарегистрирована **PDAR-033**; исправлена
  коммитом/пушем `82a2027` (worktree чист, remote HEAD содержит статусы и
  addendum). **PDAR-033 — FIXED-SOURCE (docs), не CLOSED** до подтверждения
  ревизором/владельцем.
- **Статусы:** PDAR-027/028/029 — FIXED-SOURCE+HOST-PASS/CI + подтверждение
  D04, **не CLOSED** до игровых сценариев (027 — respawn/контроллер) и
  принятия владельцем; PDAR-031/032 — FIXED-SOURCE/CI/docs, не CLOSED;
  PDAR-033 — FIXED-SOURCE docs, не CLOSED. Runtime `643ab12` не публиковался;
  последний публичный тест-кандидат — Alpha 2 test1 `cc53fc7`.
- **Баллы:** без изменений — **81/100 (81%)**, B7 3/5, стадия 3/7 (2/7).

## 3. Остающиеся блокеры

- **PDAR-030** (OPEN/P2): видимый A/B 1.1 vs Alpha 2 заблокирован внешним
  DeskDive-конфликтом/paused-сессией (G-204v INVALID/BLOCKED, не продукт);
  hidden A/B G-204a/a2 не показал преимущества 1.1 по prewarm (25,1–27,0 с
  против ~22–24 с у Alpha 2).
- **Alpha 3 game-сценарии:** базовый hidden smoke Alpha 3 (UE4SS) запущен
  через TurnQueue (результат будет добавлен отдельно); целевые сценарии
  (respawn/смена контроллера, D0+смена мира, `PDA_SHADOW_SKIP real_open`
  prewindow, Steam/ASI), soak/производительность/память на `643ab12` —
  NOT RUN.
- **Условия stable:** принятие отчётов D04 (Alpha 3 + addendum) владельцем;
  PDAR-024/025; PDAR-022/023/026 не CLOSED; внешние ворота; явное одобрение
  владельца. Публичный stable/Nexus не одобрены.
