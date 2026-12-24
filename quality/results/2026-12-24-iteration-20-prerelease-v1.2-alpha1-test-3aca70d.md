# Отчёт итерации 20 — предрелизная сборка 1.2 Alpha 1 для Vortex (test candidate), GitHub prerelease и проверка публичных URL

**Дата:** 2026-12-24
**Репозиторий:** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization
**Ветка:** `dev/1.2`
**Проверенный runtime-SHA:** `3aca70ddd99ad750b351f345b2ef7dad11cdd492` (CI push [51551636305](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51551636305) / dispatch [51551851855](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51551851855) success)
**Тег/release:** `v1.2-alpha1-test-3aca70d` (annotated tag `12240d2d67e9b127d5c480db8b0f99094bcbde22` → commit `c1c6eb683eac7b77d06e59498083326634ae1b27`; tag commit CI [51582767560](https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/actions/runs/51582767560) success)
**GitHub Release (prerelease, test candidate):** https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha1-test-3aca70d (release id `496084951`, `prerelease=true`, `draft=false`, явная пометка «TEST CANDIDATE — NOT FINAL RELEASE»)
**Стадия:** 3/7 (полностью завершены 2/7)
**Взвешенный прогресс:** **81/100 (81%)** (+2 B7: `PDA-WI-009` 1→3/5; веса не менялись)
**Рекомендуемый уровень размышлений:** high

## 1. Постановка и разрешение владельца

- Владелец: «если проблем не осталось делай предрелизную сборку для вортекс,
  я проверю на гог версии, поиграю сам минут 10-15 и вынесу вердикт».
- Это разрешение на **предрелизную тестовую сборку** (test candidate) для
  Vortex и её доставку через GitHub **prerelease** с явной пометкой, а не на
  стабильный релиз или публикацию в Nexus. Стабильный релиз и Nexus не
  одобрялись и не публиковались; финальный вердикт — после игровой проверки
  владельца на GOG 10–15 минут.
- Runtime-код не изменялся: проверенный dev-SHA `3aca70d`; между `3aca70d` и
  `HEAD`/тегом изменены только документация/quality-файлы, файлы нативного
  runtime-кода, тестов и CI-сборки не менялись (`git diff 3aca70d..HEAD` по
  `source/native/*.c|*.h|*.s|*.lua|build.sh`, `tools/`, `.github/`, `tests/` пуст).

## 2. Сборка и проверка ассетов

**Источник runtime-артефактов:** свежее скачивание CI-артефактов
workflow_dispatch run `51551851855` через GitHub API; SHA256 скачанных
архивов совпали с ранее проверенными CI-артефактами `3aca70d`:

| Артефакт CI | Artifact ID | Размер | SHA256 | Файл релиза |
|---|---:|---:|---|---|
| `PDA-Ready-1.2-Alpha1-ASI-stage` | `17753946841` | 32 788 | `6ff0a3431c6fb2b7bcb7ceab2021f7ae40181a75fe8915ca3615af28fdd41b6e` | `PDA-Ready-1.2-Alpha1-ASI-test.zip` |
| `PDA-Ready-1.2-Alpha1-UE4SS-stage` | `17754152537` | 35 005 | `dac89e2ecca4f87662ffb55d179da2bc72e39fb0345a8ac4acb75b3b27e1aefd` | `PDA-Ready-1.2-Alpha1-UE4SS-test.zip` |

**Проверка распакованных ассетов (`verify_native_build.py`):** `NATIVE BUILD
VERIFY: PASS`:
- PE32+ x64: `PDANativeCore.dll` 60 928 Б SHA256 `790a64ab9ade358ecba2e13aaec8ff0bf6177f117f3a1f92bc09bb500e777a68`,
  `PDAReadyASI.asi` 4 096 Б `f2aa6ea0bc6a9b14fabd08113ba0a8620f535184ae81bca8d62f80d3e46caa70`,
  `PDABootstrap.dll` 4 608 Б `f1f1ea849c1e61e229aa79b37ee634296d703aed812673ba9618ff2bdcfc84a3`;
  ядро байт-идентично в ASI/UE4SS, точные экспорты ядра/bootstrap, импорт
  `PDANativeCore.dll` в ASI, SSP guard и прямые вызовы (33/1/2), маркер
  `PDA Native Core 1.2 Alpha 1`, запрещённых hardcoded profile/BCrypt нет.
