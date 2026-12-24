# Отчёт итерации 17 — GOG hidden soak `3aca70d` (UE4SS) с досрочной остановкой по решению владельца

**Дата:** 2026-12-24
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветка:** `dev/1.2`
**Проверенный dev-SHA:** `3aca70ddd99ad750b351f345b2ef7dad11cdd492`
(HEAD до этого отчёта — `f669c61`; runtime-код `3aca70d` не менялся)
**Стадия:** 3/7 (полностью завершены 2/7)
**Взвешенный прогресс:** **78/100 (78%) — без изменения**; веса не менялись
**Рекомендуемый уровень размышлений:** high

## 1. Постановка и решение владельца

- Владелец поручил запустить 2ч soak на `3aca70d`, но следить за логами и
  метриками: если за первые **30 минут** не будет тенденций медленных утечек
  или деградации — остановить прогон как успешный с комментарием.
- **Условия прогона:** GOG 2.1.0, UE4SS 3.0.1 Beta #0, hidden desktop,
  `turn.lock` (TurnQueue v2), внутренний artifact UE4SS `3aca70d` SHA256
  `dac89e2ecca4f87662ffb55d179da2bc72e39fb0345a8ac4acb75b3b27e1aefd`,
  полный локальный 13-модовый профиль + `PDALifecycleProbe`,
  `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`, планируемый лимит 7200 с;
  harness `pda_soak2_early.ps1` (копия `pda_soak2.ps1` с graceful
  stop-флагом `owner_early_stop.flag`). Workdir:
  `C:\Users\РусланПК\AppData\Local\Temp\opencode\pda_soak2_UE4SS_a1_s3_d1_20261224-123659`.

## 2. Наблюдение и остановка

- **Мониторинг:** первый вспомогательный монитор упал на разборе строки даты
  (ошибка harness, не продукт); второй монитор не нашёл живой
  `PDAReady.log`, потому что искал его в workdir/evidence, тогда как во время
  игры лог находится в `GOG\...\Win64\PDAReady.log`; монитор отработал до
  своего 75-минутного дедлайна и завершился `MONITOR_NO_READY` (ошибка
  монитора, не продукта).
- **Фактическая проверка:** в 13:51 (через ~74 мин после ready) снят
  согласованный снимок `metrics.csv` (843 сэмпла), живого `PDAReady.log`
  (936 строк на момент снимка), `UE4SS.log` (129 752 Б) и `S2AE.log`;
  признаков медленной утечки/деградации не обнаружено; в 13:52 создан
  `owner_early_stop.flag`.
- **Остановка:** harness штатно обнаружил флаг, вышел из цикла с
  `Phase=owner_early_stop`, остановил зарегистрированный процесс игры,
  восстановил сохранения/конфиги/логи/`mods.txt`, удалил runtime и освободил
  `turn.lock`. Фактическая длительность: **4530,9 с всего / 4496,1 с после
  `PDA_READY` (~74,9 мин)**; полные 7200 с не выдержаны — это
  **owner-approved early stop** (досрочная остановка одобрена владельцем при
  отсутствии тенденций утечки/деградации), а не формальные 7200 с.

## 3. Метрики и логи (по снимку 13:51)

- **Метрики (848 сэмплов в финальном summary; 843 в снимке):**
  - после загрузки (fromReady 2,6 с): WS 16 846,9 МБ, private 5 545,4 МБ;
    пик загрузки: WS 19 537,1 / private 15 782,7 МБ (60 с от ready);
  - 300 с: WS 18 717,0 / private 14 572,5; 900 с: 18 067,0 / 14 520,6;
    1800 с: 16 500,6 / 14 594,0; 2700 с: 15 961,1 / 14 977,5;
    3600 с: 14 580,9 / 14 829,6; 4466 с: 14 044,9 / 14 903,7; финал:
    WS **14 103,1** / private **14 955,5** МБ;
  - блочные средние private после загрузки: 10–15 мин 14 534 МБ,
    15–20 14 540, 20–25 14 566, 25–30 14 586, 30–35 14 578, 35–40 14 679,
    40–45 14 781, 45–50 14 862, 50–55 14 814, 55–60 14 831, 60–65 14 856,
    65–70 14 883, 70–75 14 901 — небольшой дрейф ~+300 МБ за ~65 мин без
    монотонного неограниченного роста, сопоставим с прежним 2ч baseline
    `2bf5cd2` (private после загрузки 14 470→14 901, пик 15 143 МБ);
  - threads: 183–204 на загрузке → стабильно **190–191**; handles: пик
    9209 на загрузке → 9175 на 10-й мин → **9075–9086** после 35-й мин
    (роста нет); WS устойчиво снижается (trimming), CPU продолжает расти
    ожидаемо (hidden-прогон, не производительностный замер).
