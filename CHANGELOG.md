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
- **Проверено:** CI-сборка ASI/UE4SS, 46 host-тестов, 45 Lua-тестов, hidden-desktop
  GOG 2.1.0 smoke discovery/layout/config/loader для обеих редакций на
  CI-артефакте `b569d62` с восстановлением окружения.
- **Не проверено/не входит:** полный теневой сценарий `AutoShadow=1`, PDAR-001
  регрессия, команды `PDAShadowTest*`/`PDAShadowAbort`, Steam 2.1.5 (hidden-desktop
  ограничение UE4SS); публичный релиз не выпускался.
- Требование: актуальный UE4SS (UE4SS-редакция) или Ultimate ASI Loader x64
  (ASI-редакция); версия игры — поддерживаемая динамическим discovery.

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