- Layout ZIP: корень только `Stalker2/`; ASI — 3 файла (`PDANativeCore.dll`,
  `PDAReadyASI.asi`, `PDAShadowConfig.txt`), UE4SS — 5 файлов (`PDANativeCore.dll`,
  `ue4ss/Mods/PDALifecycleProbe/enabled.txt` пустой, `Scripts/main.lua` 4 148 Б
  `a1f084281c0873a6bdd95155c9f5e86c3f72e4476bb05064fa56aa131e81df07`,
  `Scripts/PDABootstrap.dll`, `Scripts/ShadowConfig.txt` 162 Б
  `b64695126562b0cdd8e3ae62ad7bf5cc956fa36319744a58bc7c4b1630d66f61`);
  без вложенных ZIP, исходников, логов, PDB, лишних каталогов; конфиг по
  умолчанию `AutoShadow=1, ShadowSeconds=3, Diagnostics=0`.

**Source ZIP:** `PDA-Ready-1.2-Alpha1-Source-3aca70d.zip` — `git archive` тега
`v1.2-alpha1-test-3aca70d`/коммита `c1c6eb6` (runtime-исходники соответствуют
`3aca70d`, documentation notices актуальны): 88 записей, 413 323 Б, SHA256
`ca586b1013880d8735f6cbf5bc8cba53e5ecd648f31b7db23b09eda238625d2d`;
включает `THIRD_PARTY_NOTICES.md` (1 687 Б SHA256
`eb552c810b43bb8c890cf626f8b4dcb1eeb397ad04a72f27db69cf02f0688a15`),
`README.md`, `CHANGELOG.md`, `source/native/`, `tools/`, `tests/`, `.github/`;
сырых логов/сохранений/дампов нет.

**SHA256SUMS.txt:** 398 Б SHA256
`094d5b3f1e1b03a07267c7dd443da66fb89ac26fcd44cfd4bf103a144af6aa35`;
все записи проверены локально (`sha256sum`-совместимая проверка — True).

## 3. Публикация prerelease и проверка публичных URL

- Создан annotated tag `v1.2-alpha1-test-3aca70d` (push в `origin`), не
  перезаписывались существующие теги (`baseline-1.1` не тронут).
- Создан GitHub Release `v1.2-alpha1-test-3aca70d` (id `496084951`):
  **prerelease**, not draft, заголовок «PDA Ready 1.2 Alpha 1 — TEST CANDIDATE
  (build 3aca70d) — NOT FINAL RELEASE»; RU/EN release notes содержат явную
  пометку «не финальный релиз», требования, установку Vortex, конфиг/лог,
  ограничения и SHA256.
- Загружены 5 ассетов (все `state=uploaded`): ASI `id=934389289`, UE4SS
  `id=934389348`, Source `id=934389436`, `SHA256SUMS.txt` `id=934389550`,
  `THIRD_PARTY_NOTICES.md` `id=934389672`.
- **Проверка публичных ссылок без авторизации:** все 5 ассетов скачаны по
  `https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/download/v1.2-alpha1-test-3aca70d/<asset>`
  без заголовка авторизации — HTTP 200, размеры и SHA256 совпали с локальными
  ассетами; страница релиза HTTP 200.
- **Прямые ссылки:**
  - https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/download/v1.2-alpha1-test-3aca70d/PDA-Ready-1.2-Alpha1-UE4SS-test.zip (35 005 Б, SHA256 `dac89e2e…`)
  - https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/download/v1.2-alpha1-test-3aca70d/PDA-Ready-1.2-Alpha1-ASI-test.zip (32 788 Б, SHA256 `6ff0a343…`)
  - https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/download/v1.2-alpha1-test-3aca70d/PDA-Ready-1.2-Alpha1-Source-3aca70d.zip (413 323 Б, SHA256 `ca586b10…`)
  - https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/download/v1.2-alpha1-test-3aca70d/SHA256SUMS.txt (398 Б, SHA256 `094d5b3f…`)
  - https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/download/v1.2-alpha1-test-3aca70d/THIRD_PARTY_NOTICES.md (1 687 Б, SHA256 `eb552c81…`)
