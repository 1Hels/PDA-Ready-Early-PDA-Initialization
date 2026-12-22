# Отчёт итерации 3 — нативная предзагрузка класса PDA и теневой цикл AutoShadow=1

**Дата:** 2026-12-22
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветка:** `dev/1.2`
**Проверенный код:** `e650438866dc0ca29ed5326e907aafdf578df67a`
**Стадия:** 3/7 (единое нативное ядро + ASI/UE4SS), частично; 2/7 завершены.
**Взвешенный прогресс после итерации:** **55% (55/100)** — было 44/100 (+11:
B3 +6, B6 +5). Инженерная оценка по `quality/WORK_PROGRESS.md`, не разрешение
на релиз.
**Рекомендуемый уровень размышлений:** high
**ID задач:** `PDA-WI-004b` (B3, частично 6/12), `PDA-WI-008b` (B6, частично
5/16); подтверждение уже начисленных `PDA-WI-007a` (47 host-проверок).

## Цель и ожидаемое поведение

Довести единое нативное ядро `PDANativeCore.dll` 1.2 Alpha 1 до рабочего
теневого сценария `AutoShadow=1` в реальной игре GOG 2.1.0: перед вызовом
`fn(manager,10)` загрузить класс `W_PDABookView_C` (аналог `LoadAsset`
generated_class из 1.1) без Lua/UE4SS API, получить валидный
`W_PDABookView_C`, вставить теневой вид в `UIManagerEx.OpenViews` на 3/5 с и
восстановить исходное состояние без конфликтов, утечек и изменения окружения.

## Что изменено (код `e650438`)

- `source/native/pda_core.c`:
  - PE-паттерн конструктора `FName::FName(const wchar_t*)`; первые 16 байт
    пролога замаскированы (UE4SS ставит hook-переход), фиксированный хвост
    уникален в GOG 2.1.0 (`0x1FDBD2E`) и Steam 2.1.5 (`0x204C670`).
  - При старте создаются FName-идентификаторы имён классов/функций
    (`AssetRegistryHelpers`, `AssetRegistryImpl`, `AssetRegistry`,
    `GetAssetRegistry`, `GetAsset`, `GetAssetByObjectPath`) и пути класса
    `/Game/GameLite/FPS_Game/UIRemaster/PDA/W_PDABookView.W_PDABookView_C`;
    каждый проверяется round-trip через `FName::ToString`.
  - В проходе GUObjectArray находятся UFunction-объекты (класс `Function`),
    проверяются владелец/его CDO по identity без template-flags, уникальность
    каждого владельца и допустимость дубликатов; конфликт — fail-closed.
  - Валидируются native/static flags, `ParmsSize`, `ReturnValueOffset`,
    список свойств и имена параметров (`InAssetData`, `ObjectPath`,
    `bIncludeOnlyOnDiskAssets`, `ReturnValue`).
  - На game-thread через проверенный `ProcessEvent` выполняются
    `UAssetRegistryHelpers::GetAssetRegistry()` →
    `IAssetRegistry::GetAssetByObjectPath(FName, false)` (на CDO
    `UAssetRegistryImpl`) → `UAssetRegistryHelpers::GetAsset(FAssetData)`.
    Полученный объект проверяется по GUObjectArray и имени
    `W_PDABookView_C`; только затем вызывается `fn(manager,10)`.
  - При нулевом результате `fn` — до 20 повторов с шагом 100 мс (ожидание
    видимости класса), затем `PDA_PREWARM_REJECT call_failed`.
  - Пустой `TArray` `OpenViews` (`count=0, capacity=0`) считается валидным
    состоянием «HUD ещё не готов» (`hud_not_ready`), а не повреждённым
    массивом; ожидание HUD ограничено 120 с с повтором каждые 250 мс.
  - Диагностические `PDA_SHADOW_DEFER` пишутся только при изменении
    plan/count/capacity/first_id/foreground.
- `source/native/tests/test_policy.c`: добавлен host-тест для пустого
  `OpenViews` (47 проверок).
- `source/native/README.md`: описана архитектура нативной предзагрузки,
  FName-паттерн, контракт пустого `OpenViews` и статус.
- `tools/verify_native_build.py`: добавлены проверки маркеров
  `PDA_REFLECTION_NAMES_OK`, `PDA_REFLECT_FUNCTION`,
  `PDA_ASSET_REGISTRY_OK`, `PDA_ASSET_LOADED` (проверяется в CI отчётного
  коммита и локально).

## Найденные причины и исправления по ходу итерации

