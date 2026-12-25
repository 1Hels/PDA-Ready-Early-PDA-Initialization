# Итерация 27 — тестовый prerelease 1.2 Alpha 3 test1 (`v1.2-alpha3-test1-643ab12`)

**Дата:** 2026-12-25
**Стадия:** 3/7 (завершены 2/7)
**Взвешенный прогресс:** **81/100 (81%) — без изменения баллов**; веса не
менялись; B7 3/5.
**Рекомендуемый уровень размышлений:** высокий.

## 1. Что выпущено

- **Test candidate, NOT FINAL RELEASE:** GitHub prerelease
  `v1.2-alpha3-test1-643ab12`
  (https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha3-test1-643ab12),
  release id `497177399`, `prerelease=true`, `draft=false`, annotated tag →
  `09337217cd3da1d4c246d7689d9f6f4924cc03eb` (`0933721`, docs/упаковка; runtime
  `643ab12b4a162cb4b02a0197a86400f172246dbe`).
- Заменяет для тестирования Alpha 2 test1 (`v1.2-alpha2-test1-cc53fc7`).
  Предыдущие test1/test2/test3/Alpha2 test1 и их локальные копии сохранены,
  не изменялись. Stable/Nexus не публиковались и не одобрены.

## 2. Артефакты (скачаны с публичных URL без авторизации, HTTP 200, размер/SHA256 совпали)

| Ассет | Размер, Б | SHA256 | Asset id |
|---|---:|---|---:|
| `PDA-Ready-1.2-Alpha3-ASI-test1.zip` | 33 388 | `335c80edb1c2b4d30e542943bb46bbc9c1e4b8007bebcf0f498ef332f160db61` | 939850043 |
| `PDA-Ready-1.2-Alpha3-UE4SS-test1.zip` | 36 226 | `d731355cb2a4e05d412e30a2e4b519d15ef732f287c7b9ec93b481d07b0bfe29` | 939850089 |
| `PDA-Ready-1.2-Alpha3-Source-643ab12.zip` | 567 839 | `e4e59d9d405ecaae7d900e9a0721fa9637e9a4a788b58e282403701c46b1ebbc` | 939850194 |
| `SHA256SUMS.txt` | 399 | `015a3f9b06610846d25de91987a7c900486abb6565a468efec61c46e2860bf7d` | 939850331 |
| `THIRD_PARTY_NOTICES.md` | 1 687 | `eb552c810b43bb8c890cf626f8b4dcb1eeb397ad04a72f27db69cf02f0688a15` | 939850404 |

Проверка содержимого:
- ASI ZIP: 7 записей, 4 файла, корень только `Stalker2/`:
  `PDANativeCore.dll` 63 488 Б `57eb3501…bec1ab`,
  `PDAReadyASI.asi` `f2aa6ea0…`, `PDAShadowConfig.txt`,
  пустой `PDAReadyComboMarker.pak` 0 Б `e3b0c442…`.
- UE4SS ZIP: 13 записей, 6 файлов, корень только `Stalker2/`:
  `PDANativeCore.dll` 63 488 Б `57eb3501…bec1ab`,
  `ue4ss/Mods/PDALifecycleProbe/Scripts/{PDABootstrap.dll,main.lua,ShadowConfig.txt}`,
  `enabled.txt`, пустой `PDAReadyComboMarker.pak` 0 Б.
- Source ZIP: 101 запись, `THIRD_PARTY_NOTICES.md` включён,
  `source/native/pda_core.c` включён; 0 запрещённых артефактов
  (логов/сейвов/`dist`/PDB/OBJ/ILK).
- Runtime-файлы не менялись относительно `643ab12`; сборка велась из свежих
  CI stage-артефактов runtime `643ab12`; Source ZIP — `git archive HEAD`
  (`0933721`).

## 3. Проверка публикации и локальных копий

- Все 5 ассетов скачаны по публичным
  `https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/download/v1.2-alpha3-test1-643ab12/...`
  без авторизации; HTTP 200, размер и SHA256 совпали с локальными/
  `SHA256SUMS.txt`. Страница релиза HTTP 200.
- Локальные проверенные копии (12 файлов: 5 ассетов, README.md,
  GitHub-Release.url и 5 `.url`):
  - `C:\Users\РусланПК\Downloads\PDA-Ready-1.2-Alpha3-test1-643ab12\`
  - `D:\Mods for stalker\ESR-Mods\ExpSystemRanks\releases\PDA-Ready-1.2-Alpha3-test1-643ab12\`
- CI: runtime `643ab12` — push `51683141653` success (108 host, 71 Lua,
  native verify PASS), dispatch `51683248984` success; после N-01/N-02 —
  push `51684649073` / dispatch `51684704207` success; docs-коммит `0933721`
  — push `51761658761` success.

## 4. Что это значит и чего не значит

- Это **тестовый кандидат** для проверки владельцем в игре (GOG/Steam), не
  stable-релиз и не публикация в Nexus.
- **Статусы дефектов не менялись:** PDAR-031/033 CLOSED; PDAR-027/028/029/032
  остаются FIXED-SOURCE+HOST-PASS/CI (не CLOSED); PDAR-030 OPEN (видимый A/B
  1.1 vs Alpha 2 заблокирован DeskDive paused/host conflict; hidden A/B не
  показал преимущества 1.1); PDAR-024/025 OPEN/BLOCKED; PDAR-022/023/026 не
  CLOSED.
- Игровые целевые сценарии Alpha 3 на `643ab12` (respawn/смена контроллера,
  D0+смена мира/`PDA_CONTEXT_LOST`, `PDA_SHADOW_SKIP real_open` в prewindow,
  Steam/ASI целевые, полная матрица, 2ч+ soak, производительность/память,
  видимый A/B) — **NOT RUN**; hidden-проверки: G-205b/G-206a/G-206b PASS,
  G-205a BLOCKED (HUD), G-206c/d INVALID (timing miss).
- Баллы **81/100 (81%)** без изменений; B7 3/5; веса не менялись.

## 5. Следующие шаги

1. Видимый тест владельца GOG/Steam на `v1.2-alpha3-test1-643ab12`
   (вкладки/фризы/FPS/стабильность; сравнение с 1.1 и с выключенным модом по
   возможности) и/или освобождение DeskDive для видимого A/B PDAR-030.
2. Выполнить доступные/подтверждаемые владельцем целевые игровые сценарии
   Alpha 3 либо зафиксировать waiver; после этого решать вопросы закрытия
   PDAR-027/028/029/032 и условий stable.
3. До stable: PDAR-024/025/030, Steam-ворота, soak/perf, явное одобрение
   владельца; Nexus — только с отдельным одобрением.

## 6. Ссылки

- Релиз:
  https://github.com/1Hels/PDA-Ready-Early-PDA-Initialization/releases/tag/v1.2-alpha3-test1-643ab12
- Матрица: `quality/TEST_MATRIX.md` OFF-039, G-205a/b, G-206a–d.
- Реестр: `quality/DEFECT_REGISTER.md` (история итерации 27).
