# Отчёт итерации 12 — документация RU/EN и длительный пост-простойный контроль G-106p

**Дата:** 2026-12-24
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветка:** `dev/1.2`
**Проверенный runtime SHA:** `2bf5cd2b0abbbd0d8ce8e51f9be71eb4ded95d1d`
**Стадия:** 3/7 (полностью завершены 2/7)
**Взвешенный прогресс:** **78/100 (78%) — без изменения**; веса не менялись.
**Рекомендуемый уровень размышлений:** high
**ID задач:** `PDA-WI-009` (документация RU/EN), `PDA-WI-008b`
(дополнительное доказательство G-106p; без баллов).

## 1. G-106p — длительный пост-простойный контроль (900,4 с)

- **Сценарий:** GOG 2.1.0 hidden-desktop, UE4SS 3.0.1 Beta #0, `2bf5cd2`,
  полный локальный 13-модовый профиль + `PDALifecycleProbe`,
  `AutoShadow=0, ShadowSeconds=3, Diagnostics=1`; 2 цикла открыть/закрыть до
  простоя, **900,4 с простоя без ввода**, 2 цикла после. Workdir:
  `C:\Users\РусланПК\AppData\Local\Temp\opencode\pda_diagidle_UE4SS_a0_s3_d1_20261224-100505`.
- **Автоматический wake:** скрипт повторял `P,P,Esc,Esc` каждые 15 с до
  готовности UI (8 wake-раундов), мир загружен; `UI_READY` от ready 126,2 с.
  Предшествующие попытки harness `…095129`, `…095537`, `…100003` остановлены
  до начала зондов из-за неверного wake/порога UI, в зачёт не пошли; окружение
  восстановлено после каждой.
- **Результат:** `Phase=completed`, 1145,1 с всего (от ready 1120,0 с),
  `pre_cycles_completed=2`, `post_cycles_completed=2`,
  `probes_opened/closed=4/4`, `PDA_DIAG_VIEW OPEN/CLOSE=5/5`, `NEW=1`,
  `GONE=0` — один экземпляр `406818:143213`. После 900,4 с простоя он открыт
  сразу (`OPEN` t_s=1090), закрыт (`CLOSE` t_s=1098), затем повторно
  `OPEN` t_s=1111 / `CLOSE` t_s=1120; `post_context_stable=true`, последний
  `PDA_DIAG state=0 scan=1 live=1 stable=239`.
- **Логи/ошибки/окружение:** `PDA_DIAG` 223, 215 CSV-сэмплов; 0 ошибок
  Lua/AOB/`ACCESS_VIOLATION`/CrashContext, `other_stalker_seen=false`;
  `GOGSavesRestored/SaveCfgUnchanged/S2AeRestored/ModsTxtRestored/
  UeLogRestored/PdaLogRemoved/RuntimeClean=true`, `Leftovers=[]`,
  `CleanupErrors=[]`, `GameAlive=false`. Закрыт остаток G-106c по
  пост-простойному закрытию/контексту.
- **Баллы:** не начислялись (дополнительное доказательство; B6 остаётся 19/20,
  открыт только исходный 101-модовый профиль ESR-076).

## 2. Документация RU/EN

- Обновлены `README.md` (актуальный статус внутреннего кандидата 1.2 Alpha 1,
  обе редакции ASI/UE4SS, требования, установка, конфиги, `PDAReady.log`,
  ограничения, D04-решение), `CHANGELOG.md` (статус внутреннего кандидата) и
  `docs/TESTING.md` (двухредакционная установка, TurnQueue v2, лог
  `PDAReady.log`, новые проверки). Убраны устаревшие утверждения о том, что
  Steam-матрица/циклы не проверялись и о старом префиксе лога 1.1.
- **CI:** docs-коммит `554a934a0c88b669fedf494b3c4ed123644cf37b`, push run
  [51529831323](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51529831323) —
  success.
- **Баллы:** B7 остаётся 1/5; документация обновлена, но релизная упаковка,
  prerelease/публичные URL и явное одобрение владельца не выполнены.

## 3. Итог и оставшиеся блокеры

- **Взвешенный прогресс: 78/100 (78%)** без изменения; стадия 3/7, полностью
  завершены 2/7.
- **Остаются:**
  - `PDAR-001` — **OPEN/P1**: исходный 101-модовый профиль ESR-076,
    собственный REPRO негативного контроля 1.1 и подтверждение root cause;
  - B7 (1/5): релизная упаковка RU/EN, prerelease/публичные URL, финальные
    ворота и явное одобрение владельца;
  - Steam hidden/101-профиль/полная матрица/Steam soak — NOT RUN/BLOCKED;
  - публичный релиз/Nexus/prerelease не одобрялись и не публиковались.
- **Доказательства:** `quality/TEST_MATRIX.md` G-106p, `quality/DEFECT_REGISTER.md`
  наблюдение G-106p, `quality/ACCEPTANCE.md`, `quality/WORK_PROGRESS.md`,
  `quality/WORK_ITEMS.md`, CI run 51529831323.
