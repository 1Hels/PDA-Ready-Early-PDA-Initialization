# История изменений / Changelog

## 1.2 Alpha 1 (dev, НЕ опубликован как релиз) — 2026-12-22

- **Архитектура:** единое нативное ядро `PDANativeCore.dll` + тонкие загрузчики
  `PDAReadyASI.asi` (Ultimate ASI Loader x64) и `PDABootstrap.dll` + тонкий
  `main.lua` (UE4SS). Вся логика жизненного цикла, конфиг и планировщик — в ядре.
- **Динамическая совместимость:** PE-паттерны для `GameEngine::Tick`,
  `FName::ToString`, `ProcessEvent`/`GUObjectArray`, `GMalloc`, функции PDA-вида;
  нет привязки к SHA256 EXE (проверено статически GOG 2.1.0 и Steam 2.1.5).
- **Безопасность:** fail-closed проверки layout/ownership, CAS-вставка в
  `OpenViews` (слот 1, count 1→2→1), временная подмена слота vtable Tick с
  восстановлением, только строковые/связываемые идентичности.
- **Надёжность планировщика:** поиск слота `GameEngine::Tick` в vtable не
  прерывается на временно неисполняемых слотах, до 5 попыток поиска и повтор
  `PREWARM` до 30 с при `PDA_TICK_SLOT_REJECT` (`PDA_PREWARM_DEFER`).
- **Команды консоли и диагностика:** `PDAShadowTest` (3 с), `PDAShadowTest5`
  (5 с), `PDAShadowAbort` в UE4SS-редакции через тонкий мост `main.lua` к
  нативным экспортам ядра (`PDA_LuaShadowTest3/5`, `PDA_LuaShadowAbort`);
  ручной запуск работает и при `AutoShadow=0`; одна попытка на контроллер;
  `Diagnostics=1` добавляет периодические строки `PDA_DIAG` (5 с, без адресов).
- **Проверено в CI:** 73 host-проверки, 56 Lua-проверок, сборка ASI/UE4SS
  clang/lld и `verify_native_build.py` (6 экспортов ядра, маркеры команд/
  диагностики); CI run 51172263600 и dispatch 51172492123 — success.
