# Отчёт итерации 19 — Steam 2.1.5 visible 15-мин PASS (G-202k), решения владельца и закрытие остатка

**Дата:** 2026-12-24
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветка:** `dev/1.2`
**Проверенный runtime-SHA:** `3aca70ddd99ad750b351f345b2ef7dad11cdd492` (CI push [51551636305](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51551636305) / dispatch [51551851855](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51551851855) success: 89 host, 71 Lua, native verify PASS; ASI ZIP `6ff0a343…`, UE4SS ZIP `dac89e2e…`, core `790a64ab…`)
**Основной docs-коммит:** `002242ea312842c2d198168d76b2dbcc1a4e7798`, CI [51582469295](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51582469295) success (offline-verify + native-build)
**Стадия:** 3/7 (полностью завершены 2/7)
**Взвешенный прогресс:** **79/100 (79%)** (+1 B6: `PDA-WI-008b` 15→16/16; веса не менялись)
**Рекомендуемый уровень размышлений:** high

## 1. Постановка

- Владелец ранее заявил: если оставшийся 15-минутный Steam-прогон пройдёт
  успешно («если всё ок»), считать оставшиеся пункты выполненными; также
  принял G-108c early stop (4496,1 с от ready) как выполнение 2ч-вопроса.
  Для Steam-проверки владелец сам нажал клавишу в видимом окне игры
  (G-202k). После успешного прогона условное решение владельца применено и
  зафиксировано; отдельного нового подтверждения по каждому пункту не
  запрашивалось.
- **Условия G-202k:** Steam 2.1.5, видимый запуск через `-applaunch 1643320`
  с `-UserDir=<fresh>` (копия `Saved` владельца, backup/restore), приватный
  DeskDive (без перехвата ввода; автоклав/AutoFocus отключены), TurnQueue v2,
  artifact UE4SS `3aca70d` (SHA256
  `dac89e2ecca4f87662ffb55d179da2bc72e39fb0345a8ac4acb75b3b27e1aefd`),
  текущий Steam-профиль владельца (~100 Vortex-источников / 13 UE4SS-модов
  включая `NoTutorialTab`, `RIP`, `ZoneMessages`, `ZoneRanking`, `DLFR`,
  `FactionMatrix`, `FJStart`, `FraktionsBeitrittNative`,
  `iDekMoreQuickSlots`, `InventoryTabs`, `ExpSystemRanks 2.6.1`,
  `ESRZoneRankingBridge`), `AutoShadow=1, ShadowSeconds=3, Diagnostics=1`,
  max 15 минут; после цикла harness продолжал наблюдение до 15 минут.

## 2. G-202k — PASS (GAME-PASS для сценария)

- Workdir: `pda_steam_visible2_UE4SS_a1_s3_d1_20261224-144844`.
- **Итог:** `Phase=success`, elapsed **904,0 с** (15 мин 04 с);
  `CYCLE_DONE_15M_CONTINUE elapsed=203,3s keys=0` — владелец нажал клавишу
  сам, harness ввод не отправлял (`keys=0`); полный теневой цикл завершён,
  затем игра стабильно работала до конца 15-минутного слота.
- **Флаги:** `PDA_READY`, `PDA_PREWARM_OK`, `PDA_SHADOW_ACTIVE`,
  `PDA_SHADOW_DONE`, `SHADOW_RESTORED reason=closed`,
  `PDA_REFLECT_FUNCTION`, `PDA_CONTEXT_STABLE`, `PDA_SHADOW_DEFER`.
- **`PDAReady.log`:** 18 281 Б, **241 строка**, все `CRLF` (`BareLF=0`,
  `NUL=0`); `PDA_REFLECTION_NAMES_OK=1`, 3 `PDA_REFLECT_FUNCTION`, 3
  `PDA_CONTEXT_STABLE`, `AUTO_QUEUED=1`, `PDA_PREWARM_OK=1`,
  `SHADOW_BEGIN_3000MS=1`, `SHADOW_MODE_FOREGROUND=1`,
  `PDA_SHADOW_ACTIVE=1`, `SHADOW_RESTORED reason=closed=1`,
  `PDA_SHADOW_DONE=1`, `PDA_DIAG state=` 174, 2 записи
  `PDA_DIAG_OPENVIEWS` (`count=1 cap=2`);
  15 транзиентных `PDA_TICK_SLOT_REJECT` пережиты (0 `PDA_PREWARM_REJECT`,
  0 `PDA_SHADOW_TIMEOUT`, 0 conflict, 0 исключений).