1. **Первый запуск: `PDA_DISCOVERY_REJECT fname_ctor`.**
   - Наблюдение: в памяти процесса пролог `FName::FName` заменён UE4SS на
     `FF 25 ...` (переход на trampoline), первые 14 байт не совпадают с
     файлом; байты с offset 14 совпадают.
   - Исправление: маскирование первых 16 байт пролога; фиксированный хвост
     сохраняет уникальность; корректность адреса подтверждается round-trip
     `FName -> FName::ToString` для всех целевых имён и пути.
2. **`PDA_REFLECTION_PENDING` при поиске UFunction.**
   - Причина: CDO классов (`AssetRegistryHelpers`, `AssetRegistry`,
     `UAssetRegistryImpl` с flags `0x31` = template/CDO) отклонялись
     `valid_binding`/`capture_binding` из-за флагов `0x30`.
   - Исправление: отдельная проверка `object_identity_ok` (GUObjectArray
     item/serial/index/class без запрета template-flags) для CDO, registry CDO
     и загружаемых классов; функции по-прежнему проверяются `valid_binding`.
3. **`PDA_PREWARM_REJECT call_failed` (`CALL_RETURN 0x0`).**
   - Причина: к моменту вызова `fn(manager,10)` класс `W_PDABookView_C` не был
     загружен.
   - Исправление: нативная цепочка reflection+ProcessEvent выше. Путь
     `/Game/GameLite/FPS_Game/UIRemaster/PDA/W_PDABookView.W_PDABookView_C`
     соответствует успешному `LoadAsset(generated_class)` из 1.1; загрузка
     подтверждена событиями `PDA_ASSET_REGISTRY_OK`, `PDA_ASSET_PATH_OK`,
     `PDA_ASSET_LOADED`.
4. **После успешного prewarm: `PDA_SHADOW_DEFER invalid_open_array`.**
   - Причина: пустой `TArray` (`count=0, cap=0, data=0`) помечался
     `data_ok=0`, политика возвращала `invalid_open_array`.
   - Исправление: пустой массив — валидный `hud_not_ready`; ожидание HUD до
     120 с. В GOG-прогоне с имитацией ввода HUD регистрируется, после чего
     shadow-plan проходит (`count=1, cap=2, first_id=0x11`).
5. **Наблюдение hidden-desktop без ввода:** `OpenViews` остаётся пустым
   (`hud_not_ready`) до таймаута; ядро не вызывает игровые функции и не пишет
   память (fail-closed). В тестовом harness для скрытого рабочего стола
   подаётся ввод (`P,P,Esc,Esc` через `PostMessage`, как в прежних soak-тестах)
   до старта теневого окна; после появления HUD ввод прекращается.
6. **Негативный контроль ввода во время окна (первая попытка 5 с):** при
   продолжении синтетических нажатий во время теневого окна открылся реальный
   КПК; ядро зафиксировало `SHADOW_CONFLICT_DURING_WINDOW_EXIT_GAME` и
   `PDA_CONFLICT_DISABLED`, дальнейших записей не выполняло, процесс игры
   остался жив, окружение восстановлено. Это подтверждает fail-closed guard;
   чистый 5-секундный прогон выполнен отдельно после остановки ввода до окна.

## CI и артефакты (точный SHA `e650438`)

- Push CI [run 51158200283](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51158200283) — **success**
  (`offline-verify`: baseline/package/Lua 45/45; `native-build`: host 47/47,
  clang/lld сборка, `verify_native_build.py` PASS).
- Workflow dispatch [run 51158223745](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51158223745) — **success**
  (`package` job, артефакты = содержимое стадий с корнем `Stalker2/`):
  - `PDA-Ready-1.2-Alpha1-UE4SS-stage.zip` — 29 745 байт, SHA256
    `e02e72337730ec42ecae4706ef13be4d9f05a90f5859b64bd14110ad6ea7dbb7`
    (artifact id 17587848547), 5 файлов.
  - `PDA-Ready-1.2-Alpha1-ASI-stage.zip` — 28 663 байт, SHA256
    `7de42988d96f25d6f2a3b5b09cd8c8ae8b71929e01135b22765ed05c49bd5393`
    (artifact id 17588432762), 3 файла.
  - `PDANativeCore.dll` — 54 272 байт, SHA256
    `8ba895fae358513e82901463e55a94f5b0d47df4f122e98855cff4801cec94c4`
    (байт-в-байт одинаков в ASI и UE4SS).
  - `PDAReadyASI.asi` — 3 072 байт `6c29573c…`; `PDABootstrap.dll` — 3 584
    байт `a9b08dca…`; `main.lua` — 388 байт `a852cc9e…`; конфиг — 162 байта
    `b6469512…`.
- Локальные копии проверенных ZIP и `.url`-ярлыки сохранены в
  `Downloads/PDA-Ready-1.2-Alpha1-e650438/` (внутренние CI-артефакты, не
  публичный релиз).

