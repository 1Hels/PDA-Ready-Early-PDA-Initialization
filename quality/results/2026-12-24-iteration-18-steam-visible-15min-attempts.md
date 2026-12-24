# Отчёт итерации 18 — Steam 2.1.5 visible 15-мин попытки на `3aca70d` (не достигнут мир/HUD)

**Дата:** 2026-12-24
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветка:** `dev/1.2`
**Проверенный dev-SHA:** `3aca70ddd99ad750b351f345b2ef7dad11cdd492`
(HEAD до этого отчёта — `e598173`; runtime-код не менялся)
**Стадия:** 3/7 (полностью завершены 2/7)
**Взвешенный прогресс:** **78/100 (78%) — без изменения**; веса не менялись
**Рекомендуемый уровень размышлений:** high

## 1. Постановка

- Владелец: 7200 с на `3aca70d` считать выполненным (owner-approved early stop
  G-108c), а по оставшемуся списку — если нужен прогон, запустить на 15 минут;
  «если всё ок считаем выполненным».
- Для Steam 2.1.5 выполнен видимый 15-минутный smoke на `3aca70d` (UE4SS) на
  текущем Steam-профиле владельца (~100 Vortex-источников, 13 UE4SS-модов
  включая `NoTutorialTab`, `RIP`, `ZoneMessages`, `ZoneRanking`, `DLFR`,
  `FactionMatrix`, `FJStart`, `FraktionsBeitrittNative`, `iDekMoreQuickSlots`,
  `InventoryTabs`, `ExpSystemRanks 2.6.1`, `ESRZoneRankingBridge`), artifact
  UE4SS ZIP `dac89e2e…`, `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`,
  max 15 минут, TurnQueue v2, приватный DeskDive. Steam runtime staged/restored.

## 2. Попытка 1 (G-202i) — ошибка тайминга harness

- Workdir `pda_steam_visible2_UE4SS_a1_s3_d1_20261224-140056`; Phase `timeout`,
  913,7 с. Ядро загрузилось (`PDA_READY`, `PDA_ADAPTER=UE4SS`, 3
  `PDA_REFLECT_FUNCTION`, 3 строки моста, `PDA_CONTEXT_STABLE`,
  `PDA_PREWARM_OK`, `PDA_SHADOW_DEFER hud_not_ready count=0 cap=0`, затем
  `PDA_SHADOW_TIMEOUT`; 0 Lua/AOB/reflection/ACCESS_VIOLATION ошибок).
  Harness отправил `P` слишком рано (через ~12 с после старта игры, ещё до
  появления splash/главного меню), поэтому игра осталась на экране
  «Для продолжения нажмите любую кнопку»; мир/HUD не загрузились.
  Окружение восстановлено (`SavedOriginalUnchanged=true`, `RuntimeClean=true`,
  `Leftovers=[]`, `CleanupErrors=[]`, `Errors=[]`, `EnvRestored=true`).

## 3. Попытка 2 (G-202j) — ключ отправлен после появления splash, но мир не загрузился

- Workdir `pda_steam_visible2_UE4SS_a1_s3_d1_20261224-141902`; Phase `timeout`,
  903,9 с. Авто-ключ отключён (`AutoKeyDelaySec=9999`); отдельный helper
  дождался игрового окна/S2AE и в 14:19:39 отправил `key p` через приватный
  DeskDive (`CONTROL_CMD key [p] focus=True #1`).
- Игра отреагировала: после `P` появился экран загрузки с советом «СОВЕТ №77»
  (14:20:05), `FJSTART` зафиксировал `player found`/`XStartQuestBySID` и
  добавил PDA-вкладки (14:23:04), однако к 14:22:53 и до конца 15-минутного
  слота на экране снова был титульный экран «Для продолжения нажмите любую
  кнопку»; `FMTX` heartbeat оставался `0 of 169 cells live, PDA closed,
  source none`, `PDA_DIAG` не получил `live=1` в игровом мире.
- Наш мод отработал fail-closed: `PDA_READY`, 3 `PDA_REFLECT_FUNCTION`,
  `PDA_CONTEXT_STABLE`, `PDA_PREWARM_OK`, затем
  `PDA_SHADOW_DEFER hud_not_ready count=0 cap=0 first_id=0xFFFFFFFF fg=1` →
  `PDA_SHADOW_TIMEOUT`; полный теневой цикл не выполнялся; 0 ошибок
  Lua/AOB/reflection/SNAPSHOT/ACCESS_VIOLATION (`UE4SS.log` 116 593 Б,
  3 строки моста; `PDAReady.log` 18 043 Б).
- Окружение восстановлено (`SavedOriginalUnchanged=true`, `RuntimeClean=true`,
  `Leftovers=[]`, `CleanupErrors=[]`, `Errors=[]`, `EnvRestored=true`),
  Steam runtime/`mods.txt`/логи чистые, `Stalker2*` процессов 0, очередь
  `idle`.

## 4. Вывод и ограничения

- **Steam 15-минутный прогон НЕ завершился полным теневым циклом:** игра не
  вышла в мир/HUD на текущем Steam-профиле (~100 Vortex-источников), несмотря
  на успешную загрузку ядра, Lua-моста и `PDA_PREWARM_OK`. По логам нашего
  мода ошибок нет; причина остановки на титульном экране/загрузке не
  локализована (вероятно, профиль/сохранение/загрузка 100-модовой сборки;
  отдельный контроль без нашего мода не выполнялся).
- **Следствие:** условие владельца «если всё ок» для полного Steam-цикла не
  выполнено; `Steam 2.1.5 на 3aca70d` (полный цикл, UE4SS/ASI), полная
  16-комбинационная матрица, производительность и `PDAR-001` **не закрыты**.
  `PDAR-001` остаётся **OPEN/P1** (также нет исходного GOG 101-профиля).
  `PDAR-018/019/020` ждут принятия финального отчёта Muse Ember 1.1
  владельцем.
- **Что подтверждено:** `3aca70d` в Steam 2.1.5 с текущим 100-модовым
  профилем 15 минут стабильно живёт без падений и без ошибок нашего мода:
  ядро обнаружило Steam-паттерны, Lua-мост зарегистрировал 3 команды,
  контекст/reflection/prewarm отработали, при отсутствии HUD ядро
  корректно отказалось от записи (`hud_not_ready`→`timeout`). Это
  ограниченный smoke, не полный Steam PASS.
- **Баллы:** без изменений — **78/100 (78%)**; веса прежние; стадия 3/7,
  завершены 2/7; B7 1/5; публичный релиз/Nexus/prerelease не выпускались.
- **Решение требуется от владельца:** либо принять ограниченный
  fail-closed smoke как достаточный (оформить waiver с ограничениями), либо
  диагностировать загрузку текущего Steam-профиля/сохранения (например,
  проверить запуск без нашего мода/с чистым профилем) перед повтором
  15-минутного Steam-цикла.

**Доказательства:** `quality/TEST_MATRIX.md` G-202i/G-202j; workdirs
`pda_steam_visible2_UE4SS_a1_s3_d1_20261224-140056` и
`pda_steam_visible2_UE4SS_a1_s3_d1_20261224-141902`; в логах нет сырых
адресов/секретов.
