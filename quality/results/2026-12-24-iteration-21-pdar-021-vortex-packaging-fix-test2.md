# Отчёт итерации 21 — PDAR-021: Vortex-упаковка prerelease (мод не загружал ядро), исправление и test2

**Дата:** 2026-12-24
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветка:** `dev/1.2`
**Проверенный runtime-SHA:** `3aca70ddd99ad750b351f345b2ef7dad11cdd492` (runtime-код не менялся; CI push [51551636305](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51551636305) / dispatch [51551851855](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51551851855) success)
**Исправленный test candidate:** тег/release `v1.2-alpha1-test2-3aca70d` → commit `13cfc63a793dda238809eb77467a0b259f42b239` (CI [51588188659](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51588188659) success); release id `496108852`, https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha1-test2-3aca70d
**Стадия:** 3/7 (полностью завершены 2/7)
**Взвешенный прогресс:** **79/100 (79%)** — 2 балла B7 за упаковку/prerelease временно приостановлены из-за PDAR-021 до подтверждения исправленной установки владельцем (было 81; веса не менялись)
**Рекомендуемый уровень размышлений:** high

## 1. Сообщение владельца и проверка логов

- Владелец провёл 3 теста на GOG 2.1.0 с prerelease `v1.2-alpha1-test-3aca70d`
  (UE4SS, установлен через Vortex): после появления надписи на экране загрузки
  сразу нажимал клавишу, мир загружался, сразу открывал КПК — вкладки
  прогружались после открытия; вылетов не было. Задан вопрос о причине и о
  цели создания мода.
- Локальные логи (только чтение; сырые логи не публикуются):
  - `D:\Program Files (x86)\STALKER 2 Heart of Chornobyl\Stalker2\Binaries\Win64\PDAReady.log`
    39 Б: единственная строка `PDA_BOOTSTRAP_FAILURE UE4SS CORE_LOAD` (CRLF);
  - `...\ue4ss\UE4SS.log`: `Starting Lua mod 'PDALifecycleProbe'`, 3×
    `[PDA] Native command symbol missing: PDA_LuaShadowTest3/5/Abort`,
    `[PDA] Native bootstrap invoked (not a readiness check); see Win64/PDAReady.log`;
    нет `PDA_READY`, `PDA_PREWARM_OK`, `AUTO_QUEUED`, `SHADOW_*`;
  - в `Win64` отсутствует `PDANativeCore.dll`; развёрнутая
    `ue4ss\Mods\PDALifecycleProbe` содержит только `Scripts/{main.lua,PDABootstrap.dll,ShadowConfig.txt}`
    (нет `enabled.txt`);
  - Vortex log: `determined mod type {"id":"PDA-Ready-1.2-Alpha1-UE4SS-test","modType":"stalker2heartofchornobyl-scripts"}`,
    `extraction completed {"instructions":3}`, deployment `added=3`; staging
    `D:\Vortex Mods\stalker2heartofchornobyl\PDA-Ready-1.2-Alpha1-UE4SS-test` содержит только `PDALifecycleProbe\Scripts\...`;
  - в логе `UE4SS.log` за сессию 15:35–15:40 видны 3 цикла загрузки/открытия
    КПК; сторонние моды (`FMTX`/`FJStart`) собирали вкладки при открытии
    (`build #1/#2/#3`), т.к. наш prewarm не выполнялся. Runtime-код не падал.

## 2. Причина (подтверждена)

- Vortex-расширение Stalker 2 определяет combo-установщик
  `stalker2heartofchornobyl-ue4sscombo` (приоритет 29) только если в архиве
  есть `.lua` (или папка `Binaries`), `.pak` и корневая папка `Stalker2`.
  Наш первый UE4SS ZIP не содержал `.pak`, поэтому сработал
  `stalker2heartofchornobyl-scripts` (приоритет 39).
- `installScripts` копирует только файлы внутри каталога `Scripts` (родитель
  `PDALifecycleProbe`) и отбрасывает лежащий отдельно
  `Stalker2/Binaries/Win64/PDANativeCore.dll`; `enabled.txt` убирает логика
  UE4SS load order. `PDABootstrap.dll` загружается, но без ядра выдаёт
  `PDA_BOOTSTRAP_FAILURE UE4SS CORE_LOAD` / `Native command symbol missing`.
