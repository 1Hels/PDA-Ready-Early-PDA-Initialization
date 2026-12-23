# Отчёт итерации 6 — чистый 2ч+ soak PDAR-001, диагностика жизненного цикла КПК и протокол очереди агентов

**Дата:** 2026-12-23
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветка:** `dev/1.2`
**Проверенный код:**
- soak и PDAR-001: `de3b6bac83959f87c6193813a20e1402746cd76c`;
- диагностика `PDA_DIAG_VIEW`/`PDA_DIAG_OPENVIEWS`: `5f875f3cbcdf7eb380d610fb667d8df7da76de60`;
- docs/AGENTS координации: `9e1d5cab8857ee7c1b2761b33b053ac6bb3eaea1`.
**Стадия:** 3/7 (единое нативное ядро + ASI/UE4SS), частично; 2/7 завершены.
**Взвешенный прогресс:** **74/100 (74%)** — было 68/100 (+6: B4 +3, B6 +3).
Инженерная оценка по `quality/WORK_PROGRESS.md`, не разрешение на релиз.
**Рекомендуемый уровень размышлений:** high
**ID задач:** `PDA-WI-004b`, `PDA-WI-005b`, `PDA-WI-007b`, `PDA-WI-008b`.

## 1. Координация агентов и очередь тестов (решение владельца 2026-12-23)

- В `AGENTS.md` (PDA Ready) и `docs/TESTING.md` добавлен раздел о
  меж-агентной очереди (`9e1d5ca`; CI
  [51299062174](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51299062174) — success).