- **Проверено в игре (GOG 2.1.0, UE4SS 3.0.1 Beta #0):** hidden-desktop
  CI-артефакты `e650438` (полный теневой цикл 3/5 с, ASI+UE4SS) и `17a37bf`
  (`PDAShadowTest` 3 с при `AutoShadow=0`, `PDAShadowTest5`+`PDAShadowAbort` с
  `SHADOW_RESTORED reason=manual_abort`, повторный запуск `controller_used`,
  `SHADOW_ABORT_IDLE`; `AutoShadow=1` + `Diagnostics=1`; восстановление
  окружения). Видимый DeskDive-прогон был остановлен паузой
  `physical_takeover` без обхода (не PASS).
- **Короткий full-profile контроль PDAR-001 (GOG 2.1.0 hidden-desktop, 540 с):**
  baseline 1.1 на локальном 13-модовом профиле (включая `NoTutorialTab`)
  survived без ошибок UE4SS/Lua/CrashContext (внешний REPRO ESR-076 не
  воспроизведён); 1.2 `de3b6ba` — `PDA_READY`/`PDA_PREWARM_OK`/
  `SHADOW_BEGIN_3000MS`/`SHADOW_RESTORED reason=closed`/`PDA_SHADOW_DONE`,
  0 ошибок, `PDA_DIAG` 102, два транзиентных `PDA_TICK_SLOT_REJECT count=0
  last=255` пережиты повтором; окружение восстановлено. PDAR-001 остаётся
  OPEN/P1 до 2ч+ soak и Steam-проверки.
- **Не проверено/не входит:** 2-часовой soak и полные метрики/производительность,
  завершённая PDAR-001-регрессия (2ч+ soak, Steam, исходный 101-модовый
  профиль), полная матрица `AutoShadow=0/1` × `ShadowSeconds=3/5` ×
  `Diagnostics=0/1` на ASI/UE4SS, Steam 2.1.5 (hidden-desktop ограничение
  UE4SS); публичный релиз не выпускался.
- Требование: актуальный UE4SS (UE4SS-редакция) или Ultimate ASI Loader x64
  (ASI-редакция); версия игры — поддерживаемая динамическим discovery.

### Статус внутреннего кандидата (2026-12-24)

- **Не публичный релиз:** 1.2 Alpha 1 — внутренний тестовый кандидат;
  GitHub prerelease, Nexus и стабильный релиз не выпускались.
- **Проверено:** GOG 2.1.0 hidden-desktop — полная матрица **16/16**
  конфигураций (`ASI`/`UE4SS` × `AutoShadow=0/1` × `ShadowSeconds=3/5` ×
  `Diagnostics=0/1`), полный локальный 13-модовый профиль + `2ч+ soak`
  (7200,2 с после готовности, без ошибок Lua/AOB/`ACCESS_VIOLATION`,
  окружение восстановлено); Steam 2.1.5 видимые циклы `AutoShadow=1` на
  **UE4SS** и **ASI**; CI — 89 host, 63 Lua, native verify PASS.
- **Безопасность:** независимая AI-ревизия D04 (Muse Ember 1.1) — PASS WITH
  CONDITIONS (P0/P1/P2 нет); отчёт и условия приняты владельцем 2026-12-24 для
  внутреннего Alpha 1.2 с ограниченным waiver по остаточным P3 (`PDAR-011`
  stack protector, `PDAR-015` лог-лок, `PDAR-016` Lua fallback; ветка покрыта
  тестами). Waiver не является разрешением на стабильный релиз.
- **Ограничения:** `PDAR-001` остаётся **OPEN/P1** (исходный 101-модовый
  профиль ESR-076 недоступен, собственное воспроизведение на 1.1 не
  подтверждено); Steam hidden/полная матрица/Steam soak не выполнены; перед
  стабильным релизом остаточные P3 должны быть исправлены или подтверждены
  отдельно. Подробности — `quality/ACCEPTANCE.md`, `quality/TEST_MATRIX.md`,
  `quality/WORK_PROGRESS.md`, `quality/WORK_ITEMS.md`,
  `quality/DEFECT_REGISTER.md`, `quality/results/`.

## 1.1 (RC1) — 2026-12-11 — историческая базовая версия / historical baseline

**Статус:** сохранена как базовая версия 1.1; **не рекомендуется к установке**
до исправления PDAR-001 (см. `quality/DEFECT_REGISTER.md`).

- Файлы: `runtime/1.1/Stalker2/Binaries/Win64/ue4ss/Mods/PDALifecycleProbe/`
  (`enabled.txt`, `Scripts/main.lua`, `Scripts/PDAWarm.dll`,
  `Scripts/ShadowConfig.txt`).
- Архив: `baseline/1.1/PDA-Ready-Early-PDA-Initialization-1.1.zip`,
  22 334 байта, SHA256
  `ab5956d8de8d9540579300a12ad2d3f05539c838c255ed1a34c612be4db6e0c7`.
- Маркеры: `PDA Shadow Open 1.1 RC1 | 1Hels`, `[PDA-LIFE 1.1RC1]`,
  `PDA_SHADOW 1.1RC1` в `PDAWarm.dll`; конфиг по умолчанию `AutoShadow=1`,
  `ShadowSeconds=3`, `Diagnostics=0`.
- Отличия от 1.0 RC1: обновлён нативный модуль `PDAWarm.dll`
  (26 624 → 27 648 байт; добавлены/изменены сценарии background-режима,
  auto-start 3/5 с, проверки ввода/фона и выбора профиля GOG/Steam), в
  `main.lua` изменены только версионные строки/комментарий (логика 1.0 RC1 и
  1.1 RC1 идентична); `ShadowConfig.txt` без изменений.
- Известный дефект: **PDAR-001** (P1) — падения `UE4SS.dll` и Lua-ошибки в
  мультимодовых UE4SS-профилях по внешним диагностическим данным ESR-076.
- Требование: актуальный UE4SS, совместимый с версией игры.

## 1.0 (RC1) — 2026-12-11

- Промежуточная версия перед 1.1; сохранена в локальной истории архива
  (`PDA-Shadow-Open-1.0-RC1-1Hels.zip`, SHA256
  `0dde96ca0fc4023d7a0d465053617c1b35eeb565923e2aa148565aeab1317d82`).
- `PDAWarm.dll` 26 624 байта; `main.lua` с тем же кодом, что в 1.1 RC1, но с
  префиксом `[PDA-LIFE 1.0RC1]`.

## 0.9 Alpha1–Alpha8 — 2026-12-11

- Серия прототипов `PDA-Shadow-Open`; полный перечень архивов и SHA256 — в
  отчёте `quality/results/2026-12-22-baseline-1.1-audit.md`.

## 0.1–0.8 — 2026-12-11

- Ранние диагностические пробы `PDA-Lifecycle-Probe` / `PDA-Branch-Trace`
  (нативные пробы и Lua-скрипты); не являются игровыми релизами.