- **`UE4SS.log`:** 119 614 Б; 3 строки `[PDA] Native console command bridged`
  (`PDAShadowTest/Test5/Abort`), 0 `Ref was not function`, `SNAPSHOT_ERROR`,
  ошибок `main.lua`/`lua_pcall`, `Was unable to find AOB`, `ACCESS_VIOLATION`,
  `Fatal error`; `FJSTART player found=1`, `page 'My Faction' built=1`;
  `FMTX` heartbeat стабильно `156 of 169 cells live, PDA closed, source game`
  до конца слота.
- **Окружение:** `SavedOriginalUnchanged=true`, `RuntimeClean=true`,
  `Leftovers=[]`, `CleanupErrors=[]`, `Errors=[]`, `EnvRestored=true`;
  после прогона Steam runtime/`mods.txt`/логи чистые, `Stalker2*` 0,
  очередь `idle`. GOG-установка не затрагивалась.
- **Предыдущие попытки:** G-202i (`…140056`, P отправлен harness слишком
  рано до splash) и G-202j (`…141902`, P после splash, игра показала
  загрузку/совет №77, но вернулась на титульный экран без мира/HUD) сохранены
  как неудачные harness-попытки, не зачтены; окружение после них
  восстановлено. В G-202k ключ нажал владелец вручную — мир/цикл загрузились.

## 3. Решения владельца 2026-12-24 и статусы

- **G-108c (GOG hidden soak `3aca70d`, 4496,1 с от ready, owner early stop):**
  владелец считает 7200-секундный вопрос выполненным; зафиксировано как
  owner-approved early stop (не 7200 с фактически).
- **G-202k (Steam 2.1.5 visible 15 мин, `3aca70d`):** владелец: «если всё ок
  считаем выполненным» — прогон успешен, поэтому оставшиеся пункты
  считаются выполненными:
  - **PDAR-018 / PDAR-019 / PDAR-020 — CLOSED (2026-12-24):** отчёт Muse
    Ember 1.1 по дельте `173ef9f..3aca70d` (`PASS WITH CONDITIONS`) принят
    владельцем; исправления в объёме дельты + CI + host-load + GOG G-108a/b
    + Steam visible G-202k PASS; остаточные усиления (CSPRNG/MSVC, per-TU
    `pda_policy.c`, junction/symlink, конкурентный стресс-тест лога)
    задокументированы как принятые ограничения/решение владельца.
  - **PDAR-001 — CLOSED по решению/waiver владельца (2026-12-24):**
    положительный контроль `3aca70d` выполнен в Steam 2.1.5 на 100-модовом
    профиле с ключевыми модами инцидента (`NoTutorialTab`, `RIP`,
    `ZoneMessages`, `ZoneRanking`, `DLFR`, `FactionMatrix`, `FJStart`,
    `FraktionsBeitrittNative`, `iDekMoreQuickSlots`, `InventoryTabs` и др.):
    полный теневой цикл `PDA_SHADOW_DONE`, 0 ошибок Lua/AOB/reflection/
    ACCESS, 15 минут стабильно. **Ограничение/остаточный риск:** исходный
    GOG 2.1.0 101-модовый профиль ESR-076 и собственный негативный REPRO 1.1
    /root cause не воспроизводились; владелец принял это как достаточное
    основание для закрытия. Issue #1 закрыт 2026-12-24
    ([comment](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/1#issuecomment-8032512425)).
  - **Полная 16-комбинационная матрица и производительность/память вне
    hidden-idle:** отдельно не измерялись; по решению владельца заменены
    успешным 15-минутным видимым Steam-прогоном (owner waiver). Формально
    как «измеренные» не заявляются.
  - **Steam ASI на `3aca70d`:** отдельно не перезапускался; опора — GOG ASI
    G-108b PASS на `3aca70d` и прежний Steam ASI visible G-202h PASS на
    `2bf5cd2`; принято владельцем в рамках решения по 15-минутному прогону.
- **Баллы:** `+1 B6` (`PDA-WI-008b` 15→16/16 DONE, B6 19→20/20); итог
  **79/100 (79%)**; веса не менялись; стадия 3/7, полностью завершены 2/7.
- **Что остаётся:** B7 1/5 — релизная упаковка RU/EN, prerelease/публичные
  URL, финальные ворота и **явное одобрение владельца**; публичный релиз/
  Nexus/prerelease не выпускались. Ревизия и закрытие P3/PDAR-001 не являются
  разрешением на публикацию.

## 4. Следующий шаг

1. При отдельном явном одобрении владельца — подготовить новый релизный
   кандидат `3aca70d` (Vortex ZIP ASI/UE4SS + Source ZIP, RU/EN changelog,
   проверка публичных URL) и провести релизные ворота B7; без одобрения не
   публиковать.
2. Сохранить историю G-202i/j как неудачные harness-попытки и G-202k как
   успешный; не публиковать сырые логи/адреса/сохранения.