## Игровые проверки (GOG 2.1.0, реальная игра, CI-артефакты `e650438`)

Все прогоны — hidden-desktop с резервным копированием/восстановлением GOG
сохранений, `S2AE.cfg`, `mods.txt`/`UE4SS.log`, очисткой crash-файлов; сырые
логи с адресами памяти в публичный репозиторий не включены. Сводки
восстановления: `GOGSavesRestored=true`, `SaveCfgUnchanged=true`,
`S2AeRestored=true`, `ModsTxtRestored=true` (UE4SS), `UeLogRestored=true`,
`PdaLogRemoved=true`, `CoreRemoved=true`, `TestModRemoved=true`,
`Leftovers=[]`, `GameAlive=false`.

| Проверка | Конфигурация | Результат |
|---|---|---|
| G-103a UE4SS, 3 с | `AutoShadow=1`, `ShadowSeconds=3`, `PDA_ADAPTER=UE4SS` | **PASS**: `PDA_REFLECTION_NAMES_OK`, найдены 3 UFUNCTION, `PDA_ASSET_REGISTRY_OK` → `PDA_ASSET_PATH_OK` → `PDA_ASSET_LOADED`, `CALL_RETURN` ненулевой, `PDA_PREWARM_OK`, `SHADOW_BEGIN_3000MS`, `SHADOW_MODE_BACKGROUND`, `SHADOW_OPEN_MEMBER`, `PDA_SHADOW_ACTIVE`, `SHADOW_RESTORED reason=closed`, `PDA_SHADOW_DONE`; окружение восстановлено |
| G-103b ASI, 3 с | `AutoShadow=1`, `ShadowSeconds=3`, `PDA_ADAPTER=ASI`, `PDA_CONFIG_FILE=PDAShadowConfig.txt` | **PASS**: та же цепочка событий; окружение восстановлено |
| G-103c UE4SS, 5 с | `AutoShadow=1`, `ShadowSeconds=5` | **PASS** (после остановки синтетического ввода до окна): `PDA_SHADOW_DEFER hud_not_ready` → `SHADOW_BEGIN_5000MS` → `SHADOW_OPEN_MEMBER` → `PDA_SHADOW_ACTIVE` → `SHADOW_RESTORED reason=closed` → `PDA_SHADOW_DONE`; окружение восстановлено |
| G-103d негативный ввод | удержание синтетического `P` во время 5-секундного окна | **PASS (fail-closed negative)**: `SHADOW_CONFLICT_DURING_WINDOW_EXIT_GAME`, `PDA_CONFLICT_DISABLED`; запись не продолжилась, игра жива, окружение восстановлено |
| Наблюдение без ввода | hidden-desktop, ввод не подаётся | `OpenViews` пуст >120 с; `PDA_SHADOW_DEFER hud_not_ready` → `PDA_SHADOW_TIMEOUT`; запись в память не выполнялась; для скрытого harness требуется имитация ввода (реальный пользовательский ввод в видимом окне даёт HUD) |

## Не засчитано / оставшиеся проверки и блокеры

- **PDAR-001:** негативный контроль на 1.1 и позитивный на 1.2 в одном и том же
  сценарии с `NoTutorialTab`/другими модами — `NOT RUN`; дефект остаётся
  `OPEN/P1` в `quality/DEFECT_REGISTER.md`.
- **Команды 1.2:** `PDAShadowTest`, `PDAShadowTest5`, `PDAShadowAbort` —
  `NOT RUN` (ещё не перенесены в 1.2).
- **Steam 2.1.5:** hidden-desktop/UE4SS по-прежнему `BLOCKED` на ранней
  инициализации (аналог ESR-072); нужен видимый прогон или решение владельца.
- **Матрица/soak:** нет 2-часового soak с `NoTutorialTab` и другими модами,
  метрик памяти/производительности, `Diagnostics=1`, полной матрицы
  `AutoShadow=0/1`, `ShadowSeconds=3/5` на всех комбинациях; `AutoShadow=0` на
  новом SHA не перепроверялся (старый smoke на `b569d62`).
- **Независимая security-ревизия:** `SKIPPED до новых распоряжений владельца`.
- **Релиз/Nexus/prerelease:** не публиковались; одобрение владельца не
  запрашивалось.

## Следующая контрольная точка

1. Обновить отчётный коммит/CI с обновлённым `verify_native_build.py` и
   quality-документами; убедиться в зелёном CI.
2. Следующий этап: PDAR-001 negative/positive regression на GOG (1.1 vs 1.2),
   вернуть команды `PDAShadowTest*`/`PDAShadowAbort`, затем soak/метрики,
   `Diagnostics=1`/полная матрица, Steam-прогон по согласованию владельца.