- Общая папка `C:\Users\РусланПК\Documents\Stalker2-TestTurn\`: `README.md`,
  `TurnQueue.ps1`, `turn.lock`, `status.json`. Все мои игровые скрипты
  (9 шт.) автоматически берут эксклюзивный `turn.lock`, ждут с сообщением
  `[turn-queue] ждём другой агент: …`, проверяют отсутствие любых `Stalker2*`,
  ведут `status.json`/heartbeat и освобождают слот в `finally`.
- Протокол проверен двумя конкурирующими процессами; второй агент
  (Codex-DeepSeek) подтвердил использование того же протокола.
- Во время 2ч soak `other_stalker_seen=false` — чужих игровых процессов не
  было, метрики чистые. DeskDive в этой итерации не использовался.

## 2. Диагностика жизненного цикла КПК (код `5f875f3`)

- `source/native/pda_core.c`: при `Diagnostics=1` без хранения UObject-ссылок
  (только `index:serial`) отслеживаются живые объекты `W_PDABookView_C` и состав
  `UIManagerEx.OpenViews`:
  - `PDA_DIAG_VIEW event=NEW|OPEN|CLOSE|GONE id=<index>:<serial> t_s=<сек>`;
  - `PDA_DIAG_OPENVIEWS count=... cap=... ids=<index:serial|...> t_s=<сек>` при
    каждом изменении.
- При `Diagnostics=0` новых строк нет; логика теневого окна не изменялась.
- CI: push [51294565844](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51294565844) и
  dispatch [51294821482](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51294821482) — success
  (73 host, 56 Lua, native verify PASS с новыми маркерами).
- Артефакты: `PDA-Ready-1.2-Alpha1-UE4SS-stage.zip` 34 643 байта SHA256
  `cd4553640b65dd49784ce09f4951da91c6eedba47dabd7efc050a9ddc86e380a`;
  ASI ZIP 32 939 байт SHA256
  `b2719e35f7d8e70d6f5ff387ec52b34e03255ddb23d50df8db4b79e728ff61a9`;
  `PDANativeCore.dll` 65 024 байта SHA256
  `92e9a31241f66c2d8c9ca3f9a9d3b72fe04337769a305d40599ea35a3101b965`
  (идентичен в ASI/UE4SS). Локально: `Downloads/PDA-Ready-1.2-Alpha1-5f875f3/`.

## 3. Чистый 2ч+ soak GOG 2.1.0 (G-106a, код `de3b6ba`)

**Конфигурация:** GOG 2.1.0, UE4SS 3.0.1 Beta #0 (`c253d5…`), hidden-desktop,
CI-артефакт `de3b6ba` (UE4SS ZIP 32 625 байт SHA256 `8bf2227b…`), полный
локальный 13-модовый профиль (включая `NoTutorialTab`, `RIP`, `ZoneMessages`,
`ZoneRanking`, `ExpSystemRanks` + `PDALifecycleProbe`), `AutoShadow=1,
ShadowSeconds=3, Diagnostics=1`; только один слот очереди, без DeskDive.

**Результат — PASS (2ч+ soak):**
- `PDA_READY`, `PDA_PREWARM_OK` (1), 3 `PDA_REFLECT_FUNCTION`,
  `PDA_CONTEXT_STABLE`; `PDA_SHADOW_ACTIVE` (1), `SHADOW_RESTORED reason=closed`
  (1), `PDA_SHADOW_DONE` (1); `PDA_SHADOW_BEGIN_3000MS` (1),
  `SHADOW_MODE_BACKGROUND`; `conflict=0`, `timeout=0`, `prewarm_reject=0`;
  1 транзиентный `PDA_TICK_SLOT_REJECT count=0 last=255` пережит повтором.
- Длительность: **7200,5 с после `PDA_READY`** (всего 7228,8 с от запуска);
  процесс жив в конце; `PDA_DIAG` 1432 строки.
- `UE4SS.log` 132 079 байт (на момент evidence): 0 `Ref was not function`,
  0 `SNAPSHOT_ERROR`, 0 ошибок `main.lua`, 0 `lua_pcall`, 0 AOB,
  0 `ACCESS_VIOLATION`/`Fatal error`; 0 новых каталогов `Saved/Crashes`
  (в evidence перемещён только штатный `CrashReportClient.ini`, создаваемый
  при старте игры, — это не CrashContext/дамп); `other_stalker_seen=false`.
- CSV процесса: 1360 сэмплов (интервал ~5 с), elapsed 0–7227,1 с.
  Private memory после загрузки: 14 551 МБ (303 с) → 14 493 (601 с) →
  14 500 (1201 с) → 14 502 (2401 с) → 14 666 (3602 с) → 14 701 (4805 с) →
  14 833 (6002 с) → 14 906 (7200 с) МБ; пик 15 859 МБ; WS пик 17 504 МБ,
  финал 11 132 МБ; threads 189, handles 9105. Роста, характерного для утечки,
  нет; измерения — hidden idle, не frametime/производительность.
- Восстановление: `GOGSavesRestored/SaveCfgUnchanged/S2AeRestored/
  ModsTxtRestored/UeLogRestored/PdaLogRemoved/RuntimeClean=true`,
  `Leftovers=[]`, `CleanupErrors=[]`, `GameAlive=false`.

## 4. Диагностика открытий КПК за 30 минут (G-106b, код `5f875f3`)

**Конфигурация:** GOG 2.1.0 hidden-desktop, UE4SS 3.0.1 Beta #0, CI-артефакт
`5f875f3` (UE4SS ZIP `cd455364…`), полный локальный 13-модовый профиль,
`AutoShadow=0, ShadowSeconds=3, Diagnostics=1`, 1800 с после `PDA_READY`;
каждые 60 с — синтетическое нажатие `P` (открытие КПК), удержание 10 с,
повторное `P` (закрытие). Только один слот очереди.

**Результат:**
- `PDA_READY`, `PDA_AUTO_DISABLED`, `PDA_PREWARM_OK=0`, `PDA_SHADOW_ACTIVE=0`,
  `PDA_DIAG` 358 строк; 0 ошибок Lua/AOB; 0 новых каталогов `Saved/Crashes`
  (только штатный `CrashReportClient.ini` в evidence); `other_stalker_seen=false`;
  длительность 1800,4 с после ready (1829,7 с всего).
- `PDA_DIAG_OPENVIEWS`: 55 строк (начальный снимок + 54 изменения состава);
  начальный `count=0 cap=0`, затем HUD (`count=1 cap=2`), открытие КПК
  (`count=2 cap=4`, `HUD | PDA`), закрытие (`count=1 cap=4`); HUD-идентификатор
  оставался неизменным.
- Выполнено 26 циклов зондов (52 нажатия `P`, интервал 60 с, удержание 10 с).
  Первые 3 нажатия пришлись на раннюю догрузку сохранения/HUD до готовности
  КПК и не дали переходов; остальные 49 дали **25 `OPEN` и 24 `CLOSE`**
  (последнее открытие осталось до остановки, закрытие после него не попало в
  лог), **`NEW=1`, `GONE=0`**. Из-за сдвига фазы после ранних нажатий
  фактическое открытие происходило по второму нажатию цикла, но все 49
  переходов — штатные открытия/закрытия КПК.
- **Все 25 зафиксированных открытий использовали один и тот же экземпляр
  `W_PDABookView_C` (один `index:serial`), с t=132 с до t=1788 с (~27,6 мин).**
  Игра не пересоздавала КПК при повторных открытиях/закрытиях в течение
  ~28 минут в одном мире; объект оставался живым после `CLOSE` и
  переиспользовался.
- Восстановление: все флаги `true`, `Leftovers=[]`, `CleanupErrors=[]`,
  `GameAlive=false`; внешняя проверка: тестовых файлов/бэкапов нет,
  `UE4SS.log` 112 663 байта, `PDA-Shadow-1.1-RC1.log` 102 046 байт,
  сохранения 45 файлов / 149 053 983 байта и 3 / 6 677 байт,
  `mods.txt` без `PDALifecycleProbe`, `turn.lock` свободен, `status=idle`.
- **Ограничения теста:** (1) открытия выполнялись раз в минуту, а не после
  длительного простоя без открытия КПК; сценарий «долго не открывать, затем
  открыть после GC» этим прогоном не проверен; (2) первые зонды стартовали
  слишком рано, до готовности HUD/КПК; в следующем harness нужно ждать
  готовности HUD/ПК и подтверждать состояние по логу перед первым нажатием.
  Ранее наблюдавшиеся в логе 1.1 два разных объекта в одном PID, вероятно,
  связаны со сменой контекста/контроллера, а не с простым течением времени;
  для окончательного ответа нужен отдельный прогон с длинным интервалом без
  открытий.

## 5. Статус PDAR-001, PDAR-002 и ограничения

- **PDAR-001:** остаётся **OPEN/P1**. Впервые выполнен чистый 2ч+ позитивный
  soak GOG 2.1.0 на полном локальном профиле (`de3b6ba`) без ошибок,
  крашей и посторонних игровых процессов. Не закрыт: нет Steam 2.1.5,
  собственный негативный контроль 1.1 (540 с) внешний REPRO ESR-076 не
  воспроизвёл, исходный 101-модовый профиль не проверялся; 2ч soak выполнен
  на `de3b6ba`, тогда как `5f875f3` добавляет только Diagnostics-логи и
  проверен 30-минутным диагностическим прогоном (для финального SHA при
  необходимости нужен повторный длительный soak).
- **PDAR-002:** остаётся CLOSED; в 2ч soak один транзиентный
  `PDA_TICK_SLOT_REJECT` был пережит повтором, `PDA_PREWARM_REJECT` отсутствует.
- **Steam 2.1.5:** BLOCKED (hidden-desktop/UE4SS не доходит до Lua-модов;
  нужен видимый прогон/решение владельца).
- **Независимая security-ревизия:** `SKIPPED до новых распоряжений владельца`.
- **Релиз/Nexus/prerelease:** не публиковались.

## 6. Баллы и следующий шаг

- **Баллы:** 68/100 → **74/100 (+6)**: B4 +3 (WI-005b 5→8/18: 2ч+ позитивный
  soak PDAR-001 на GOG + диагностика жизненного цикла КПК `5f875f3`),
  B6 +3 (WI-008b 9→12/16: чистый 2ч+ soak с метриками и 30-минутный
  диагностический прогон на `5f875f3`); веса не менялись.
- **Следующая контрольная точка:** при наличии окна/очереди — длительный
  диагностический прогон с большим интервалом без открытий КПК (проверка
  гипотезы пересоздания после простоя/GC), затем Steam 2.1.5 по решению
  владельца, завершение матрицы ASI/UE4SS и повторный 2ч soak на финальном SHA.