- **Локальные проверенные копии (из публичных URL):**
  - `C:\Users\РусланПК\Downloads\PDA-Ready-1.2-Alpha1-test-3aca70d\` — 5 файлов + `README.md` (RU/EN) + `.url`-ярлыки на Release и каждый ассет; SHA256SUMS проверены.
  - `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha1-test-3aca70d\` — постоянная копия с тем же составом; прежняя папка `PDA-Ready-1.2-Alpha1-2bf5cd2` не изменялась (дата/файлы сохранены).
- Стабильный релиз, тег стабильного релиза и публикация в Nexus не выполнялись.

## 4. Баллы и что остаётся

- **+2 B7:** выполнены релизная упаковка RU/EN (Vortex-ZIP ASI/UE4SS + Source ZIP,
  notices, SHA256SUMS, README/CHANGELOG/quality) и публикация проверенного
  GitHub prerelease с проверкой публичных URL. `PDA-WI-009` 1→3/5; B7 3/5.
- **Итого:** **81/100 (81%)**; веса не менялись; стадия 3/7 (завершены 2/7);
  B6 20/20, B7 3/5; остальные веса без изменений.
- **Остаётся:** игровая проверка владельца на GOG 10–15 минут и его вердикт;
  финальные релизные ворота; явное одобрение стабильного релиза/Nexus
  (B7 3/5). Ограничения/waiver, зафиксированные ранее (исходный GOG
  101-профиль/негативный REPRO 1.1; полная 16-матрица/производительность/
  Steam ASI), остаются в силе и не заявляются как измеренные.
- **Следующий шаг:** владелец устанавливает один runtime ZIP (UE4SS или ASI)
  через Vortex, проверяет игру 10–15 минут и сообщает вердикт/наблюдения;
  после этого — исправления (при необходимости) или финальные ворота и
  отдельное явное одобрение стабильного релиза.

## 5. Доказательства

- GitHub Release: https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha1-test-3aca70d
- Тег: `v1.2-alpha1-test-3aca70d` → `c1c6eb683eac7b77d06e59498083326634ae1b27`
- Runtime CI: 51551636305 / 51551851855 (success); tag commit CI: 51582767560 (success)
- Локальные ассеты/проверка: workdir `C:\Users\РусланПК\AppData\Local\Temp\opencode\pda_prerelease_3aca70d_build\` (`assets\`, `verified_public\`, `release_notes.md`, `local_readme.md`)
- Документы: `quality/TEST_MATRIX.md` OFF-027/OFF-028, `quality/ACCEPTANCE.md`, `quality/WORK_PROGRESS.md`, `quality/WORK_ITEMS.md`, `quality/DEFECT_REGISTER.md`.

## Обновление итерации 21 (2026-12-24)

- Первый prerelease `v1.2-alpha1-test-3aca70d` **заменён**: 3 GOG-теста
  владельца показали, что Vortex выбирал `stalker2heartofchornobyl-scripts`
  и не разворачивал `PDANativeCore.dll` (`PDA_BOOTSTRAP_FAILURE UE4SS
  CORE_LOAD`), поэтому prewarm не выполнялся. Зарегистрирован **PDAR-021**
  (Issue #4, G-202l FAIL — упаковка/Vortex, не native crash).
- Исправление: `tools/package_native_vortex.py` + combo-маркер
  `VortexComboMarker.pak` (0 Б); новый prerelease `v1.2-alpha1-test2-3aca70d`
  (release id `496108852`, tag→`13cfc63`, CI 51588188659 success) — ASI
  32 295 Б `33d1f4ae…`, UE4SS 35 133 Б `9f18f26f…`, Source 430 475 Б
  `3e7efaa2…`; публичные URL проверены без авторизации (HTTP 200/размер/SHA256).
- 2 балла B7 за упаковку/prerelease приостановлены: **79/100 (79%)**, B7 1/5;
  PDAR-021 не CLOSED до повторной проверки владельцем. Отчёт:
  `quality/results/2026-12-24-iteration-21-pdar-021-vortex-packaging-fix-test2.md`.