- **`PDAReady.log`:** 942 строки, все `CRLF` (`BareLF=0`, `NUL=0`);
  `PDA_ADAPTER=UE4SS`; `PDA_DISCOVERY_OK`, 3 `PDA_REFLECT_FUNCTION`,
  `PDA_ASSET_REGISTRY_OK/PATH_OK/LOADED`, `PDA_CONTEXT_STABLE` (2),
  `AUTO_QUEUED`, `PDA_PREWARM_OK`, `SHADOW_BEGIN_3000MS`,
  `SHADOW_MODE_BACKGROUND`, `SHADOW_OPEN_MEMBER`, `PDA_SHADOW_ACTIVE`,
  `SHADOW_RESTORED reason=closed`, `PDA_SHADOW_DONE`; `PDA_DIAG` **895**,
  `PDA_DIAG_OPENVIEWS` 2, tail `state=0 scan=1 live=1 stable=452`; 0
  `PDA_DISCOVERY_REJECT`/`PDA_REJECT`/`LAYOUT_REJECT`/`PDA_TICK_SLOT_REJECT`/
  `PDA_PREWARM_REJECT`/timeout/conflict/исключений.
- **`UE4SS.log`:** 3 строки `[PDA] Native console command bridged`
  (`PDAShadowTest/Test5/Abort`), 0 `Ref was not function`,
  `SNAPSHOT_ERROR`, ошибок `main.lua`/`lua_pcall`, `Was unable to find AOB`,
  `ACCESS_VIOLATION`, `Fatal error`; `FMTX heartbeat` 156/169 cells live,
  `PDA closed`, `source game` до последнего тика 8880 (~74 мин).
- **Окружение/сохранения:** `GOGSavesRestored=true` (сохранения изменились
  при игре и восстановлены из pre-test backup), `SaveCfgUnchanged=true`,
  `S2AeRestored=true`, `ModsTxtRestored=true`, `UeLogRestored=true`,
  `PdaLogRemoved=true`, `RuntimeClean=true`, `Leftovers=[]`,
  `CleanupErrors=[]`, `GameAlive=false`, `other_stalker_seen=false`,
  `crash_dirs=0`; после остановки проверено: GOG runtime/`mods.txt`/
  backup-файлы отсутствуют, `Stalker2*` процессов 0, очередь `idle`.
- **Ограничения:** монитор не снял снимок точно на 30-й минуте из-за
  ошибки harness; проверка выполнена на 74-й минуте; 7200 с не выдержаны;
  hidden desktop не является замером производительности; это один
  UE4SS-профиль GOG, а не Steam/ASI/полная матрица.

## 4. Статусы и остаток

- **Главное:** признаков медленной утечки/деградации на `3aca70d` за
  4496,1 с после ready не выявлено; по решению владельца прогон остановлен
  как успешный (owner-approved early stop). Runtime-логи/сеть/сохранения
  восстановлены.
- **Что не заменено:** полные 7200 с на `3aca70d` формально не выдержаны
  (если для релиза нужен строгий 2ч-прогон — потребуется отдельный запуск
  или явное принятие owner early-stop); Steam 2.1.5 (UE4SS/ASI), полная
  16-комбинационная матрица и производительность вне hidden-idle — NOT RUN;
  `PDAR-001` — **OPEN/P1**; `PDAR-018/019/020` — ожидают принятия финального
  отчёта Muse Ember 1.1 владельцем.
- **Баллы:** без изменений — **78/100 (78%)**; веса прежние; стадия 3/7,
  полностью завершены 2/7; B7 1/5; публичный релиз/Nexus/prerelease не
  одобрялись и не выпускались. `2bf5cd2` и его артефакты не менялись.
- **Доказательства:** `quality/TEST_MATRIX.md` G-108c; workdir
  `pda_soak2_UE4SS_a1_s3_d1_20261224-123659` (summary.json, metrics.csv,
  evidence/PDAReady.log, evidence/UE4SS_new.log).