- **PDAR-021** зарегистрирован в `quality/DEFECT_REGISTER.md` и GitHub
  [Issue #4](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/issues/4);
  в `quality/TEST_MATRIX.md` добавлен **G-202l — FAIL (упаковка/Vortex, не
  native crash)**. Первый prerelease `v1.2-alpha1-test-3aca70d` сохранён как
  история и не перезаписывался; его UE4SS/ASI-ассеты непригодны для установки
  через Vortex без combo-маркера.

## 3. Исправление и новый test2

- Добавлен `tools/package_native_vortex.py`: валидирует стадии CI, добавляет
  пустой `Stalker2/Binaries/Win64/VortexComboMarker.pak` (0 Б, как в
  ESR-ZoneRanking-Bridge) и явные directory entries, пишет детерминированные
  ZIP с корнем `Stalker2/`; проверяет условия combo-установщика Vortex
  (`.lua`/`Binaries` + `.pak` + `Stalker2`). Для обоих runtime-ZIP условия
  выполнены; runtime-бинарники не изменялись (ядро 60 928 Б
  `790a64ab9ade358ecba2e13aaec8ff0bf6177f117f3a1f92bc09bb500e777a68`, ASI
  `f2aa6ea0…`, bootstrap `f1f1ea84…`, main.lua `a1f08428…`).
- Собран и опубликован **новый** GitHub prerelease (не перезапись старого):
  `v1.2-alpha1-test2-3aca70d` (annotated tag `93fc1303…` → commit `13cfc63`;
  release id `496108852`, `prerelease=true`, `draft=false`, «TEST CANDIDATE 2
  … NOT FINAL RELEASE»; release notes прямо указывают заменить test1 и
  описывают PDAR-021). Ассеты:

| Файл | Размер | SHA256 |
|---|---:|---|
| `PDA-Ready-1.2-Alpha1-UE4SS-test2.zip` | 35 133 | `9f18f26ff3505e546f07c39701a08dd638ec159cec2e5ce4df4334be843e3d12` |
| `PDA-Ready-1.2-Alpha1-ASI-test2.zip` | 32 295 | `33d1f4ae57cc4d0523806ecfe38f9e5bf0f5b5aa241460d0d8ebd2a88202988a` |
| `PDA-Ready-1.2-Alpha1-Source-3aca70d.zip` | 430 475 | `3e7efaa201d9417db186b945f894a9b49132db2cc16974d88adc15ae77e75434` |
| `SHA256SUMS.txt` | 400 | `d6d79072b2e0f782e704f00fb088ea44d88faccb7c2240a9bab84d284ddf6cde` |
| `THIRD_PARTY_NOTICES.md` | 1 687 | `eb552c810b43bb8c890cf626f8b4dcb1eeb397ad04a72f27db69cf02f0688a15` |

- ZIP-структура: корень только `Stalker2/`; ASI — ядро, `PDAReadyASI.asi`,
  `PDAShadowConfig.txt`, `VortexComboMarker.pak` (0 Б); UE4SS — ядро, маркер,
  `ue4ss/Mods/PDALifecycleProbe/{enabled.txt,Scripts/main.lua,Scripts/PDABootstrap.dll,Scripts/ShadowConfig.txt}`;
  вложенных ZIP/исходников/логов нет. Source ZIP — `git archive` `13cfc63`
  (90 записей, содержит упаковщик и notices).
- **Публичные URL проверены без авторизации** для всех 5 ассетов: HTTP 200,
  размеры и SHA256 совпали с локальными; страница релиза HTTP 200.
- **Локальные копии из публичных URL:** `C:\Users\РусланПК\Downloads\PDA-Ready-1.2-Alpha1-test2-3aca70d\`
  и `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-test2-3aca70d\`
  (5 ассетов + `README.md` RU/EN + `.url`-ярлыки; SHA256SUMS проверены).
  Папки/ассеты test1 сохранены без изменений.

## 4. Цель создания мода (для ответа владельцу)

**PDA Ready — Early PDA Initialization** создан, чтобы **убрать/сократить
задержку первого (холодного) открытия КПК**: заранее, до первого открытия,
прогреть/подготовить вид `W_PDABookView` и связанные с ним виджеты/вкладки,
чтобы при первом нажатии КПК открывался без обычной задержки на построение
страниц. Мод не добавляет новые вкладки, не меняет баланс, контент или
сохранения; ранняя инициализация должна работать безопасно (fail-closed) и не
мешать игре. В трёх тестах владельца prewarm фактически не запускался из-за
PDAR-021 (`CORE_LOAD`), поэтому вкладки ожидаемо грузились только после
открытия — это не подтверждение работы/пользы мода, а тест без ядра.

## 5. Статус, баллы и что дальше

- **PDAR-021:** `FIXED-PACKAGING` (новый test2 опубликован, публичные URL
  проверены, условия combo-установщика Vortex проверены офлайн), но **не
  CLOSED** — требуется установка test2 через Vortex и подтверждение владельцем
  по логам GOG (`PDANativeCore.dll` на месте, `PDA_DISCOVERY_BEGIN` →
  `PDA_DISCOVERY_OK` → `PDA_READY`/`PDA_PREWARM_OK`, без `CORE_LOAD`).
- **Баллы:** 2 балла B7 (упаковка/prerelease) временно приостановлены:
  **79/100 (79%)**, B7 1/5; веса не менялись; стадия 3/7, завершены 2/7.
  После подтверждения исправленной установки/повторного теста владельцем
  баллы могут быть восстановлены (до 81/100) отдельным обновлением.
- **Ограничения/waiver** прежние (исходный GOG 101-профиль/негативный REPRO
  1.1, полная 16-матрица/производительность/Steam ASI) сохраняются; стабильный
  релиз/Nexus не публиковались.
- **Следующий шаг:** владелец удаляет/отключает в Vortex старый
  `PDA-Ready-1.2-Alpha1-UE4SS-test`, устанавливает
  `PDA-Ready-1.2-Alpha1-UE4SS-test2.zip` (или ASI-test2 при ASI-загрузчике),
  выполняет Deploy, проверяет GOG 10–15 минут и присылает вердикт/логи.
- **Доказательства:** `quality/DEFECT_REGISTER.md` PDAR-021,
  `quality/TEST_MATRIX.md` G-202l/OFF-029, GitHub Issue #4, release
  `v1.2-alpha1-test2-3aca70d`, локальные/D-копии, `tools/package_native_vortex.py`.
